import os

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    print("user id: " + str(session["user_id"]))
    """Show portfolio of stocks"""
    # Get the current price of the user stocks:
    crnt_p = owned_current_price()

    # Get user money:
    money = float(f"{db.execute("SELECT cash FROM users WHERE id = ?",
                  session["user_id"])[0]["cash"]:.2f}")
    if not money:
        money = 0

    # Get the total stock worth owned by user:
    total_stock_worth = 0
    amounts = db.execute("SELECT symbol, amount FROM owners WHERE owner_id = ?", session["user_id"])
    for amount in amounts:
        total_stock_worth += round(crnt_p[amount["symbol"]] * amount["amount"], 2)

    # Get the total networth:
    networth = float(f"{total_stock_worth + money:.2f}")

    # get the table of ownes stocks [symbol, name, Price, amount, total]:
    ownes = db.execute("SELECT * FROM owners WHERE owner_id = ?", session["user_id"])

    return render_template("index.html", money=money, networth=networth, ownes=ownes, crnt_p=crnt_p)


def owned_current_price():
    # Get the current price of the user stocks:
    try:
        symbols = db.execute("SELECT symbol FROM owners WHERE owner_id = ?", session["user_id"])
    except ValueError:
        symbols = []

    crnt_p = {}
    for symbol in symbols:
        stock = lookup(symbol["symbol"])
        crnt_p[stock["symbol"]] = stock["price"]

    return crnt_p


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        # Check DATA:
        quote = request.form.get("symbol")
        amount = request.form.get("shares")
        if not quote:
            return apology("must provide Quote to Buy", 400)
        elif not amount:
            return apology("must provide number of sotck shares to Buy", 400)

        try:
            amount = int(amount)
        except ValueError:
            return apology("must provide valid amount number", 400)

        if amount <= 0:
            return apology("Invalid amount number", 400)

        # Check qoute:
        stock = lookup(quote)
        if not stock:
            return apology("Stock symbol don't exiest", 400)

        # Check capablity to buy:
        bank = db.execute("SELECT cash FROM users WHERE id = ?", session["user_id"])[0]['cash']
        price = (stock["price"] * amount)

        bank = float(f"{bank:.2f}")
        price = float(f"{price:.2f}")

        if bank < price:
            return apology("Not enough money to buy", 406)

        # MAKE the deal:-
        # Update user cash:
        bank -= price
        db.execute("UPDATE users SET cash = ? Where id = ?", bank, session["user_id"])
        # Save new Shears: (If the user has an old shears from the same stock just update the amount, and if not then creat a new row in owners table)
        owned = db.execute("SELECT id FROM owners WHERE owner_id = ? AND symbol = ?",
                           session["user_id"], stock["symbol"])
        if len(owned) != 1:
            db.execute("INSERT INTO owners(owner_id, symbol, amount) VALUES(?,?,?)",
                       session["user_id"], stock['symbol'], amount)
        else:
            db.execute("UPDATE owners SET amount = amount + ? WHERE id = ?", amount, owned[0]["id"])
        # Save the action in hestory:
        save_action(stock, amount, "buy")

        # Render a confirmation page that contains the total (so tests can find it)
        #total = round(stock["price"] * amount, 2)
        #return render_template("bought.html", stock=stock, amount=amount, total=total)
        return redirect("/")

    return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    try:
        user_history = db.execute("SELECT * FROM history WHERE user_id = ?", session["user_id"])
    except ValueError:
        user_history = {}

    # Get the current price of the user stocks:
    crnt_p = history_current_price()

    return render_template("history.html", u_hs=user_history, crnt_p=crnt_p)


def history_current_price():
    # Get the current price of the user stocks:
    try:
        symbols = db.execute("SELECT symbol FROM history WHERE user_id = ?", session["user_id"])
    except ValueError:
        symbols = []

    crnt_p = {}
    for symbol in symbols:
        stock = lookup(symbol["symbol"])
        crnt_p[stock["symbol"]] = stock["price"]

    return crnt_p


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 403)

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get("username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password", 403)

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]
        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""
    if request.method == "POST":
        qoute = request.form.get("symbol")
        if not qoute:
            return apology("must provide Quote to Search", 400)
        stock = lookup(qoute)
        if not stock:
            return apology("Stock symbol don't exiest", 400)

        return render_template("quoted.html", stock=stock)

    return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    if request.method == "POST":
        # Check for Data:
        username = request.form.get('username')
        password = request.form.get('password')
        re_password = request.form.get('confirmation')
        mach_names = db.execute("SELECT username FROM users WHERE username = ?", username)
        if not username:
            return apology("must provide username", 400)
        elif not password:
            return apology("must provide password", 400)
        elif not re_password:
            return apology("must confairm password", 400)
        elif not password == re_password:
            return apology("passwords not match!", 400)
        elif len(mach_names) > 0:
            return apology("the username has been used", 400)

        # Save data:
        hash = generate_password_hash(password)
        new_user_id = db.execute("INSERT INTO users(username, hash) VALUES(?,?)", username, hash)
        # Log In the User:
        session["user_id"] = new_user_id

        # Redirect user to home page
        return redirect("/")

    return render_template("register.html")

    # return apology("TODO")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    symbols = db.execute("SELECT symbol FROM owners WHERE owner_id = ?", session["user_id"])

    if request.method == "POST":
        # GET the user inputs:
        symbol = request.form.get("symbol")
        amount = request.form.get("shares")

        # CHECK User Inputs:-

        # Check if the user give the data:
        if not symbol or not amount:
            return apology("Missing data", 400)

        # Check if the data is Valid:
        try:
            amount = int(amount)
        except ValueError:
            return apology("must provide valid amount number", 400)

        if amount <= 0:
            return apology("must provide valid amount number", 400)

        stock = lookup(symbol)
        if not stock:
            return apology("must provide valid symbol", 400)

        # check if the symbol that the user pick is exist in user data
        owne = db.execute("SELECT * FROM owners WHERE owner_id = ? AND symbol = ?",
                          session["user_id"], symbol)
        if len(owne) != 1:
            return apology("must provide owned stock symbol", 400)

        # Check if the user has the stock amount:
        if owne[0]["amount"] < amount:
            return apology("You don't have this amount of the stock", 400)

        # DO the Sell action:-
        # Get Sell price:
        s_price = round(stock["price"] * amount, 2)
        # Update the user money:
        db.execute("UPDATE users SET cash = cash + ? WHERE id = ?", s_price, session["user_id"])
        # Update user owne stock number (IF the left amount = 0 then delete the row):
        if owne[0]["amount"] == amount:
            db.execute("DELETE FROM owners WHERE id = ?", owne[0]["id"])
        else:
            owne[0]["amount"] -= amount
            db.execute("UPDATE owners SET amount = ? WHERE id = ?",
                       owne[0]["amount"], owne[0]["id"])

        # STORE the action in hestory:
        save_action(stock, amount, "sell")
        return redirect("/")

    symbols = db.execute("SELECT symbol FROM owners WHERE owner_id = ?", session["user_id"])
    return render_template("sell.html", symbols=symbols)


def save_action(stock, amount, action):
    db.execute("INSERT INTO history (user_id, symbol, name, amount, action, price) VALUES(?,?,?,?,?,?)",
               session["user_id"], stock["symbol"], stock["name"], amount, action, stock["price"])


@app.route("/deposit", methods=["GET", "POST"])
@login_required
def deposit():
    if request.method == "POST":
        # TAKE user inputs:
        deposit = request.form.get("amount")

        # CHECK user input and validating the data:
        if not deposit:
            return apology("You must provaid an amount of money to deposit it", 400)
        try:
            deposit = int(deposit)
        except ValueError:
            return apology("must provide valid amount number", 400)

        if deposit <= 0:
            return apology("You must provaid a valid amount of money", 400)

        # UPDATE user cash:
        db.execute("UPDATE users SET cash = cash + ? WHERE id = ?", deposit, session["user_id"])
        return redirect("/")
    return render_template("deposit.html")
