#ifndef ERROR_H
#define ERROR_H

/**
 * @file error.h
 * @brief print error message functions
 *
 * provide functions to print different error templates
 * for password generation
 */

/**
 * @brief print a fatal error message to stderr and exit
 *
 * @param msg the message to print before exiting
 */
void error_fatal(const char *msg);

/**
 * @brief print a formatted error message to stderr
 *
 * example: "error: length (1) is too short for required character types (4)"
 *
 * @param len the requested password length
 * @param req the required character types
 */
void error_length_mismatch(int len, int req);

/**
 * @brief print an error message for invalid (non-positive) length
 */
void error_length_invalid(void);

/**
 * @brief print an error for password length exceeding the max value
 *
 * @param max the maximum allowed password length
 */
void error_length_exceed_max(long max);

#endif // ERROR_H
