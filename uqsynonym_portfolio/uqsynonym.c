/** @file uqsynonym.c
 * @author portfolio author
 * @brief main source file of a program that is able to search synonym of words.
 * @ai Wrote Code
 * @ai Inspiration
 * @ai Debugging
 * @ai Wrote Comments
 * @aitool Claude, ChatGPT
 */

#include "uqsynonym.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

/** @brief main function of this program.
 * @param argc the number of arguments
 * @param argv content of arguments
 * @returns the exit status of program
 * @error can print out all exit codes
 * @ai Wrote Code
 * @aidetails Claude wrote "char* fileExist = NULL" part. Claude wrote if
 * statement for check the case of valid expression before match synonyms.
 */
int main(int argc, char** argv)
{
    bool orderExist = false;
    char* fileExist = NULL;
    int lineCount = 0;

    int firstClue = check_args(argc, argv, &orderExist, &fileExist); // for
                                                                     // stdin
    char* actualFile = fileExist;
    if (actualFile == NULL) {
        actualFile = "data/synonyms.txt";
    }

    FILE* fp = file_open(fileExist);
    char*** lines = read_file(fp, &lineCount, actualFile);

    int maxExit = 0;
    int result;
    if (firstClue == argc) { // if no clue == {argc == firstWord} -> stdin
        int result = stdin_welcome(lines, lineCount, orderExist);
        free_lines(lines, lineCount);
        return result;
    }

    for (int i = firstClue; i < argc; i++) {

        if (valid_expression(argv[i])) { // when this function return 1,
                                         // which is no error, match start

            char* copy = copy_string(argv[i]); // for prevent original data
            Query q = parse_expression(copy);
            result = match_synonyms(lines, lineCount, q, orderExist);

            free(copy);
        } else {
            result = EXIT_INVALID; // exit value
        }
        if (result > maxExit) {
            maxExit = result;
        }
    }
    free_lines(lines, lineCount);
    return maxExit;
}
