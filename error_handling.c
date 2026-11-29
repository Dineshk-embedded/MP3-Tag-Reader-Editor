#include "error_handling.h"

void display_error(const char *message)
{
    printf("ERROR : %s\n", message);
}

int check_id3_tag_presence(const char *filename)
{
    unsigned char id[3];
    FILE *fp = fopen(filename, "rb");
    if (!fp)
        return -1;

    size_t got = fread(id, 1, 3, fp);
    fclose(fp);
    return (got == 3 && memcmp(id, "ID3", 3) == 0) ? 1 : 0;
}
