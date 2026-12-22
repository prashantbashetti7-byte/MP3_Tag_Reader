#include "mp3.h"

int view(struct MP3 *mp3)
{
    // Open MP3 file in binary read mode
    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");

    if (mp3->org_mp3_fptr == NULL)
    {
        perror("Error opening file");
        return -1;
    }

    // Read the 10-byte ID3 header
    unsigned char header[10];

    if (fread(header, 1, 10, mp3->org_mp3_fptr) != 10)
    {
        printf("Error: Invalid MP3 file\n");
        fclose(mp3->org_mp3_fptr);
        return -1;
    }

    // Check whether the file contains the ID3 identifier
    if (header[0] != 'I' || header[1] != 'D' || header[2] != '3')
    {
        printf("It is not an MP3 file\n");
        fclose(mp3->org_mp3_fptr);
        return -1;
    }

    printf("It is MP3 file\n");

    printf("\nMP3 Metadata\n");
    printf("-----------------------------\n");

    // Read six metadata frames
    int i;

    for (i = 0; i < 6; i++)
    {
        char tag[5];
        unsigned char raw_size[4];
        unsigned char flags[2];
        int content_size;

       // Read the 4-byte frame ID
        if (fread(tag, 1, 4, mp3->org_mp3_fptr) != 4)
        {
            break;
        }

        tag[4] = '\0'; // Terminate the frame ID string

        // Read the 4-byte frame size
        if (fread(raw_size, 1, 4, mp3->org_mp3_fptr) != 4)
        {
            break;
        }

        // Convert the frame size into an integer
        toggle_endianess(raw_size, &content_size);

        if (content_size <= 0 || content_size > 10000)
        {
            break;
        }

        // Read the 2-byte frame flags
        if (fread(flags, 1, 2, mp3->org_mp3_fptr) != 2)
        {
            break;
        }

        // Handle the comment frame separately
        if (strcmp(tag, "COMM") == 0)
        {
            unsigned char *data;

            data = malloc(content_size); // Allocate memory for comment data

            if (data == NULL)
            {
                printf("Memory allocation failed\n");
                fclose(mp3->org_mp3_fptr);
                return -1;
            }

            // Read the complete comment frame data
            fread(data, 1, content_size, mp3->org_mp3_fptr);
            
            int pos = 4; // Skip encoding and 3-byte language

            // Find the end of the comment description
            while (pos < content_size && data[pos] != '\0')
            {
                pos++;
            }

            // Skip the description's null terminator
            if (pos < content_size)
            {
                pos++;
            }

            printf("Comment  : ");

            // Print the comment text
            if (pos < content_size)
            {
                printf("%s", &data[pos]);
            }

            printf("\n");

            free(data); // Release allocated memory
        }
        else
        {
            // Read the text encoding byte
            unsigned char encoding;
            fread(&encoding, 1, 1, mp3->org_mp3_fptr);

            int text_size = content_size - 1; // Exclude the encoding byte

            char *text;

            text = malloc(text_size + 1); // Allocate memory for text and '\0'

            if (text == NULL)
            {
                printf("Memory allocation failed\n");

                fclose(mp3->org_mp3_fptr);

                return -1;
            }

            // Read the actual metadata text
            fread(text, 1, text_size, mp3->org_mp3_fptr);

            text[text_size] = '\0'; // Terminate the string

            tag_to_name(tag); // Convert the frame ID into a readable name

            printf(" : %s\n", text);

            free(text); // Release allocated memory
        }
    }

    fclose(mp3->org_mp3_fptr); // Close the MP3 file

    return 0;
}