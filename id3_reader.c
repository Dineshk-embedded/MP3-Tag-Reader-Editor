/**
 * @file id3_reader.c
 * @brief Implementation of functions for reading ID3 tags from MP3 files.
 */

#include "id3_reader.h"
#include "error_handling.h"

static char *dup_string(const char *s)
{
    size_t n = strlen(s) + 1;
    char *p = malloc(n);
    if (p)
        memcpy(p, s, n);
    return p;
}

static char **field_for_id(TagData *d, const char *id)
{
    if (!strcmp(id, "TT2") || !strcmp(id, "TIT2")) return &d->title;
    if (!strcmp(id, "TP1") || !strcmp(id, "TPE1")) return &d->artist;
    if (!strcmp(id, "TAL") || !strcmp(id, "TALB")) return &d->album;
    if (!strcmp(id, "TYE") || !strcmp(id, "TYER")) return &d->year;
    if (!strcmp(id, "TRK") || !strcmp(id, "TRCK")) return &d->track;
    if (!strcmp(id, "TCO") || !strcmp(id, "TCON")) return &d->genre;
    if (!strcmp(id, "COM") || !strcmp(id, "COMM")) return &d->comment;
    return NULL;
}

static char *decode_text(const unsigned char *buf, size_t len, int enc)
{
    char *out = malloc(len + 1);
    size_t n = 0;
    if (!out)
        return NULL;

    if (enc == 1 || enc == 2)               /* UTF-16: keep ASCII range only */
    {
        size_t i = 0;
        int little = (enc == 1);
        if (len >= 2 && buf[0] == 0xFF && buf[1] == 0xFE) { little = 1; i = 2; }
        else if (len >= 2 && buf[0] == 0xFE && buf[1] == 0xFF) { little = 0; i = 2; }

        for (; i + 1 < len; i += 2)
        {
            unsigned char lo = little ? buf[i]     : buf[i + 1];
            unsigned char hi = little ? buf[i + 1] : buf[i];
            if (lo == 0 && hi == 0)
                break;
            out[n++] = (hi == 0) ? (char)lo : '?';
        }
    }
    else                                    /* Latin-1 or UTF-8: copy bytes */
    {
        for (; n < len && buf[n] != 0; n++)
            out[n] = (char)buf[n];
    }
    out[n] = '\0';
    return out;
}

TagData* read_id3_tags(const char *filename) 
{
   FILE *fp = fopen(filename, "rb");                          // open the file
    if (!fp)
    {
        display_error("Cannot open the file.");
        return NULL;
    }

    unsigned char header[10];
    if (fread(header, 1, 10, fp) != 10 || memcmp(header, "ID3", 3) != 0)     // read 10 bytes from the file.
    {
        display_error("This file has no ID3v2 tag.");
        fclose(fp);
        return NULL;
    }

    int ver = header[3];
    if (ver != 2 && ver != 3)             // Identifing the version.
    {
        display_error("Unsupported ID3v2 version (only v2.2 and v2.3).");
        fclose(fp);
        return NULL;
    }
 
    int mask = 0x7F;                         // tag size.
    unsigned int tag_size = ((header[6] & mask) << 21) | ((header[7] & mask) << 14) | ((header[8] & mask) << 7)  |  (header[9] & mask);

    TagData *data = create_tag_data();        // intializing the data with NULL.
    if (!data)
    {
        fclose(fp);
        return NULL;
    }
    data->version = dup_string(ver == 2 ? "2.2" : "2.3"); 

    int id_len  = (ver == 2) ? 3 : 4;
    int hdr_len = (ver == 2) ? 6 : 10;
    unsigned int pos = 0; 

    while(pos + hdr_len <= tag_size)
    {
        unsigned char fh[10];
        if (fread(fh, 1, hdr_len, fp) != (size_t)hdr_len)
        break;
        if (fh[0] == 0)                     /* padding: no more frames */
        break;

        unsigned int fsize;
        if (ver == 2)
        fsize = (fh[3] << 16) | (fh[4] << 8) | fh[5];
        else
        fsize = ((unsigned int)fh[4] << 24) | (fh[5] << 16) | (fh[6] << 8) | fh[7];

        if (fsize > tag_size - pos - hdr_len)   /* bad size: stop */
        break;

        char id[5] = {0};
        memcpy(id, fh, id_len);

        char **field = field_for_id(data, id);
        if (field && *field == NULL && fsize > 1 && fsize <= MAX_TEXT_FRAME)
        {
            unsigned char *buf = malloc(fsize);
            if (!buf || fread(buf, 1, fsize, fp) != fsize)
            {
                free(buf);
                break;
            }
            int enc = buf[0];
            size_t start = 1;

            if(id[0] == 'C')
            {
                start = 4;
                if(enc == 1 || enc == 2)
                {
                    while (start + 1 < fsize && !(buf[start] == 0 && buf[start + 1] == 0))
                    start += 2;
                    start += 2;
                }
                else
                {
                    while (start < fsize && buf[start] != 0)
                    start++;
                    start++;
                }
            }
            if (start < fsize)
            *field = decode_text(buf + start, fsize - start, enc);
            free(buf);
        }
        else if (fseek(fp, (long)fsize, SEEK_CUR) != 0)
        break;

        pos += hdr_len + fsize;
    }

    fclose(fp);
    return data;
}

static const char *or_unknown(const char *s)
{
    return (s && s[0] != '\0') ? s : "Unknown";
}

void display_metadata(const TagData *data) {
    if (!data)
    return;

    printf("--------------------------------------------\n");
    printf("MP3 Tag Reader - ID3v%s\n", or_unknown(data->version));
    printf("--------------------------------------------\n");
    printf("Title   : %s\n", or_unknown(data->title));
    printf("Artist  : %s\n", or_unknown(data->artist));
    printf("Album   : %s\n", or_unknown(data->album));
    printf("Track   : %s\n", or_unknown(data->track));
    printf("Year    : %s\n", or_unknown(data->year));
    printf("Genre   : %s\n", or_unknown(data->genre));
    printf("Comment : %s\n", or_unknown(data->comment));
    printf("--------------------------------------------\n");
}

int view_tags(const char *filename)
{
    TagData *data = read_id3_tags(filename);
    if (!data)
    {
        display_error("Failed to read ID3 tags.");
        return 1;
    }
    display_metadata(data);
    free_tag_data(data);
    return 0;
}
