/** @file validate.c
 * @author portfolio author
 * @brief checking validation of expressions and it returns 0 or error value
 * with stderr. Contains stdin function aswell
 * @ai Wrote Code
 * @ai Debugging
 * @aitool ChatGPT
 */

#include "uqsynonym.h"

#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <stdlib.h>

/** @brief display welcome message and repeat users to search expressions until
 * EOF
 * @param lines for searching clue
 * @param lineCount the number of lines which includes clue
 * @param orderExist used when "--order" exist
 * @return never returns
 * @error print out errors which depends on the option
 * @ai Wrote Code
 * @aidetails for repeating "Enter search expression: ", ChatGPT wrote
 * 'while(1){}' code
 */
int stdin_welcome(char*** lines, int lineCount, bool orderExist)
{
    printf("Welcome to uqsynonym by portfolio author\n");

    char buffer[BUFFER_SIZE];
    int maxExit = 0;

    while (1) {
        printf("Enter search expression: ");

        if (fgets(buffer, BUFFER_SIZE, stdin) == NULL) {
            break;
        }
        buffer[strcspn(buffer, "\n")] = '\0';

        int result;
        if (valid_expression(buffer)) { // match if clue/query exist

            char* copy = copy_string(buffer); // for prevent original file
            Query q = parse_expression(copy);

            result = match_synonyms(lines, lineCount, q, orderExist);

            free(copy);
        } else {
            result = EXIT_INVALID;
        }
        if (result > maxExit) {
            maxExit = result;
        }
    }

    return maxExit;
}

/** @brief check if expression has only letters
 * @param expr input expression by user
 * @param stopChar temporary stop checking clue for detect '#', '/' (will be
 * define in invalid_exp)
 * @return if invalid 0 or if valid 1
 * @ai Wrote Code
 * @aidetails Claude wrote code of isalpha and lib of ctype.h
 */
int valid_clue(char* expr, char stopChar)
{
    if (expr[0] == stopChar) { // checking ("") vacant string
        fprintf(stderr,
                "Clue \"%s\" not valid. Clues must contain only letters (and "
                "at least one letter).\n",
                expr);
        return 0;
    }

    for (int i = 0; expr[i] != stopChar; i++) {
        if (!isalpha(expr[i])) { // check if expression is all alphabet until
                                 // query appear (stopChar)
            fprintf(stderr,
                    "Clue \"%s\" not valid. Clues must contain only letters "
                    "(and at least one letter).\n",
                    expr);
            return 0;
        }
    }
    return 1;
}

/** @brief check length and validation of '#' num query
 * @param expr input expression by user
 * @param numPtr pointer to '#' (will define in invalid_expression)
 * @return if invalid, 0 or valid, 1
 * @ai Wrote Code
 * @aidetails Claude wrote numPtr which will be define in invalid_expression &
 * isdigit Code
 */
int valid_length(char* expr, char* numPtr)
{
    for (int i = 1; numPtr[i] != '\0'; i++) {
        if (!isdigit(numPtr[i])) { // after '#', if not digit, error
            fprintf(stderr,
                    "Query \"%s\" is not valid. Lengths must be between 2 and "
                    "13 inclusive.\n",
                    expr);
            return 0;
        }
    }

    int num = atoi(numPtr + 1);
    if (numPtr[1] == '0' || num < MIN_LENGTH
            || num > MAX_LENGTH) { // after '#', if start w/0, or <2, >13, error
        fprintf(stderr,
                "Query \"%s\" is not valid. Lengths must be between 2 and 13 "
                "inclusive.\n",
                expr);
        return 0;
    }
    return 1;
}

/** @brief check length and validation of slash / pattern
 * @param expr input expression by user
 * @param patPtr pointer to '/' (will define in invalid_expression)
 * @return if invalid, 0 or valid, 1
 * @ai Wrote Code
 * @aidetails Claude debug && patPtr[i] != '.'
 * @ai Debugging
 * @aidetails put , instead of ; in for loop
 */
int valid_pattern(char* expr, char* patPtr)
{
    int patLen = strlen(patPtr + 1);
    if (patLen < MIN_LENGTH || patLen > MAX_LENGTH) {
        fprintf(stderr,
                "Query \"%s\" is invalid. Patterns must contain at least one "
                "wildcard and between 2 and 13 letters/wildcards\n",
                expr);
        return 0;
    }

    int wildcardCount = 0;
    for (int i = 1; patPtr[i] != '\0'; i++) {
        if (!isalpha(patPtr[i])
                && patPtr[i] != '.') { // error when after '/' not contain
                                       // alphabet and '.'
            fprintf(stderr,
                    "Query \"%s\" is invalid. Patterns must contain at least "
                    "one wildcard and between 2 and 13 letters/wildcards\n",
                    expr);
            return 0;
        }
        if (patPtr[i] == '.') {
            wildcardCount++;
        }
    }
    // check '.'
    if (wildcardCount == 0) {
        fprintf(stderr,
                "Query \"%s\" is invalid. Patterns must"
                " contain at least one wildcard and between 2 and"
                " 13 letters/wildcards\n",
                expr);
        return 0;
    }
    return 1;
}

/** @brief validate clue,query expression (use in main)
 * @param expr input expression by user
 * @return if valid, 1 or invalid, 0
 * @ai Wrote Code
 * @aidetails Claude wrote define code line (i.e. char* numPtr =...)
 */
int valid_expression(char* expr)
{
    if (strchr(expr, '#') && strchr(expr, '/')) {
        fprintf(stderr,
                "Query \"%s\" is invalid. Lengths must be between 2 and 13 "
                "inclusive.\n",
                expr);
        return 0;
    }
    if (strchr(expr, '#') != NULL) {
        char* numPtr = strchr(expr, '#'); // number and define '#' here
        if (valid_clue(expr, '#') == 0) {
            return 0;
        }
        if (valid_length(expr, numPtr) == 0) {
            return 0;
        }
    } else if (strchr(expr, '/') != NULL) {
        char* patPtr = strchr(expr, '/'); // pattern and define '/' here
        if (valid_clue(expr, '/') == 0) {
            return 0;
        }
        if (valid_pattern(expr, patPtr) == 0) {
            return 0;
        }
    } else {
        if (valid_clue(expr, '\0') == 0) {
            return 0; // case if only clue exist
        }
    }
    return 1;
}

/** @brief parse the expressions by '#' and '/' for checking case if expression
 * has the option
 * @param expr input expression by user
 * @return query(expression) that consist of clue or parsed to '#' or '/'
 * depends on the option
 * @ai Wrote Code
 * @aidetails ChatGPT provided if command using struct Query
 */
Query parse_expression(char* expr)
{
    Query q;
    q.length = -1;
    q.pattern = NULL; // initialize

    char* hash = strchr(expr, '#'); // read since hash
    char* slash = strchr(expr, '/'); // read since slash

    if (hash != NULL) {
        *hash = '\0'; //'#' become last place and split
        q.clue = expr;
        q.length = atoi(hash + 1);
    } else if (slash != NULL) {
        *slash = '\0'; //'/' become last place and split
        q.clue = expr;
        q.pattern = slash + 1;
    } else {
        q.clue = expr; // case if only clue
    }
    return q;
}

/** @brief check if word and pattern match
 * @param word word stores in the file
 * @param pattern word input by user
 * @return if length or character is different, 0 or if all same, 1
 * @ai Wrote Code
 * @aidetails ChatGPT wrote parameter and suggested using strlen for length and
 * tolower for chatacter matching
 */
int match_pattern(char* word, char* pattern)
{
    if (strlen(word) != strlen(pattern)) { // word == file, pattern == user
                                           // input
        return 0;
    }

    for (int i = 0; word[i] != '\0'; i++) {
        if (pattern[i] == '.') {
            continue;
        }
        if (tolower(pattern[i])
                != tolower(word[i])) { // if character doensn't match
            return 0;
        }
    }
    return 1;
}
