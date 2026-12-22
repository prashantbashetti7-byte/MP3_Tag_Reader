# MP3 Tag Reader

## Project Overview

The **MP3 Tag Reader** is a C language-based application used to read and edit metadata information stored in MP3 audio files.

It works with ID3 tags to display and modify song details such as Title, Artist, Album, Year, Genre, and Comment.

The project uses file handling operations in C to read and update MP3 metadata without changing the actual audio content.

## Features

- View MP3 file metadata.
- Edit song title.
- Edit artist name.
- Edit album name.
- Edit release year.
- Edit genre.
- Edit comment.
- Read and modify ID3 frame information.
- Handle Big Endian and Little Endian byte conversion.
- Use temporary files to update MP3 metadata safely.
- Validate command-line arguments and file extensions.

## Technologies Used

- Programming Language: C
- Concepts: File Handling, Pointers, Structures, Dynamic Memory Allocation, String Handling, Command-Line Arguments.
- File Format: MP3
- Metadata Standard: ID3

## Project Structure

```text
MP3_Tag_Reader/
│
├── main.c
├── view.c
├── edit.c
├── mp3.h
├── sample.mp3
├── README.md
├── LICENSE
└── .gitignore
```

## Compilation

Compile the project using GCC:

```bash
gcc -Wall -Wextra main.c view.c edit.c -o mp3tag
```

## Execution

### 1. View MP3 Metadata

```bash
./mp3tag -v sample.mp3
```

This displays the available metadata information:

- Title
- Artist
- Album
- Year
- Genre
- Comment

### 2. Edit MP3 Metadata

The following options are available:

| Option | Description       |
| ------ | ----------------- |
| `-t`   | Edit song title   |
| `-a`   | Edit artist name  |
| `-A`   | Edit album name   |
| `-y`   | Edit release year |
| `-m`   | Edit genre        |
| `-c`   | Edit comment      |

**Examples:**

Edit song title:

```bash
./mp3tag -e -t "New Song Title" sample.mp3
```

Edit artist:

```bash
./mp3tag -e -a "New Artist" sample.mp3
```

Edit album:

```bash
./mp3tag -e -A "New Album" sample.mp3
```

Edit year:

```bash
./mp3tag -e -y "2026" sample.mp3
```

Edit genre:

```bash
./mp3tag -e -m "Melody" sample.mp3
```

Edit comment:

```bash
./mp3tag -e -c "My Favourite Song" sample.mp3
```

### 3. Display Help

```bash
./mp3tag --help
```

## Concepts Implemented

- Command-Line Argument Validation
- File Handling (`fopen`, `fread`, `fwrite`, `fclose`)
- Structures and Pointers
- Dynamic Memory Allocation (`malloc`, `free`)
- String Manipulation
- ID3 Frame Handling
- Endian Conversion
- Temporary File Handling
- Error Handling

## Learning Outcomes

- Gained practical experience in C programming.
- Understood binary file handling.
- Learned how MP3 metadata is stored using ID3 frames.
- Improved understanding of pointers and dynamic memory allocation.
- Implemented reading and modifying metadata using file operations.
- Practiced command-line argument validation.

## Author

**Prashant Bashetti**

Electronics and Telecommunication Engineering

GitHub: [prashantbashetti7-byte](https://github.com/prashantbashetti7-byte)

---

**Project:** MP3 Tag Reader  
**Language:** C  
**Domain:** Embedded Software / C Programming
