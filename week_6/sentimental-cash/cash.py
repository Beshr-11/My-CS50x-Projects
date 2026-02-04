from cs50 import get_float

chng = 0
while (chng < 1):
    chng = get_float("Change: ") * 100

coin = 0

while (chng > 0):
    coin += 1
    if (chng >= 25):
        chng -= 25
    elif (chng >= 10):
        chng -= 10
    elif (chng >= 5):
        chng -= 5
    else:
        chng -= 1

print(coin)
