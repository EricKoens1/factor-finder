#!/usr/bin/env python3
"""
Factor Finder Program
Author: EricKoens1
Description: Finds all positive and negative factors of a given integer.
             Uses the optimized square root method for efficiency.
"""

import math  # We'll use math.sqrt() for the optimized algorithm


def get_valid_input():
    """
    Gets valid integer input from the user.
    Handles edge cases like:
    - Zero (which has infinite factors)
    - Negative numbers (we'll convert to positive)
    - Non-integer inputs (letters, decimals, etc.)

    Returns:
        int: A valid positive integer from user input
    """
    while True:  # Keep looping until we get valid input
        try:
            # Get input from user and try to convert to integer
            user_input = input("Enter an integer to find its factors: ")
            number = int(user_input)  # This will raise ValueError if not a number

            # Check for zero - special case
            if number == 0:
                print("Error: Zero has infinite factors. Please enter a non-zero integer.")
                continue  # Go back to start of loop

            # If user enters negative number, we'll use its absolute value
            if number < 0:
                print(f"Converting {number} to positive: {abs(number)}")
                number = abs(number)

            # If we get here, we have a valid positive integer
            return number

        except ValueError:
            # This catches non-integer inputs like "abc", "12.5", etc.
            print("Error: Please enter a valid integer (whole number).")
            # Loop continues, asking for input again


def find_factors_optimized(n):
    """
    Finds all factors of a number using the optimized square root method.

    How it works:
    - Instead of checking every number from 1 to n, we only check up to sqrt(n)
    - When we find a factor i, we know n/i is also a factor (factor pairs)
    - Example: For 36, when we find 4 is a factor, we know 36/4=9 is also a factor

    Args:
        n (int): The positive integer to find factors for

    Returns:
        list: Sorted list of all factors (positive and negative)
    """
    factors = []  # Empty list to store all factors we find

    # Only need to check up to square root of n
    # math.sqrt() returns a float, int() converts it to integer
    # We add 1 because range() is exclusive at the end
    limit = int(math.sqrt(n)) + 1

    # Loop through potential factors from 1 to sqrt(n)
    for i in range(1, limit):
        # Check if i divides n evenly (remainder is 0)
        if n % i == 0:
            # i is a factor, so add both positive and negative
            factors.append(i)
            factors.append(-i)

            # n/i is also a factor (the paired factor)
            paired_factor = n // i  # Use // for integer division

            # Only add the pair if it's different from i
            # This prevents duplicates for perfect squares
            # Example: For 25, when i=5, paired_factor is also 5
            if paired_factor != i:
                factors.append(paired_factor)
                factors.append(-paired_factor)

    # Sort the factors from smallest to largest
    # This will put negative numbers first, then positive
    factors.sort()

    return factors


def display_factors(number, factors):
    """
    Displays the factors in a nice formatted output.

    Args:
        number (int): The original number
        factors (list): List of all factors
    """
    print(f"\nFactors of {number}:")
    print("-" * 40)  # Print a line separator

    # Join all factors with commas and display
    # map(str, factors) converts each number to string for joining
    factors_string = ", ".join(map(str, factors))
    print(factors_string)

    # Show count of total factors
    print(f"\nTotal factors found: {len(factors)}")


def main():
    """
    Main function that runs the program.
    This coordinates all the pieces together.
    """
    # Print welcome message
    print("=" * 40)
    print("Factor Finder Program")
    print("=" * 40)
    print()

    # Step 1: Get valid input from user
    number = get_valid_input()

    # Step 2: Find all factors using optimized algorithm
    factors = find_factors_optimized(number)

    # Step 3: Display the results
    display_factors(number, factors)

    print("\nThank you for using Factor Finder!")


# This is Python's way of saying "only run main() if this file is executed directly"
# If someone imports this file, main() won't run automatically
if __name__ == "__main__":
    main()
