#ifndef ID3_UTILS_H
#define ID3_UTILS_H

typedef struct {                                                   // Structure to hold ID3 tag data.
    char *version; /**< Version of the ID3 tag */
    char *title;   /**< Title of the song */
    char *artist;  /**< Artist of the song */
    char *album;   /**< Album name */
    char *year;    /**< Year of release */
    char *comment; /**< Comment */
    char *genre;   /**< Genre */
    char *track;   /**< Track number */
    // Add other fields as needed
} TagData;

TagData* create_tag_data();

void free_tag_data(TagData *data);

#endif // ID3_UTILS_H
