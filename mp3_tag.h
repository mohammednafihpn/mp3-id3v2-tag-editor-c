#ifndef MP3_TAG_H
#define MP3_TAG_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void display_help(void);
int convert_endian(int num);

// Command line mode functions (take arguments)
int view_tags(const char *filename);
int edit_tags(const char *filename, const char *target_tag, const char *new_data);

// Menu mode functions (prompt the user)
int view_tags_interactive(void);
int edit_tags_interactive(void);

#endif
