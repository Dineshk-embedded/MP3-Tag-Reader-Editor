#ifndef ERROR_HANDLING_H
#define ERROR_HANDLING_H

#include <stdio.h>
#include <string.h>

/**
 * @brief Prints an error message in the form "ERROR : <message>".
 */
void display_error(const char *message);

/**
 * @brief Checks whether a file starts with an ID3v2 tag.
 * @return 1 if the tag is present, 0 if not, -1 if the file cannot be opened.
 */
int check_id3_tag_presence(const char *filename);

#endif // ERROR_HANDLING_H
