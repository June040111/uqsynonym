/** @file match.c
 * @author portfolio author
 * @brief function that matching synonyms and check expression format
 * @ai Wrote Code
 * @ai Wrote Comments
 * @ai Debugging
 * @ai Inspiration
 * @aitool ChatGPT
 * @aitool Claude
 */

#include "uqsynonym.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

/** @brief print message when expression is valid
 * @param q parsed expression(->query) which consist of clue, optional length,
 * and pattern
 * @return never returns
 * @ai Inspiration
 * @aidetails ChatGPT provided the idea to create function void print_true for
 * making shorter match_synonym function.
 * @ai Wrote Comments
 * @aidetails ChatGPT paraphrase "@param" part that i wrote before
 */
void print_true(Query q)
{
    if (q.length != -1) {
        printf("***** Synonyms of word \"%s\" (%d letters long):\n", q.clue,
                q.length);
    } else if (q.pattern != NULL) {
        printf("***** Synonyms of word \"%s\" (matching search pattern "
               "\"%s\"):\n",
                q.clue, q.pattern);
    } else {
        printf("***** Synonyms of word \"%s\":\n", q.clue);
    }
}

/** @brief print error message when expression is invalid
 * @param q parsed expression (-> query) which consist of clue, optional length,
 * and pattern
 * @return never returns
 * @ai Inspiration
 * @aidetails ChatGPT provided the idea to create function "void print_true"
 */
void print_fail(Query q)
{
    if (q.length != -1) {
        printf("***** Synonyms of word \"%s\" (%d letters long): None found\n",
                q.clue, q.length);
    } else if (q.pattern != NULL) {
        printf("***** Synonyms of word \"%s\" (matching search pattern "
               "\"%s\"): None found\n",
                q.clue, q.pattern);
    } else {
        printf("***** Synonyms of word \"%s\": None found\n", q.clue);
    }
}

/** @brief find and match synonyms fin the 2D word file using for loop
 * @param lines consist of arrays of words
 * @param lineCount necessary where the line which contains clue
 * @param q word that user wrote
 * @param orderExist used when checking "--order" exist
 * @return if synonyms were found and printed, 0, or if no match found, '14'
 * @error if clue doesn't match or options doesn't match, it will exit with
 * status '14'
 * @ref learn strcasecmp by man
 * @ai Wrote Code
 * @aidetails Claude wrote the code where if(match == false) part for preventing
 * overlapped printf. Also checked my code and changed from strcmp to strcasecmp
 * ChatGPT suggested using function to print_true and print_fail for prevent too
 * long codes in this funciton Also wrote if statement consist of qsort function
 * and statement match fails if fails
 * @ai Debugging
 * @aidetails ChatGPT debugs that putting 'size_t' before q.length as avoiding
 * compile error (reason: strlen type is unsigned(size_t) but q.lenth is
 * signed(int) so compiler gives warning
 */
int match_synonyms(char*** lines, int lineCount, Query q, bool orderExist)
{
    int match = 0, count = 0;
    char* results[MAX_RESULTS];
    for (int i = 0; i < lineCount; i++) {
        for (int j = 0; lines[i][j] != NULL; j++) { // find clue
            if (strcasecmp(q.clue, lines[i][j]) == 0) {
                for (int k = 0; lines[i][k] != NULL; k++) { // find synonyms
                    if (strcasecmp(q.clue, lines[i][k]) == 0) {
                        continue; // if clue == word, skip
                    }

                    char* word = lines[i][k]; // store synonyms to word
                    if ((q.length != -1 // if not use '#'
                                && strlen(word) // if length different
                                        != (size_t)q.length)
                            || (q.pattern != NULL
                                    && !match_pattern( // if not use '/'
                                            word,
                                            q.pattern))) { // if pattern diff
                        continue;
                    }
                    if (!orderExist) { // if "--order" unexist
                        if (match == 0) { // if still not printing out nothing
                            print_true(q);
                        }
                        printf("%s\n", word);
                        match = 1;
                    } else {
                        if (!check_duplicate(word, results, count)) {
                            results[count++] // if not duplicated, put in
                                    = word; // to the result(array of char)
                        }
                    }
                }
            }
        }
    }
    if (orderExist && count > 0) {
        print_true(q);
        qsort(results, count, sizeof(char*), compare); // start qsort
        for (int i = 0; i < count; i++) {
            printf("%s\n", results[i]); // outcome of comparing
        }
        return 0;
    }
    if ((orderExist && count == 0) || (!orderExist && match == 0)) {
        print_fail(q); // if nosynonym or no matching synonyms
        return EXIT_NOSYNS;
    }
    return 0;
}

/** @brief check duplicates that compare between the expression and the word in
 * the loop
 * @param word the expression(word) being compared
 * @param results the array of word in the for loop
 * @param count number of words in the array when checking words of all lines
 * which is related to the expression in the loop
 * @return if words are duplicated, return 1 or if it's not, return 0.
 * @ai Wrote Code
 * @aidetails ChatGPT wrote this function name and the parameters. AI provided
 * frame of codes inside.
 */
int check_duplicate(char* word, char** results, int count)
{
    for (int i = 0; i < count; i++) { // check word which in the count
        if (strcasecmp(word, results[i])
                == 0) { // if word == result, means overlap
            return 1;
        }
    }
    return 0;
}

/** @brief compare two words(expressions) for sorting with ASCII
 * @param a void type of word. qsort require const void* for forbid modifying
 * value
 * @param b also type of word. qsort require const void* for forbit modifying
 * value
 * @return value of comparison based on ASCII order strcasecmp or strcmp(if
 * overlapped)
 * @ai Wrote Code
 * @aidetails ChatGPT suggested using compare function which need for qsort and
 * comparison using strcasemp and strcmp
 */
int compare(const void* a, const void* b)
{
    char* w1 = *(char**)a; // pointer to char* and put out value
    char* w2 = *(char**)b;

    int outcome = strcasecmp(w1, w2); // firstly compare words without case
    if (outcome == 0) {
        return strcmp(w1, w2); // if words same, then compare difference between
                               // w1 and w2 with ASCII (-/+)
    }
    return outcome; // if word different, compare two words with ASCII order
}
