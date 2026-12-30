/** @file uqsynonym.h
 * @author portfolio author
 * @brief header file contains uqsyonnym's declaration of function
 * and definition
 * @ai Wrote Code
 * @aitool ChatGPT
 */

#ifndef UQSYNONYM_H
#define UQSYNONYM_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

#define BUFFER_SIZE 1024
#define MAX_RESULTS 1000
#define EXIT_USAGE 5
#define EXIT_FILE 11
#define EXIT_NOSYNS 14
#define EXIT_NEW_FILE_INVALID 13
#define EXIT_INVALID 18
#define MAX_LENGTH 13
#define MIN_LENGTH 2

/** @brief contains parsed expression(query) which are clue and optional
 * constraints
 * @ai Wrote Code
 * @aidetails ChatGPT wrote this code and I modified the comments
 */
typedef struct {
    char* clue; ///<  the word doesn't have any optional settings
    int length; ///< length condition when using '#'
    char* pattern; ///< pattern condition when using '/'
} Query;

char* copy_string(const char* source);
void free_lines(char*** lines, int lineCount);
void print_usage_error(void);
int check_args(int argc, char** argv, bool* orderExist, char** fileExist);
FILE* file_open(char* fileName);
char*** read_file(FILE* fp, int* lineCount, char* fileName);
int valid_line(char* line);
int read_duplicate(char** words);
int match_synonyms(char*** lines, int lineCount, Query q, bool orderExist);
int check_duplicate(char* word, char** results, int count);
int compare(const void* a, const void* b);
int stdin_welcome(char*** lines, int lineCount, bool orderExist);
int valid_clue(char* expr, char stopChar);
int valid_length(char* expr, char* numPtr);
int valid_pattern(char* expr, char* patPtr);
int valid_expression(char* expr);
Query parse_expression(char* expr);
int match_pattern(char* word, char* pattern);

#endif // UQSYNONYM_H
