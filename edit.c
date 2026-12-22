#include "mp3.h"

// Convert integer size into 4-byte Big Endian format
void make_big_endian(unsigned char *buf, int size)
{
    buf[0] = (size >> 24) & 0xFF; // Extract highest byte
    buf[1] = (size >> 16) & 0xFF; // Extract second byte
    buf[2] = (size >> 8) & 0xFF;  // Extract third byte
    buf[3] = size & 0xFF;         // Extract lowest byte
}

int edit(struct MP3 *mp3, char tag_opt, char *new_entry)
{
    // Open original MP3 file in read mode
    mp3->org_mp3_fptr =
        fopen(mp3->mp3_filename, "rb");

    if (mp3->org_mp3_fptr == NULL)
    {
        perror("Error opening original file");
        return -1;
    }

    // Create temporary file in write mode
    mp3->dup_mp3_fptr = fopen("temp.mp3", "wb");

    if (mp3->dup_mp3_fptr == NULL)
    {
        perror("Error creating temp file");

        fclose(mp3->org_mp3_fptr);

        return -1;
    }

    // Convert command-line option into ID3 frame ID
    char e_tag[5];

    switch (tag_opt)
    {
    case 't':
        strcpy(e_tag, "TIT2"); // Title
        break;

    case 'a':
        strcpy(e_tag, "TPE1"); // Artist
        break;

    case 'A':
        strcpy(e_tag, "TALB"); // Album
        break;

    case 'y':
        strcpy(e_tag, "TYER"); // Year
        break;

    case 'm':
        strcpy(e_tag, "TCON"); // Genre
        break;

    case 'c':
        strcpy(e_tag, "COMM"); // Comment
        break;

    default:
        printf("Invalid tag choice\n");

        fclose(mp3->org_mp3_fptr);
        fclose(mp3->dup_mp3_fptr);

        remove("temp.mp3");

        return -1;
    }

    // Read the 10-byte ID3 header
    unsigned char header[10];

    if (fread(header, 1, 10, mp3->org_mp3_fptr) != 10)
    {
        printf("Invalid MP3 file\n");

        fclose(mp3->org_mp3_fptr);
        fclose(mp3->dup_mp3_fptr);

        remove("temp.mp3");

        return -1;
    }

    // Check whether the file contains the ID3 signature
    if (header[0] != 'I' || header[1] != 'D' || header[2] != '3')
    {
        printf("It is not an MP3 file\n");

        fclose(mp3->org_mp3_fptr);
        fclose(mp3->dup_mp3_fptr);

        remove("temp.mp3");

        return -1;
    }

    // Copy the original ID3 header into the temporary file
    fwrite(header, 1, 10, mp3->dup_mp3_fptr);

    int found = 0; // Track whether the selected tag is found

    int i;

    // Process six ID3 frames
    for (i = 0; i < 6; i++)
    {
        char tag[5];

        unsigned char raw_size[4];

        unsigned char original_size[4];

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

        // Preserve the original frame size
        memcpy(original_size, raw_size, 4);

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

        // Check whether this is the frame selected for editing
        if (strcmp(tag, e_tag) == 0)
        {
            found = 1; // Mark the selected tag as found

            // Handle the comment frame separately
            if (strcmp(tag, "COMM") == 0)
            {
                // Calculate comment size: encoding + language + terminator + text
                int new_content_size = 5 + strlen(new_entry);

                unsigned char be_size[4];

                // Convert the new comment size into Big Endian format
                make_big_endian(be_size, new_content_size);

                // Write the frame ID, size, and flags
                fwrite(tag, 1, 4, mp3->dup_mp3_fptr);
                fwrite(be_size, 1, 4, mp3->dup_mp3_fptr);
                fwrite(flags, 1, 2, mp3->dup_mp3_fptr);

                unsigned char encoding = 0; // Set text encoding to ISO-8859-1

                fwrite(&encoding, 1, 1, mp3->dup_mp3_fptr);

                fwrite("eng", 1, 3, mp3->dup_mp3_fptr); // Set language to English

                fputc('\0', mp3->dup_mp3_fptr); // Add empty description terminator

                // Write the new comment text
                fwrite(new_entry, 1, strlen(new_entry), mp3->dup_mp3_fptr);
            }

            else
            {
                // Calculate normal text frame size: encoding byte + text
                int new_content_size = 1 + strlen(new_entry);

                unsigned char be_size[4];

                // Convert the new text size into Big Endian format
                make_big_endian(be_size, new_content_size);

                // Write the frame ID, new size, and flags
                fwrite(tag, 1, 4, mp3->dup_mp3_fptr);
                fwrite(be_size, 1, 4, mp3->dup_mp3_fptr);
                fwrite(flags, 1, 2, mp3->dup_mp3_fptr);

                unsigned char encoding = 0; // Set text encoding to ISO-8859-1

                fwrite(&encoding, 1, 1, mp3->dup_mp3_fptr);

                // Write the new tag text
                fwrite(new_entry, 1, strlen(new_entry), mp3->dup_mp3_fptr);
            }

            // Skip the old content of the selected frame
            fseek(mp3->org_mp3_fptr, content_size, SEEK_CUR);
        }

        else
        {
            // Allocate memory to store the existing frame content
            unsigned char *content;
            content = malloc(content_size);

            if (content == NULL)
            {
                printf("Memory allocation failed\n");

                fclose(mp3->org_mp3_fptr);
                fclose(mp3->dup_mp3_fptr);

                remove("temp.mp3");

                return -1;
            }

            // Read the existing frame content
            fread(content, 1, content_size, mp3->org_mp3_fptr);

            // Copy the unchanged frame ID, size, flags, and content
            fwrite(tag, 1, 4, mp3->dup_mp3_fptr);
            fwrite(original_size, 1, 4, mp3->dup_mp3_fptr);
            fwrite(flags, 1, 2, mp3->dup_mp3_fptr);
            fwrite(content, 1, content_size, mp3->dup_mp3_fptr);

            free(content); // Release allocated memory
        }
    }

    // Copy the remaining audio data into the temporary file
    unsigned char audio_buf[512];
    size_t bytes;

    while ((bytes = fread(audio_buf, 1, sizeof(audio_buf), mp3->org_mp3_fptr)) > 0)
    {
        fwrite(audio_buf, 1, bytes, mp3->dup_mp3_fptr);
    }

    // Close both files after copying is complete
    fclose(mp3->org_mp3_fptr);
    fclose(mp3->dup_mp3_fptr);
    // Check whether the requested tag was found
    if (found == 0)
    {
        printf("Selected tag was not found\n");

        remove("temp.mp3");

        return -1;
    }

    // Remove the original file before replacing it
    if (remove(mp3->mp3_filename) != 0)
    {
        perror("Error removing original file");

        remove("temp.mp3");
        return -1;
    }

    // Rename the temporary file to the original filename
    if (rename("temp.mp3", mp3->mp3_filename) != 0)
    {
        perror("Error renaming temp file");
        return -1;
    }

    printf("Tag updated successfully!\n");

    return 0;
}