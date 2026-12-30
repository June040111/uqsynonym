/** @file fileio.c
 * @author portfolio author
 * @brief function that read and check files for validation also it contains
 * check arguments '--order' and '--file'
 * @ai Wrote Code
 * @ai Inspiration
 * @ai Wrote Comments
 * @aitool Claude
 * @aitool ChatGPT
 */

#include "uqsynonym.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>

/** @brief detect arguments that if "--order" and(or) "--file" exist.
 * @param argc number of arguments
 * @param argv content of the arguments.
 * @param orderExist pointer stores when detect "--order" in the arguments.
 * @param fileExist pointer stores file name when detect "--file" in the
 * arguments.
 * @return first index of expressions
 * @error if detect empty arguments, overlapped, file dosn't exist, use "", or
 * still has --, it exit 5 by print_usage_error().
 * @ai Wrote Code
 * @aidetails Claude gave a frame and wrote code for strlen part that detect if
 * argument is null value. Also it assists using [0] to check if additional
 * arguments starts with a dash character.
 */

int check_args(int argc, char** argv, bool* orderExist, char** fileExist)
{
    int i;
    for (i = 1; i < argc; i++) {
        if (strlen(argv[i]) == 0) { // detect empty arguments
            print_usage_error();
        }

        if (strcmp(argv[i], "--order") == 0) {
            if (*orderExist
                    == true) { // detect overlapped "--order" code when loop
                print_usage_error();
            }
            *orderExist = true;
        } else if (strcmp(argv[i], "--file") == 0) {
            if (*fileExist != NULL // if --file exist again after loop or
                    || i + 1 >= argc) { // file doesn't exist afer --file
                                        // (ex./uq --file == argc[1])
                print_usage_error();
            }
            i++;
            if (strlen(argv[i]) == 0) { // if ./uqs --file "" -> error
                print_usage_error();
            }
            *fileExist = argv[i];
        } else if (argv[i][0] == '-') { // error if still - exist after options
            print_usage_error();
        } else {
            break;
        }
    }
    return i;
}

/** @brief free all pointer in thesaurus file which allocated into memory
 * @param lines triple char pointer that will be free
 * @param lineCount all number of lines which is stored
 * @return never returns
 * @ai Wrote Code
 * @aidetails ChatGPT wrote code of using [0] for free entire char in copy
 */
char* copy_string(const char* source)
{
    size_t length = strlen(source) + 1;
    char* copy = malloc(length);
    if (copy == NULL) {
        perror("uqsynonym: memory allocation failed");
        exit(EXIT_FAILURE);
    }
    memcpy(copy, source, length);
    return copy;
}

void free_lines(char*** lines, int lineCount)
{
    for (int i = 0; i < lineCount; i++) {
        if (lines[i] != NULL) {
            free(lines[i][0]); // free entire copy
            free(lines[i]); // free array of words
        }
    }
    free(lines); // all lines
}

/** @brief print message when receive an invalid command line.
 * @return never returns
 * @ai Not Used
 */
void print_usage_error(void)
{
    fprintf(stderr,
            "Usage: uqsynonym [--order] [--file filename] [clue|query ...]\n");
    exit(EXIT_USAGE);
}

/** @brief if filename is null, use default file or open new file with read
 * mode.
 * @param fileName this pointer indicates the name of the file.
 * @returns file pointer that caller can use in main.
 * @error if file pointer can't be open for reading, it displays stderr and exis
 * status 11
 * @ai Inspiration
 * @aidetails Claude advise what variable type and function are needed to open a
 * file if fileName exist Claude provide word "caller"
 */
FILE* file_open(char* fileName)
{
    if (fileName == NULL) {
        fileName = "data/synonyms.txt";
    }

    FILE* fp = fopen(fileName, "r"); // fopen function read name and put to fp
    if (fp == NULL) {
        fprintf(stderr, "uqsynonym: unable to read from file \"%s\"\n",
                fileName);
        exit(EXIT_FILE);
    }
    return fp;
}

/** @brief allocate file content with split function to memory.
 * @param fp brought file pointer for reading a file.
 * @param lineCount is to comprehend total number in the array from the file.
 * @param fileName is for case if new File assigned
 * @returns 2D array containing all lines read from the file.
 * @error if file has no alphabet character, incorrect of comma, or duplicate
 * exist, error message and ends with exit status code 13
 * @ref learn and use function 'split_string_on_comma' by referencing man page
 * in the moss
 * @ai Wrote Comments
 * @ai Wrote Code
 * @aidetails use for comments in @return part. Claude wrote strcspn for
 *            delete \n and lines part except realloc.
 */
static char** split_comma_line(char* line)
{
    int count = 1;
    for (char* p = line; *p; p++) {
        if (*p == ',') count++;
    }
    char** words = calloc((size_t)count + 1, sizeof(char*));
    if (words == NULL) {
        perror("uqsynonym: memory allocation failed");
        exit(EXIT_FAILURE);
    }
    int index = 0;
    char* start = line;
    for (char* p = line; ; p++) {
        if (*p == ',' || *p == '\0') {
            size_t length = (size_t)(p - start);
            words[index] = malloc(length + 1);
            if (words[index] == NULL) {
                perror("uqsynonym: memory allocation failed");
                exit(EXIT_FAILURE);
            }
            memcpy(words[index], start, length);
            words[index][length] = '\0';
            index++;
            if (*p == '\0') break;
            start = p + 1;
        }
    }
    return words;
}

char*** read_file(FILE* fp, int* lineCount, char* fileName)
{
    char buffer[BUFFER_SIZE];
    char*** lines = NULL; // multidimentional of array, (2D)
    *lineCount = 0;

    int lineNum = 0;

    while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {

        lineNum++;
        buffer[strcspn(buffer, "\n")] = '\0'; // return where '\n' is placed by
                                              // strcspn and change to '\0'
        if (!valid_line(buffer)) {
            fprintf(stderr, "%s:%d invalid line in thesaurus file\n", fileName,
                    lineNum);
            exit(EXIT_NEW_FILE_INVALID); // check file validity
        }

        char* copy = malloc(sizeof(char) * (strlen(buffer) + 1));
        strcpy(copy, buffer);

        char** words = split_comma_line(copy); // split comma-separated words

        if (read_duplicate(words)) {
            fprintf(stderr, "%s:%d invalid line in thesaurus file\n", fileName,
                    lineNum);
            exit(EXIT_NEW_FILE_INVALID); // check duplication using
                                         // split_string..()
        }
        lines = realloc(lines,
                sizeof(char**)
                        * (*lineCount + 1)); // add more line to the memory
        lines[*lineCount] = words;
        (*lineCount)++;
    }
    return lines;
}

/** @brief check if new thesaurus file has proper rules
 * @param line each line in the file that will be checked
 * @return if file doesn't follow rules, 0 or if file has follow
 * proper rule, (except duplication) 1.
 * @ai Inspiration
 * @aidetails ChatGPT suggested devide to 2 functions as checking
 * duplication is better for after the split_string..()
 */
int valid_line(char* line)
{
    if (strlen(line) == 0) {
        return 0; // if line is none
    }

    int wordCount = 1;
    for (int i = 0; line[i]; i++) {

        if (line[i] == ',') {
            wordCount++;

            if (line[i + 1] == '\0') {
                return 0; // cannot finish with ,
            }
        } else if (!isalpha(line[i])) {
            return 0; // only alphabet
        }
    }
    if (wordCount < 2) {
        return 0; // word should be more than 2
    }

    return 1;
}

/** @brief check between first word and the others for
 * preventing duplication
 * @param words at each line in the file that is checking for duplication
 * @return if words are duplicated, returns 1, but if it doesn't 0
 * @ai Wrote Code
 * @aidetails ChatGPT wrote for loop for checking duplication
 */
int read_duplicate(char** words)
{
    for (int i = 0; words[i];
            i++) { // check first [i] words and next [j] with loop
        for (int j = i + 1; words[j]; j++) {
            if (strcasecmp(words[i], words[j]) == 0) {
                return 1; // if same read failed
            }
        }
    }
    return 0;
}
