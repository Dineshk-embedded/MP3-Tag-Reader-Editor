# MP3 Tag Reader

A desktop command-line application written in C that reads an MP3 file, detects which ID3 version it carries, and displays the tag information (title, artist, album, year, and more). It is designed so it can later be extended into a tag editor.

## Features

- Detects the ID3 version automatically: **ID3v1**, **ID3v2.2**, **ID3v2.3**, **ID3v2.4**
- Reads and displays song metadata from the command line
- Works fully offline, no external libraries
- Modular C code that is easy to extend (tag editing planned)

## Background: ID3 tags

ID3 is a metadata container used with the MP3 format. It stores information such as title, artist, album and track number inside the file itself.

### ID3v1
- Fixed **128 bytes** at the very **end** of the file
- Starts with the 3-byte identifier `TAG`
- Fields: title (30), artist (30), album (30), year (4), comment (30), genre (1)
- Unused bytes in a field are filled with `0`

### ID3v2
- Found at the **beginning** of the file, as a tag header followed by frames
- Header: `ID3` identifier, version, flags, and a 4-byte tag size (7 usable bits per byte)
- Each frame has its own header and content

| Version | Frame ID | Frame size | Example |
|---------|----------|------------|---------|
| ID3v2.2 | 3 characters | 3 bytes | `TAL` (album) |
| ID3v2.3 / v2.4 | 4 characters | 4 bytes, plus 2 flag bytes | `TIT2` (title) |

## Build

Requires `gcc`.

```bash
gcc *.c -o mp3_tag_reader
```

## Usage

```bash
./mp3_tag_reader <file.mp3>
```

<!-- Add your real command-line options if any -->

### Sample output

```
<paste a real run of your program here>
```

## Project structure

```
MP3-Tag-Reader/
├── main.c
├── <other .c files>
├── <header files>
└── README.md
```

<!-- Update to match your actual files -->

## Limitations

- Currently a reader only; editing is not implemented yet
- <add anything else that is not supported, e.g. unsupported frames>

## Future work

- Tag editor: modify title, artist, album and other fields
- Support for more frame types

## Concepts demonstrated

File handling in C, binary data parsing, structures and byte-level formats, command-line arguments, modular programming.

## Author

Dinesh Kumar S – Embedded Systems student, Bangalore
