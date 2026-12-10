#include"mp3_tag.h"
void display_help(void)
{
    printf("\n================MP3 TAG READER AND EDITOR==============\n");
    printf("Usage:\n");
    printf(" ./mp3tag                                 (MENU Mode)\n");
    printf(" ./mp3tag -h                              (HELP Info)\n");
    printf(" ./mp3tag -v <file.mp3>                   (View Details)\n");
    printf(" ./mp3tag -e <flag> <text> <file.mp3>     (EDIT Tag)\n");
    printf("Flags:\n");
    printf(" -t  Modifies a Title tag     (TIT2)\n");
    printf(" -T  Modifies a Track tag\n");
    printf(" -a  Modifies an Artist tag   (TPE1)\n");
    printf(" -A  Modifies an Album tag    (TALB)\n");
    printf(" -y  Modifies a Year tag      (TYER)\n");
    printf(" -g  Modifies a Genre tag     (TCON)\n");
    printf(" -c  Modifies a Comment tag   (COMM)\n");
    printf("=========================================================\n");
}
int main(int argc, char *argv[])
{
    //Mode 1: Command Line Mode
    if(argc > 1)
    {
        if(strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)
        {
            display_help();
            return 0;
        }
        else if(strcmp(argv[1], "-v") == 0)
        {
            if(argc < 3)
            {
                printf("Error: Missing file! Usage: ./mp3tag -v <filename.mp3>\n");
                return 1;
            }
            return view_tags(argv[2]) ? 0 : 1;
        }
        else if(strcmp(argv[1], "-e") == 0)
        {
            if(argc < 5)
            {
                printf("Error: Missing args! Usage: ./mp3tag -e <flag> \"<new text>\" <filename.mp3>\n");
                return 1; 
            }

            char target_tag[5] = {0};
            if(strcmp(argv[2], "-t") == 0)
            {
                strcpy(target_tag, "TIT2");
            }
            else if(strcmp(argv[2], "-a") == 0)
            {
                strcpy(target_tag, "TPE1");
            }
            else if(strcmp(argv[2], "-A") == 0)
            {
                strcpy(target_tag, "TALB");
            }
            else if(strcmp(argv[2], "-y") == 0)
            {
                strcpy(target_tag, "TYER");
            }
            else if(strcmp(argv[2], "-m") || strcmp(argv[2], "-g") == 0)
            {
                strcpy(target_tag, "TCON");
            }
            else if(strcmp(argv[2], "-c") == 0)
            {
                strcpy(target_tag, "COMM");
            }
            else
            {
                printf("Error: Invalid modifier flag '%s'. Run './mp3tag -h' for options.\n", argv[2]);
                return 1;
            }

            const char *new_text = argv[3];
            const char *filename = argv[4];
            return edit_tags(filename, target_tag, new_text) ? 0 : 1;
        }
        else
        {
           printf("Invalid option '%s'. Run './mp3tag -h' for usage guide.\n", argv[1]);
            return 1; 
        }
    }

    //Mode 2: Interactive Menu Mode
    int choice;
    while(1)
    {
        printf("=====================================\n");
        printf("              -- MENU --             \n");
        printf("=====================================\n");
        printf("1. Help\n2. View Details\n3. Edit Details\n4. Exit\n");
        printf("Enter the choice : ");
        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            continue;
        }
        
        switch(choice)
        {
            case 1:
                display_help();
                break;
            case 2:
                view_tags_interactive();
                break;
            case 3:
                edit_tags_interactive();
                break;
            case 4:
                printf("\nExiting MP3 Tag Reader & Editor !!\n");
                exit(0);
            default:
                printf("Invalid choice!! Please select 1 to 4.\n");
        }
    }
    return 0;
}
