#include "mp3_tag.h"

int convert_endian(int num)
{
    char *ptr = (char *)&num;
    char temp;

    //Swap byte 0  with byte 3
    temp = ptr[0];
    ptr[0] = ptr[3];
    ptr[3] = temp;
    //swap byte 1 with byte2
    temp = ptr[1];
    ptr[1] = ptr[2];
    ptr[2] = temp;

    return num;
}
int view_tags(const char *filename)
{
    FILE *fp = fopen(filename,"rb");
    if(fp == NULL)
    {
        printf("Error: File  '%s' doesn't Exists !!!\n",filename);
        return 0;
    }

    char header[4] = {0}; //buffer for header
    //read 3 bytes from the file into the buffer
    fread(header,1,3,fp);
    // compare the buffer with "ID3"
    if(strncmp(header,"ID3",3) != 0)
    {
        printf("Error: '%s' Not a Valid ID3v2 MP3 file.\n",filename);
        fclose(fp);
        return 0; 
    }

    char version[2]; //header for version
    //read next 2 bytes from the file
    fread(version,1,2,fp);
    // version[0] contains major version
    //version[1] contains revision version
    if(version[0] != 3) // checks for major version(ID3v2.3)
    {
        printf("Warning: Only ID3v2.3 is supported, but file is ID3v2.%d\n",version[0]);
    }

    //skip remaining 5bytes of the 10 byte header 
    fseek(fp,5,SEEK_CUR);

    printf("\n-----------------------  Song Details   ----------------\n");

    int i; 
    for(i = 1;i<=6;i++) // run loop for 6 times for  6 standard tags 
    {
        char tag[5] = {0};//tag identifier buffer
        fread(tag,1,4,fp);

        int size = 0;
        fread(&size,4,1,fp);//read tag size
        size = convert_endian(size); // convert big endian to little endian
        
        fseek(fp,2,SEEK_CUR); //skips 2 flags 

        if(size <= 0)
        {
            continue;
        }

        // Allocate buffer for the full content + null terminator
        char *content = (char *)malloc(size + 1);
        if (content == NULL)
        {
            printf("Error: Memory allocation failed.\n");
            fclose(fp);
            return 0;
        }

        fread(content,1,size,fp);
        content[size] = '\0';

        // content[0] is the encoding byte; actual string starts at content + 1
        char *text = content + 1;

        if (strncmp(tag,"TIT2",4) == 0)
        {
            printf("%-10s : %s\n","Title",text);
        }
        else if (strncmp(tag,"TPE1",4) == 0)
        {
            printf("%-10s : %s\n","Artist",text);
        }
        else if (strncmp(tag,"TALB",4) == 0)
        {
            printf("%-10s : %s\n","Album",text);
        }
        else if (strncmp(tag,"TYER",4) == 0)
        {
            printf("%-10s : %s\n","Year",text);
        }
        else if (strncmp(tag,"TCON",4) == 0)
        {
            printf("%-10s : %s\n","Genre",text);
        }
        else if (strncmp(tag,"COMM",4) == 0)
        {
            // Skip 1 encoding byte + 3 lang bytes ("eng") + 1 null separator
            if(size > 5)
            {
                printf("%-10s : %s\n","Comment",content+5);
            }
            else
            {
                printf("%-10s : %s\n","Comment",text);
            }
        }
        free(content);
    }
    printf("--------------------------------------------------------\n");
    fclose(fp);
    return 1;
}

int view_tags_interactive(void)
{
    char filename[100];
    printf("\nEnter MP3 file name : ");
    scanf("%s",filename);
    return view_tags(filename);
}