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
    strs = []
    with open(sys.argv[1]) as file:
        strs = next(csv.reader(file))  # save the headr in str

    # TODO: Read DNA sequence file into a variable
    dna = ""
    with open(sys.argv[2]) as f_DNA:
        dna = f_DNA.read()

    # TODO: Find longest match of each STR in DNA sequence
    strs_match = []
    for i in strs:
        str = longest_match(dna, i)
        strs_match.append(str)
    # creat a dict for strs
    str_dict = dict(zip(strs, strs_match))

    del strs_match
    del dna
    del str
    del row
    del file
    del f_DNA

    # TODO: Check database for matching profiles
    # so, now i have (strs = name of all strs), (people_data = str data for every human), (str_dict = how many strs repet in DNA.txt)

    for human in database:
        str_dict['name'] = human['name']
        for i in range(1, len(strs)):
            key = strs[i]
            if int(human[key]) != str_dict[key]:
                break
        else:
            print(human['name'])
            sys.exit(0)
    # if there is no match with any human in the dict
    print("No match")
    sys.exit(0)


def longest_match(sequence, subsequence):
    """Returns length of longest run of subsequence in sequence."""

    # Initialize variables
    longest_run = 0
    subsequence_length = len(subsequence)
    sequence_length = len(sequence)

    # Check each character in sequence for most consecutive runs of subsequence
    for i in range(sequence_length):

        # Initialize count of consecutive runs
        count = 0

        # Check for a subsequence match in a "substring" (a subset of characters) within sequence
        # If match, move substring to next potential match in sequence
        # Continue moving substring and checking for matches until out of consecutive matches
        while True:

            # Adjust substring start and end
            start = i + count * subsequence_length
            end = start + subsequence_length

            # If there is a match in the substring
            if sequence[start:end] == subsequence:
                count += 1

            # If there is no match in the substring
            else:
                break

        # Update most consecutive matches found
        longest_run = max(longest_run, count)

    # After checking for runs at each character in seqeuence, return longest run found
    return longest_run


main()
