def main():
    while (True):
        try:
            num = int(input("Height: "))
            if (num > 0 and num < 9):
                break
        except ValueError:
            pass

    for i in range(1, num + 1):
        line(num - i, " ")
        line(i, "#")
        print("  ", end="")
        line(i, "#")
        print()


def line(i, c):
    for _ in range(1, i + 1):
        print(c, end="")


main()
