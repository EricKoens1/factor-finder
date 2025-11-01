#!/usr/bin/env node
/**
 * Factor Finder Program - JavaScript (Node.js) Implementation
 * Author: EricKoens1
 * Description: Finds all positive and negative factors of a given integer.
 *              Uses the optimized square root method for efficiency.
 *
 * Run: node factor_finder.js
 */

// Import readline module for reading user input from console
// readline is built into Node.js, no installation needed
const readline = require('readline');

/**
 * Creates an interface for reading input/output
 * process.stdin = standard input (keyboard)
 * process.stdout = standard output (console)
 */
const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout
});

/**
 * Validates if a string represents a valid integer
 *
 * @param {string} str - The string to validate
 * @returns {boolean} - True if valid integer, false otherwise
 */
function isValidInteger(str) {
    // Trim whitespace from beginning and end
    str = str.trim();

    // Check if empty string
    if (str === '') {
        return false;
    }

    // Try to parse as integer
    // Number() converts string to number
    // Number.isInteger() checks if result is an integer (not decimal)
    const num = Number(str);

    // Check if conversion was successful and result is an integer
    // Number.isNaN checks if the value is "Not a Number"
    // Number.isInteger checks if it's a whole number
    return !Number.isNaN(num) && Number.isInteger(num);
}

/**
 * Gets valid integer input from the user using async/await
 * Handles edge cases:
 * - Zero (which has infinite factors)
 * - Negative numbers (converts to positive)
 * - Non-integer inputs (letters, decimals, etc.)
 *
 * @returns {Promise<number>} - A promise that resolves to a valid positive integer
 */
function getValidInput() {
    // Return a Promise so we can use async/await
    return new Promise((resolve) => {
        // Inner function that will be called recursively until valid input
        const askQuestion = () => {
            rl.question('Enter an integer to find its factors: ', (input) => {
                // Check if input is a valid integer
                if (!isValidInteger(input)) {
                    console.log('Error: Please enter a valid integer (whole number).');
                    askQuestion(); // Ask again
                    return;
                }

                // Convert string to integer
                let number = parseInt(input, 10); // Base 10 (decimal)

                // Check for zero - special case
                if (number === 0) {
                    console.log('Error: Zero has infinite factors. Please enter a non-zero integer.');
                    askQuestion(); // Ask again
                    return;
                }

                // If negative, convert to positive
                if (number < 0) {
                    console.log(`Converting ${number} to positive: ${Math.abs(number)}`);
                    number = Math.abs(number);
                }

                // Valid input found! Resolve the promise with the number
                resolve(number);
            });
        };

        // Start asking for input
        askQuestion();
    });
}

/**
 * Finds all factors of a number using the optimized square root method
 *
 * How it works:
 * - Only check numbers up to sqrt(n)
 * - When we find factor i, we also know n/i is a factor (factor pairs)
 * - Example: For 36, when we find 4, we know 36/4=9 is also a factor
 *
 * @param {number} n - The positive integer to find factors for
 * @returns {number[]} - Sorted array of all factors (positive and negative)
 */
function findFactorsOptimized(n) {
    // Create empty array to store factors
    const factors = [];

    // Only need to check up to square root of n
    // Math.sqrt() returns the square root
    // Math.floor() rounds down to nearest integer
    const limit = Math.floor(Math.sqrt(n)) + 1;

    // Loop through potential factors from 1 to sqrt(n)
    for (let i = 1; i < limit; i++) {
        // Check if i divides n evenly (remainder is 0)
        // The % operator gives the remainder of division
        if (n % i === 0) {
            // i is a factor, add both positive and negative
            factors.push(i);
            factors.push(-i);

            // Calculate the paired factor
            const pairedFactor = n / i;

            // Only add pair if different from i (prevents duplicates for perfect squares)
            // Example: For 25, when i=5, pairedFactor is also 5
            if (pairedFactor !== i) {
                factors.push(pairedFactor);
                factors.push(-pairedFactor);
            }
        }
    }

    // Sort the factors in ascending order (smallest to largest)
    // sort() with compare function: negative = a first, positive = b first
    factors.sort((a, b) => a - b);

    return factors;
}

/**
 * Displays the factors in a nice formatted output
 *
 * @param {number} number - The original number
 * @param {number[]} factors - Array of all factors
 */
function displayFactors(number, factors) {
    console.log(`\nFactors of ${number}:`);
    console.log('-'.repeat(40)); // Print 40 dashes

    // Join all factors with ", " and display
    // join() converts array to string with specified separator
    console.log(factors.join(', '));

    // Show total count of factors
    console.log(`\nTotal factors found: ${factors.length}`);
}

/**
 * Main function that runs the program
 * Uses async/await for cleaner asynchronous code
 */
async function main() {
    // Print welcome message
    console.log('='.repeat(40));
    console.log('Factor Finder Program (JavaScript/Node.js)');
    console.log('='.repeat(40));
    console.log();

    // Step 1: Get valid input from user
    // await pauses execution until getValidInput() completes
    const number = await getValidInput();

    // Step 2: Find all factors using optimized algorithm
    const factors = findFactorsOptimized(number);

    // Step 3: Display the results
    displayFactors(number, factors);

    console.log('\nThank you for using Factor Finder!');

    // Close the readline interface
    // This is necessary to end the program
    rl.close();
}

// Run the main function
// This is JavaScript's way of handling errors in async functions
main().catch((error) => {
    console.error('An error occurred:', error);
    rl.close();
    process.exit(1); // Exit with error code
});
