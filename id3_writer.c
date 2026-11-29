/**
 * @file id3_writer.c
 * @brief Implementation of functions for writing and editing ID3 tags in MP3 files.
 */


#include "id3_writer.h"


/* Parallel tables. Index: 0 title, 1 track, 2 artist, 3 album, 4 year, 5 genre, 6 comment */
static const char *const mods[NUM_FIELDS]  = {"-t",   "-T",   "-a",   "-A",   "-y",   "-g",   "-c"};
static const char *const ids22[NUM_FIELDS] = {"TT2",  "TRK",  "TP1",  "TAL",  "TYE",  "TCO",  "COM"};
static const char *const ids23[NUM_FIELDS] = {"TIT2", "TRCK", "TPE1", "TALB", "TYER", "TCON", "COMM"};

/* Writes one frame (header + data) at p and returns how many bytes it used. */
static size_t put_frame(unsigned char *p, const char *id, int ver, const char *val)
{
    int c = (id[0] == 'C');                      /* comment frames carry extra bytes */
    int id_len = (ver == 2) ? 3 : 4, hdr_len = (ver == 2) ? 6 : 10;
    size_t vlen = strlen(val), dlen = (c ? 5 : 1) + vlen;

    memcpy(p, id, id_len);
    for (int i = 0; i < id_len; i++)             /* size, big-endian */
        p[id_len + i] = (unsigned char)(dlen >> (8 * (id_len - 1 - i)));
    if (ver == 3)
        p[8] = p[9] = 0;                         /* flags */

    unsigned char *d = p + hdr_len;
    d[0] = 0;                                    /* encoding: Latin-1 */
    if (c)
    {
        memcpy(d + 1, "eng", 3);                 /* language */
        d[4] = 0;                                /* empty description */
    }
    memcpy(d + (c ? 5 : 1), val, vlen);
    return hdr_len + dlen;
}

/* Writes every non-NULL field of data into the file's ID3v2 tag; other frames stay as they are. */
int write_id3_tags(const char *filename, const TagData *data)
{
    FILE *fp = NULL, *out = NULL;
    unsigned char *body = NULL, *newbody = NULL, header[10];
    char tmp[1024];
    int result = 1, tmp_made = 0;

    if (!data)
        return 1;
    const char *vals[NUM_FIELDS] = { data->title, data->track, data->artist, data->album,
                                     data->year, data->genre, data->comment };
    int done[NUM_FIELDS] = {0};

    fp = fopen(filename, "rb");
    if (!fp)
    {
        display_error("Cannot open the file.");
        return 1;
    }
    if (fread(header, 1, 10, fp) != 10 || memcmp(header, "ID3", 3) != 0 ||
        (header[3] != 2 && header[3] != 3) || (header[5] & 0x40))
    {
        display_error("The file needs an ID3v2.2 or v2.3 tag (no extended header).");
        goto done;
    }

    int ver = header[3], id_len = (ver == 2) ? 3 : 4, hdr_len = (ver == 2) ? 6 : 10;
    const char *const *ids = (ver == 2) ? ids22 : ids23;
    unsigned int tag_size = ((header[6] & 0x7F) << 21) | ((header[7] & 0x7F) << 14) |
                            ((header[8] & 0x7F) << 7)  |  (header[9] & 0x7F);

    size_t extra = 0;
    for (int i = 0; i < NUM_FIELDS; i++)
        if (vals[i])
            extra += strlen(vals[i]) + 16;       /* 16 covers any frame header + extra bytes */

    body = malloc(tag_size + 1);
    newbody = malloc(tag_size + extra + 1);
    if (!body || !newbody || fread(body, 1, tag_size, fp) != tag_size ||
        snprintf(tmp, sizeof tmp, "%s.tmp", filename) >= (int)sizeof tmp)
    {
        display_error("Cannot read the tag (truncated file, name too long or memory full).");
        goto done;
    }

    /* Copy every old frame, but write the new frame where the ID matches. */
    size_t newlen = 0;
    unsigned int pos = 0;
    while (pos + hdr_len <= tag_size && body[pos] != 0)      /* a zero byte = padding */
    {
        const unsigned char *fh = body + pos;
        unsigned int fsize = (ver == 2) ? ((unsigned int)fh[3] << 16) | (fh[4] << 8) | fh[5]
                           : ((unsigned int)fh[4] << 24) | (fh[5] << 16) | (fh[6] << 8) | fh[7];
        if (fsize > tag_size - pos - hdr_len)
        {
            display_error("The tag is corrupted. Nothing was changed.");
            goto done;
        }

        int m = -1;
        for (int i = 0; i < NUM_FIELDS && m < 0; i++)
            if (vals[i] && !done[i] && memcmp(fh, ids[i], id_len) == 0)
                m = i;

        size_t total = hdr_len + fsize;
        if (m >= 0)
        {
            newlen += put_frame(newbody + newlen, ids[m], ver, vals[m]);
            done[m] = 1;
        }
        else
        {
            memcpy(newbody + newlen, fh, total);
            newlen += total;
        }
        pos += total;
    }
    for (int i = 0; i < NUM_FIELDS; i++)         /* fields the file did not have yet */
        if (vals[i] && !done[i])
            newlen += put_frame(newbody + newlen, ids[i], ver, vals[i]);

    /* New header (new synchsafe size) + new frames + the untouched audio -> temp file. */
    out = fopen(tmp, "wb");
    if (!out)
    {
        display_error("Cannot create the temporary file.");
        goto done;
    }
    tmp_made = 1;
    header[6] = (newlen >> 21) & 0x7F;
    header[7] = (newlen >> 14) & 0x7F;
    header[8] = (newlen >> 7)  & 0x7F;
    header[9] =  newlen        & 0x7F;

    unsigned char chunk[4096];
    size_t got;
    int ok = fwrite(header, 1, 10, out) == 10 && fwrite(newbody, 1, newlen, out) == newlen &&
             fseek(fp, 10L + (long)tag_size, SEEK_SET) == 0;
    while (ok && (got = fread(chunk, 1, sizeof chunk, fp)) > 0)
        ok = fwrite(chunk, 1, got, out) == got;
    if (ferror(fp) || fclose(out) != 0)
        ok = 0;
    out = NULL;
    fclose(fp);
    fp = NULL;

    if (!ok || rename(tmp, filename) != 0)
    {
        display_error("Write failed. The original file is unchanged.");
        goto done;
    }
    result = 0;

done:
    if (out) fclose(out);
    if (fp) fclose(fp);
    if (result && tmp_made) remove(tmp);
    free(body);
    free(newbody);
    return result;
}

/* 1 if s is only digits (and exactly `len` digits when len > 0). */
static int all_digits(const char *s, size_t len)
{
    size_t n = strlen(s);
    if (n == 0 || (len && n != len))
        return 0;
    for (size_t i = 0; i < n; i++)
        if (s[i] < '0' || s[i] > '9')
            return 0;
    return 1;
}

/* Track may be "5" or "5/12". */
static int valid_track(const char *s)
{
    const char *slash = strchr(s, '/');
    if (!slash)
        return all_digits(s, 0) && strlen(s) <= 5;
    char first[8] = {0};
    size_t n = (size_t)(slash - s);
    if (n == 0 || n > 5)
        return 0;
    memcpy(first, s, n);
    return all_digits(first, 0) && all_digits(slash + 1, 0) && strlen(slash + 1) <= 5;
}

/**
 * @brief Edits one tag of an MP3 file (see id3_writer.h).
 */
int edit_tag(const char *filename, const char *tag, const char *value)
{
    if (!value || value[0] == '\0')
    {
        display_error("The new value is empty.");
        return 1;
    }

    if (strlen(value) > MAX_VALUE_LEN)
    {
        display_error("The new value is too long.");
        return 1;
    }

    TagData *data = create_tag_data();
    if (!data)
    {
        display_error("Memory is full.");
        return 1;
    }

    char **fields[NUM_FIELDS] = { &data->title, &data->track, &data->artist, &data->album, &data->year, &data->genre, &data->comment };

    int idx = -1;
    for (int i = 0; i < NUM_FIELDS; i++)
    {
        if (strcmp(tag, mods[i]) == 0)
        {
            idx = i;
            break;
        }
    }
    if (idx < 0)
    {
        display_error("Invalid modifier. Use -t -T -a -A -y -g -c.");
        free_tag_data(data);
        return 1;
    }

    if (idx == 4 && !all_digits(value, 4))      /* -y */
    {
        display_error("Year must be exactly 4 digits (example: 2013).");
        free_tag_data(data);
        return 1;
    }
    if (idx == 1 && !valid_track(value))        /* -T */
    {
        display_error("Track must be a number (example: 5 or 5/12).");
        free_tag_data(data);
        return 1;
    }

    size_t n = strlen(value) + 1;
    char *copy = malloc(n);
    if (!copy)
    {
        display_error("Memory is full.");
        free_tag_data(data);
        return 1;
    }
    memcpy(copy, value, n);
    *fields[idx] = copy;                         /* only this one field is set */

    int rc = write_id3_tags(filename, data);
    free_tag_data(data);
    return rc;
}
