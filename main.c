/*
Name : Prashant Vilas Bashetti.
Register no. : 26018_284
start date : 20/09/2026
end date : 04/10/2026
Project name : MP3 Tag Reader
*/

#include "mp3.h"

// Function declarations
int validate_cla(int argc, char *argv[], struct MP3 *mp3);
void toggle_endianess(unsigned char *buf, int *size);
void tag_to_name(char *tag);

int main(int argc, char *argv[])
{
    struct MP3 mp3; // Create structure variable

    int ret = validate_cla(argc, argv, &mp3); // Validate command-line arguments

    if (ret == VIEW)
    {
        view(&mp3); // Display MP3 tags
    }
    else if (ret == EDIT)
    {
        char tag_opt = argv[2][1]; // Get the selected tag option
        char *new_value = argv[3]; // Get the new tag value

        edit(&mp3, tag_opt, new_value); // Update the selected tag
    }

    return 0;
}

// Validate command-line arguments and select the operation
int validate_cla(int argc, char *argv[], struct MP3 *mp3)
{
    // Check whether any arguments are provided
    if (argc == 1)
    {
        printf("------------------------------------------------------------------------------\n");
        printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
        printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
        printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
        printf("To get help pass like : ./a.out --help\n");
        printf("------------------------------------------------------------------------------\n");

        return 0;
    }

    // Display help for supported command-line options
    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "-help") == 0 || strcmp(argv[1], "--help") == 0)
    {
        printf("------------------------------->HELP<-----------------------------------------\n");

        printf("1. -v -> to view mp3 file contents\n");

        printf("2. -e -> to edit mp3 file contents\n");

        printf("\t\t2.1. -t -> to edit song title\n");

        printf("\t\t2.2. -a -> to edit artist name\n");

        printf("\t\t2.3. -A -> to edit album name\n");

        printf("\t\t2.4. -m -> to edit genre\n");

        printf("\t\t2.5. -y -> to edit year\n");

        printf("\t\t2.6. -c -> to edit comment\n");

        printf("------------------------------------------------------------------------------\n");

        return 0;
    }

    // Check whether the user selected view mode
    if (strcmp(argv[1], "-v") == 0)
    {
        // View mode requires exactly three arguments
        if (argc != 3)
        {
            printf("ERROR: Usage: ./a.out -v mp3filename\n");

            return -1;
        }

        char *filename = argv[2];           // Get the MP3 filename
        char *ext = strrchr(filename, '.'); // Find the last dot in the filename

        // Check whether the file has the .mp3 extension
        if (ext == NULL || strcmp(ext, ".mp3") != 0)
        {
            printf("ERROR: File must have .mp3 extension\n");

            return -1;
        }

        mp3->mp3_filename = argv[2]; // Store the filename in the structure

        return VIEW; // Return view mode
    }

    // Check whether the user selected edit mode
    if (strcmp(argv[1], "-e") == 0)
    {
        // Edit mode requires exactly five arguments
        if (argc != 5)
        {
            printf("ERROR: Usage: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");

            return -1;
        }

        char *tag_opt = argv[2]; // Get the selected tag option

        // Validate the selected tag option
        if (strcmp(tag_opt, "-t") != 0 &&
            strcmp(tag_opt, "-a") != 0 &&
            strcmp(tag_opt, "-A") != 0 &&
            strcmp(tag_opt, "-m") != 0 &&
            strcmp(tag_opt, "-y") != 0 &&
            strcmp(tag_opt, "-c") != 0)
        {
            printf("ERROR: Invalid tag option '%s'\n", tag_opt);

            printf("Valid options: -t -a -A -m -y -c\n");

            return -1;
        }

        char *filename = argv[4];           // Get the MP3 filename
        char *ext = strrchr(filename, '.'); // Find the file extension

        // Check whether the file has the .mp3 extension
        if (ext == NULL || strcmp(ext, ".mp3") != 0)
        {
            printf("ERROR: File must have .mp3 extension\n");
            return -1;
        }

        mp3->mp3_filename = argv[4]; // Store the filename in the structure

        return EDIT; // Return edit mode
    }

    // Display an error for an unknown command
    printf("ERROR: Unknown option '%s'\n", argv[1]);

    return -1;
}

// Convert the 4-byte size by reversing its byte order
void toggle_endianess(unsigned char *buf, int *size)
{
    unsigned char temp;

    int i;

    // Swap the first byte with the last and the middle two bytes
    for (i = 0; i < 2; i++)
    {
        temp = buf[i];

        buf[i] = buf[3 - i];

        buf[3 - i] = temp;
    }

    // Copy the converted 4 bytes into the integer size
    memcpy(size, buf, 4);
}

// Convert the ID3 frame ID into a readable tag name
void tag_to_name(char *tag)
{
    if (strcmp(tag, "TIT2") == 0)
    {
        printf("Title   ");
    }
    else if (strcmp(tag, "TPE1") == 0)
    {
        printf("Artist  ");
    }
    else if (strcmp(tag, "TALB") == 0)
    {
        printf("Album   ");
    }
    else if (strcmp(tag, "TYER") == 0)
    {
        printf("Year    ");
    }
    else if (strcmp(tag, "TCON") == 0)
    {
        printf("Genre   ");
    }
    else if (strcmp(tag, "COMM") == 0)
    {
        printf("Comment ");
    }
    else
    {
        printf("Unknown(%s)", tag); // Display unknown frame IDs
    }
}