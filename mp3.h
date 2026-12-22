#ifndef MP3_H
#define MP3_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define VIEW 1
#define EDIT 2

struct MP3
{
    char *mp3_filename;       // Store the MP3 file name or path

    FILE *org_mp3_fptr;        // Store the original MP3 file pointer
    FILE *dup_mp3_fptr;        // Store the temporary MP3 file pointer
};

// Declare a function to validate command-line arguments
int validate_cla(int argc, char *argv[], struct MP3 *mp3);

// Declare a function to display MP3 tags
int view(struct MP3 *mp3);

// Declare a function to edit the selected MP3 tag
int edit(struct MP3 *mp3, char tag_opt, char *new_entry);

// Declare a function to convert the byte order and extract the size
void toggle_endianess(unsigned char *buf, int *size);

// Declare a function to convert a tag ID into its name
void tag_to_name(char *tag);

#endif