#ifndef ID3_WRITER_H
#define ID3_WRITER_H

#include "id3_reader.h"
#include "id3_utils.h"
#include "error_handling.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_TAG_BODY  (64u * 1024u * 1024u)  /* refuse tags bigger than 64 MB */
#define MAX_VALUE_LEN 0xFFFFFFu              /* v2.2 frame size is only 3 bytes */
#define NUM_FIELDS    7

/**
 * @brief Writes the ID3 tags to an MP3 file.
 *
 * @param filename The name of the MP3 file.
 * @param data Pointer to the TagData structure containing the ID3 tags.
 * @return 0 on success, non-zero on failure.
 */
int write_id3_tags(const char *filename, const TagData *data);

/**
 * @brief Edits one tag of an MP3 file.
 *
 * @param filename The name of the MP3 file.
 * @param tag      Modifier: -t -T -a -A -y -g -c.
 * @param value    New value (year must be 4 digits, track must be a number).
 * @return 0 on success, non-zero on failure.
 */
int edit_tag(const char *filename, const char *tag, const char *value);

#endif // ID3_WRITER_H
