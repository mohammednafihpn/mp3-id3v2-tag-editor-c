#include"mp3_tag.h"

int edit_tags(const char *filename, const char *target_tag, const char *new_data)
{
    //open source file in read mode
    FILE *s_fp = fopen(filename,"rb");
    if(s_fp == NULL)
    {
        printf("Error: File '%s' doesn't Exists !!!\n",filename);
        return 0;
    }

    //Open dupicate file in write mode
    FILE *d_fp = fopen("sample.mp3","wb");
    if(d_fp == NULL)
    {
        printf("Error: Unable to create temporary file !!!\n");
        fclose(s_fp);
        return 0;
    }

    //Copy the first 10 bytes (main ID3 header) directly
    char header[10] = {0}; // buffer
    fread(header,1,10,s_fp); //read 10 bytes from  source filename
    fwrite(header,1,10,d_fp); //write 10 bytes from  duplicate filename


    //Process all 6 frames
    int i;
    for(i = 0;i < 6;i++)
    {
        char current_tag[5] = {0};//current_tag identifier buffer
        fread(current_tag,1,4,s_fp);

        int old_size = 0;
        fread(&old_size,4,1,s_fp);//read old tag size
        old_size = convert_endian(old_size); // convert big endian to little endian
        
        char flags[2] = {0};
        fread(flags,1,2,s_fp); //2 bytes of flags

        if(strncmp(current_tag,target_tag,4) == 0)
        {
            // entering new data
            if(strncmp(target_tag,"COMM",4) == 0)
            {
                // COMM : 1 encoding byte + 3 bytes lang ("eng") + 1 null separator + string
                int new_size = strlen(new_data) + 5;
                int new_size_be = convert_endian(new_size);

                fwrite(current_tag,1,4,d_fp);
                fwrite(&new_size_be,4,1,d_fp);
                fwrite(flags,1,2,d_fp); //2 bytes flag
                fputc('\0',d_fp); //1 byte encoding
                fwrite("eng\0",1,4,d_fp); //3 bytes language + 1 byte separator
                fwrite(new_data,1,strlen(new_data),d_fp);
            }
            else
            {
                //Standard text frames: 1 encoding byte + text
                int new_size = strlen(new_data) + 1;
                int new_size_be = convert_endian(new_size);

                fwrite(current_tag,1,4,d_fp);
                fwrite(&new_size_be,4,1,d_fp);
                fwrite(flags,1,2,d_fp); //2bytes flags
                fputc('\0',d_fp); //1 byte encoding
                fwrite(new_data,1,strlen(new_data),d_fp);

            }
            //skip the old data in the source file
            fseek(s_fp,old_size,SEEK_CUR);
        }
        else
        {
            // Unmodified frame: write header and copy exactly old_size bytes
            int old_size_be = convert_endian(old_size);

            fwrite(current_tag,1,4,d_fp);
            fwrite(&old_size_be,4,1,d_fp);
            fwrite(flags,1,2,d_fp); //2bytes flag
            
            // Read original content using the untouched little-endian old_size
            char *temp_buff = (char*)malloc(old_size);
            if(temp_buff != NULL)
            {
                fread(temp_buff,1,old_size,s_fp); //read full content
                fwrite(temp_buff,1,old_size,d_fp); //write full content
                free(temp_buff);
            }
            else
            {
                fseek(s_fp, old_size, SEEK_CUR);
            }
        }
    }

    //Copy reamining audio data till EOF
    char buffer[1024];
    int bytes_read;

    while((bytes_read = fread(buffer,1,sizeof(buffer),s_fp)) > 0)
    {
        fwrite(buffer,1,bytes_read,d_fp);
    }
    fclose(s_fp);
    fclose(d_fp);

    remove(filename);
    rename("sample.mp3",filename);

    printf("\n>>> Tag [%s] updated successfully in '%s'! <<<\n", target_tag, filename);
    return 1;
}

int edit_tags_interactive(void)
{
    char filename[100];
    printf("\nEnter MP3 file name : ");
    scanf("%s",filename);

    //Tag selection Menu
    int tag_choice;
    char target_tag[5] = {0};
    char new_data[256];

    printf("\n------ Select Tag to Edit ------\n");
    printf("%-10s %s","1. Title","(-t / TIT2)\n");
    printf("%-10s %s","2. Artist","(-a / TPE1)\n");
    printf("%-10s %s","3. Album","(-A / TALB)\n");
    printf("%-10s %s","4. Year","(-y / TYER)\n");
    printf("%-10s %s","5. Genre","(-m / TCON)\n");
    printf("%-10s %s","6. Comment","(-c / COMM)\n");
    printf("Enter the choice (1-6): ");
    scanf("%d",&tag_choice);

    switch(tag_choice)
    {
        case 1:
            strcpy(target_tag,"TIT2");
            break;
        case 2:
            strcpy(target_tag,"TPE1");
            break;
        case 3:
            strcpy(target_tag,"TALB");
            break;
        case 4:
            strcpy(target_tag,"TYER");
            break;
        case 5:
            strcpy(target_tag,"TCON");
            break;
        case 6:
            strcpy(target_tag,"COMM");
            break;
        default:
            printf("Invalid choice!!\n");
            return 0;
    }

    printf("Enter data to be entered : ");
    scanf(" %[^\n]",  new_data);

    return edit_tags(filename, target_tag,new_data);
}