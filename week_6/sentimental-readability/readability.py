from re import compile


# Prompt the user for some text
text = input("text: ")


# Count the number of words in the text
words_num = len(text.split())


# Count the number of letters in the text
letters_num = 0
sentences_num = 0
for c in text:
    if c.isalpha():
        letters_num += 1
    elif c == '.' or c == '!' or c == '?':
        sentences_num += 1


# Compute the Coleman-Liau index
L = (letters_num / words_num) * 100
S = (sentences_num / words_num) * 100

grade = 0.0588 * L - 0.296 * S - 15.8


# Print the grade level
if grade < 1:
    print("Before Grade 1")
elif grade < 16:
    print(f"Grade {round(grade)}")
else:
    print("Grade 16+")
