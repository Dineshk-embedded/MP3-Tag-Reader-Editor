#include <stdlib.h>
#include <string.h>
#include "id3_utils.h"

/**
 * @brief Creates a TagData structure with every field set to NULL.
 * @return Pointer to the new structure, or NULL if memory is full.
 */
TagData* create_tag_data()
{
    TagData *data = (TagData *)calloc(1, sizeof(TagData));   /* calloc: all pointers start as NULL */
    return data;
}

/**
 * @brief Frees a TagData structure and all the strings inside it.
 */
void free_tag_data(TagData *data)
{
    if (data)
    {
        free(data->version);
        free(data->title);
        free(data->artist);
        free(data->album);
        free(data->year);
        free(data->comment);
        free(data->genre);
        free(data->track);
        free(data);
    }
}
