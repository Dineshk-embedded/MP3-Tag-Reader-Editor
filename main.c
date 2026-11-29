#include <stdio.h>
#include <string.h>
#include <strings.h>
#include "main.h"
#include "id3_reader.h"
#include "id3_writer.h"
#include "error_handling.h"

/* Returns 1 if the name ends with ".mp3" (any letter case). */
static int is_mp3_name(const char *name)
{
    size_t len = strlen(name);
    return len > 4 && strcasecmp(name + len - 4, ".mp3") == 0;
}

/* Checks the file name and that the file has an ID3v2 tag. Returns 0 if OK, 1 if not. */
static int check_file(const char *filename)
{
    if (!is_mp3_name(filename))
    {
        display_error("Expected a .mp3 file.");
        return 1;
    }

    int present = check_id3_tag_presence(filename);
    if (present < 0)
    {
        display_error("Cannot open the file.");
        return 1;
    }
    if (present == 0)
    {
        display_error("This file has no ID3v2 tag.");
        return 1;
    }
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("ERROR : %s : Invalid Arguments\n", argv[0]);
        printf("USE   : %s -h For Help\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "-h") == 0)
    {
        display_help(argv[0]);
        return 0;
    }

    if (strcmp(argv[1], "-v") == 0)
    {
        if (argc != 3)
        {
            display_error("Wrong arguments for view.");
            printf("USE   : %s -v <file.mp3>\n", argv[0]);
            return 1;
        }
        if (check_file(argv[2]) != 0)
            return 1;
        return view_tags(argv[2]);
    }

    if (strcmp(argv[1], "-e") == 0)
    {
        if (argc != 5)
        {
            display_error("Wrong arguments for edit.");
            printf("USE   : %s -e <file.mp3> <modifier> <value>\n", argv[0]);
            printf("        %s -h For Help\n", argv[0]);
            return 1;
        }
        if (check_file(argv[2]) != 0)
            return 1;
        if (edit_tag(argv[2], argv[3], argv[4]) != 0)
        {
            display_error("Failed to edit tag.");
            return 1;
        }
        printf("Tag edited successfully.\n");
        return 0;
    }

    printf("ERROR : %s : Unknown option '%s'\n", argv[0], argv[1]);
    printf("USE   : %s -h For Help\n", argv[0]);
    return 1;
}
