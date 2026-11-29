#ifndef ID3_READER_H
#define ID3_READER_H

#define MAX_TEXT_FRAME 65536
#include "id3_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Reads the ID3v2.2 / v2.3 tag of an MP3 file.
 * @return Newly allocated TagData (free with free_tag_data), or NULL on failure.
 */
TagData* read_id3_tags(const char *filename);

/**
 * @brief Prints the tag data in a table.
 */
void display_metadata(const TagData *data);

/**
 * @brief Reads and prints the tags of an MP3 file.
 * @return 0 on success, 1 on failure.
 */
int view_tags(const char *filename);

#endif // ID3_READER_H
