/*
 * Factor Finder Program - C Implementation
 * Author: EricKoens1
 * Description: Finds all positive and negative factors of a given integer.
 *              Uses the optimized square root method for efficiency.
 *
 * Compilation: gcc factor_finder.c -o factor_finder -lm
 * Run: ./factor_finder
 *
 * Note: The -lm flag links the math library for sqrt()
 */

#include <stdio.h>   // For input/output functions (printf, scanf)
#include <stdlib.h>  // For abs(), malloc(), free()
#include <math.h>    // For sqrt() function
#include <string.h>  // For string manipulation
#include <ctype.h>   // For isdigit() to validate input

// Define maximum input buffer size for reading user input
#define MAX_INPUT 100

/*
 * Function: is_valid_integer
 * --------------------------
 * Checks if a string represents a valid integer.
 * Handles negative numbers and leading/trailing spaces.
 *
 * str: The string to validate
 *
 * Returns: 1 if valid integer, 0 if not
 */
int is_valid_integer(const char *str) {
    // Skip leading whitespace
    while (*str == ' ' || *str == '\t') {
        str++;
    }

    // Check for optional negative sign
    if (*str == '-' || *str == '+') {
        str++;
    }

    // Must have at least one digit
    if (*str == '\0') {
        return 0;  // Empty string or just a sign
    }

    // Check that all remaining characters are digits
    while (*str != '\0' && *str != '\n') {
        if (!isdigit(*str) && *str != ' ' && *str != '\t') {
            return 0;  // Found non-digit character
        }
        str++;
    }

    return 1;  // Valid integer
}

/*
 * Function: get_valid_input
 * -------------------------
 * Gets valid integer input from the user.
 * Handles edge cases:
 * - Zero (which has infinite factors)
 * - Negative numbers (converts to positive)
 * - Non-integer inputs
 *
 * Returns: A valid positive integer
 */
int get_valid_input(void) {
    char input[MAX_INPUT];  // Buffer to store user input as string
    int number;

    // Keep looping until we get valid input
    while (1) {
        printf("Enter an integer to find its factors: ");

        // Read a line of input (up to MAX_INPUT characters)
        // fgets is safer than scanf because it prevents buffer overflow
        if (fgets(input, MAX_INPUT, stdin) == NULL) {
            printf("Error reading input. Please try again.\n");
            continue;
        }

        // Check if input is a valid integer format
        if (!is_valid_integer(input)) {
            printf("Error: Please enter a valid integer (whole number).\n");
            continue;
        }

        // Convert string to integer
        // sscanf returns the number of successfully converted items
        if (sscanf(input, "%d", &number) != 1) {
            printf("Error: Please enter a valid integer (whole number).\n");
            continue;
        }

        // Check for zero - special case
        if (number == 0) {
            printf("Error: Zero has infinite factors. Please enter a non-zero integer.\n");
            continue;
        }

        // If negative, convert to positive
        if (number < 0) {
            printf("Converting %d to positive: %d\n", number, abs(number));
            number = abs(number);
        }

        // Valid positive integer found!
        return number;
    }
}

/*
 * Function: compare_ints
 * ----------------------
 * Comparison function for qsort().
 * Sorts integers in ascending order.
 *
 * a, b: Pointers to integers to compare
 *
 * Returns: negative if a < b, 0 if a == b, positive if a > b
 */
int compare_ints(const void *a, const void *b) {
    // Cast void pointers to int pointers and dereference
    int int_a = *(const int *)a;
    int int_b = *(const int *)b;

    // Return difference for sorting
    return int_a - int_b;
}

/*
 * Function: find_factors_optimized
 * --------------------------------
 * Finds all factors of a number using the optimized square root method.
 *
 * How it works:
 * - Only check numbers up to sqrt(n)
 * - When we find factor i, we also know n/i is a factor
 * - Store factors in dynamically allocated array
 *
 * n: The positive integer to find factors for
 * count: Pointer to store the number of factors found
 *
 * Returns: Pointer to dynamically allocated array of factors
 *          (caller must free this memory!)
 */
int* find_factors_optimized(int n, int *count) {
    // Allocate initial array for factors
    // In worst case, factors ≈ 2*sqrt(n)*2 (for pos/neg pairs)
    int capacity = 100;  // Start with capacity for 100 factors
    int *factors = (int *)malloc(capacity * sizeof(int));

    // Check if memory allocation succeeded
    if (factors == NULL) {
        fprintf(stderr, "Error: Memory allocation failed!\n");
        exit(1);
    }

    *count = 0;  // Initialize factor count

    // Only need to check up to square root of n
    int limit = (int)sqrt(n) + 1;

    // Loop through potential factors from 1 to sqrt(n)
    for (int i = 1; i < limit; i++) {
        // Check if i divides n evenly
        if (n % i == 0) {
            // Need to expand array if we're at capacity
            if (*count + 4 > capacity) {  // +4 because we might add 4 factors
                capacity *= 2;  // Double the capacity
                factors = (int *)realloc(factors, capacity * sizeof(int));
                if (factors == NULL) {
                    fprintf(stderr, "Error: Memory reallocation failed!\n");
                    exit(1);
                }
            }

            // Add positive and negative factor
            factors[*count] = i;
            (*count)++;
            factors[*count] = -i;
            (*count)++;

            // Calculate paired factor
            int paired_factor = n / i;

            // Only add pair if different from i (avoids duplicates for perfect squares)
            if (paired_factor != i) {
                factors[*count] = paired_factor;
                (*count)++;
                factors[*count] = -paired_factor;
                (*count)++;
            }
        }
    }

    // Sort the factors array in ascending order
    // qsort is C's built-in sorting function
    qsort(factors, *count, sizeof(int), compare_ints);

    return factors;  // Return pointer to array (caller must free!)
}

/*
 * Function: display_factors
 * -------------------------
 * Displays the factors in a nice formatted output.
 *
 * number: The original number
 * factors: Array of all factors
 * count: Number of factors in array
 */
void display_factors(int number, int *factors, int count) {
    printf("\nFactors of %d:\n", number);
    printf("----------------------------------------\n");

    // Print all factors separated by commas
    for (int i = 0; i < count; i++) {
        printf("%d", factors[i]);
        if (i < count - 1) {  // Don't print comma after last factor
            printf(", ");
        }
    }
    printf("\n");

    // Show total count
    printf("\nTotal factors found: %d\n", count);
}

/*
 * Function: main
 * --------------
 * Main function that runs the program.
 * Coordinates all the pieces together.
 */
int main(void) {
    // Print welcome message
    printf("========================================\n");
    printf("Factor Finder Program (C Version)\n");
    printf("========================================\n");
    printf("\n");

    // Step 1: Get valid input from user
    int number = get_valid_input();

    // Step 2: Find all factors using optimized algorithm
    int count = 0;  // Will be set by find_factors_optimized
    int *factors = find_factors_optimized(number, &count);

    // Step 3: Display the results
    display_factors(number, factors, count);

    // Step 4: Clean up - free dynamically allocated memory
    // This is crucial in C to prevent memory leaks!
    free(factors);

    printf("\nThank you for using Factor Finder!\n");

    return 0;  // Return 0 to indicate successful execution
}
