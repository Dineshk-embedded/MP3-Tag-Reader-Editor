#include<stdio.h>
void display_help(const char *name) 
{
    // printf("Usage: mp3tagreader [options] filename\n");
    // printf("Options:\n");
    // printf("  -h               Display help\n");
    // printf("  -v               View tags\n");
    // printf("  -e -t/-T/-a/-A/-y/-c/-g <value>  Edit tags\n");

    printf("Help Menu for MP3 Tag Reader & Editor : \n");

    printf("For viewing the Tag : %s -v <.mp3 file_name> \n\n",name);
    printf("For Editing the Tag : %s -e <.mp3 file_name> <modifier> <Tag> \n",name);

    printf("Modifier         Function\n");
    printf("  -t         Modifies title tag\n");
    printf("  -T         Modifies Track tag\n");
    printf("  -a         Modifies Artist tag\n");
    printf("  -A         Modifies Album tag\n");
    printf("  -y         Modifies Year tag\n");
    printf("  -c         Modifies Comment tag\n");
    printf("  -g         Modifies Genre tag\n");

}