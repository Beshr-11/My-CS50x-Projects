import cs50
import csv
import sys


def main():
    # TODO: Check for command-line usage
    if len(sys.argv) != 3:
        sys.exit(1)

    # TODO: Read database file into a variable
    database = []
    with open(sys.argv[1]) as file:
        people_data = csv.DictReader(file)
        for row in people_data:
            database.append(row)
    # TODO: Get the STR names
    temp = []
    with open(sys.argv[1]) as file:
        temp = next(csv.reader(file))
        # STR = ['name', 'AGATC', 'AATG', 'TATC']
        temp.pop(0)
        # STR = ['AGATC', 'AATG', 'TATC']
            # why do we save this info?
                # we need this names because it's give us the
                # DNA sequence (STR) that we need to search it in DNA
    STR = {temp[i]: 0 for i in range(0, len(temp))}

    # TODO: Read DNA sequence file into a variable
    DNA = ""
    with open(sys.argv[2]) as file:
        DNA = file.read()

    # TODO: Find longest match of each STR in DNA sequence

    for str in STR:
        str_len = len(str)
        dna_len = len(DNA)
        for c in range(0, dna_len):
            if DNA[c:c + str_len] == str:
                c += str_len
                count = 1
                for i in range(c , dna_len, str_len):
                    if DNA[i:i + str_len] == str:
                        c += str_len
                        count += 1
                    else:
                        if count > STR[str]:
                            STR[str] = count
                        break

    # TODO: Check database for matching profiles
    for human in database:
        for str in STR:
           if int(human[str]) != STR[str]:
               break
        else:
            print(human['name'])
            sys.exit(0)
    # if there is no match with any human in the dict
    print("No match")
    sys.exit(0)

main()
