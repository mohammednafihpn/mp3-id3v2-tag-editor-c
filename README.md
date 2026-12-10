# C MP3 ID3v2.3 Tag Reader & Editor

A low-level binary metadata parser and non-destructive tag editor written in C for MP3 audio files adhering to the **ID3v2.3** specification. Engineered from first principles without external multimedia libraries, supporting both automated command-line execution (`argc`/`argv`) and an interactive console menu.

---

## Project Overview

MP3 files store track metadata in an ID3v2 container prepended to the raw MPEG audio stream. Modifying variable-length strings in-place risks corrupting adjacent frames or truncating audio data. This tool parses big-endian 10-byte frame headers directly at the byte level, dynamically recalculates frame sizes, reconstructs modified metadata frames into a temporary binary stream, and appends the unaltered MPEG audio payload using buffered chunk I/O before atomically replacing the target file.

---

## Key Features & Edge-Case Validations
* **Dual Execution Modes:** Supports both automated CLI flags (`-v`, `-e`, `-h`) for scripting and an interactive menu-driven loop when invoked with zero arguments.
* **6 Standard ID3v2.3 Frames:** Reads and modifies Title (`TIT2`), Artist (`TPE1`), Album (`TALB`), Year (`TYER`), Genre (`TCON`), and Comment (`COMM`).
* **Custom `COMM` Sub-Frame Framing:** Preserves the 1-byte text encoding (`0x00`), 3-byte ISO-639-2 language code (`eng`), and null description separator required by media players when rewriting comment frames.
* **Magic-Byte & Version Verification:** Validates the 3-byte `"ID3"` file signature and checks major version `2.3` before parsing frame offsets.
* **Memory & Buffer Safety:** Allocates `size + 1` bytes dynamically on the heap to guarantee null-termination without off-by-one heap corruption, and clears `stdin` buffers against non-numeric menu input.
* **Lossless Audio Stream Preservation:** Transfers the remaining multi-megabyte MPEG audio frames in `1024`-byte chunks until `EOF`, ensuring zero audio degradation.

---

## Core Data Structures & Algorithms Used
* **In-Place Byte-Swap Endianness Conversion (`convert_endian`):** ID3v2.3 frame sizes are stored as 32-bit big-endian integers on disk, whereas x86/ARM host architectures operate in little-endian. A `char *` byte-pointer swap algorithm reverses byte indices `[0 <-> 3]` and `[1 <-> 2]` in $O(1)$ time without relying on non-portable network headers.
* **Single-Pass Frame Reconstruction & Stream Copy:** Iterates sequentially through the 6 metadata frames using `fread`/`fwrite` and `fseek` relative offsets (`SEEK_CUR`). Modified frames write updated big-endian lengths and payload bytes; unmodified frames copy raw byte blocks verbatim.
* **Atomic Temporary File Replacement:** Writes the reconstructed header, frames, and chunked audio stream to an intermediate binary file, flushes OS file buffers via `fclose()`, and executes `remove()` + `rename()` to prevent half-written file corruption.

---

## File Architecture Tree

```text
c-mp3-id3v2-tag-editor/
├── mp3_tag.h       # Function prototypes and standard library includes
├── main.c          # CLI argument parser (argc/argv) and interactive menu loop
├── view.c          # Endianness converter and ID3v2.3 binary frame reader
└── edit.c          # Dynamic frame size rewriter and buffered audio copier
```

---

## Compilation & Execution

### Using GCC
```bash
gcc -Wall -Wextra main.c view.c edit.c -o mp3tag
```

### Run Commands
```bash
# 1. Display CLI usage and supported flags
./mp3tag -h

# 2. View metadata tags via CLI
./mp3tag -v sample.mp3

# 3. Edit a specific tag via CLI (-t Title, -a Artist, -A Album, -y Year, -m/-g Genre, -c Comment)
./mp3tag -e -a "Arijit Singh" sample.mp3

# 4. Launch Interactive Menu Mode
./mp3tag
```

---

## Sample Terminal Session

```text
$ ./mp3tag -v sample.mp3

-----------------------  Song Details   ----------------
Title      : Sunny Sunny
Artist     : Yo Yo Honey Singh
Album      : Yaariyan
Year       : 2013
Genre      : Bollywood Music
Comment    : Downloaded From SongsPk.CC
--------------------------------------------------------

$ ./mp3tag -e -a "Arijit Singh" sample.mp3

>>> Tag [TPE1] updated successfully in 'sample.mp3'! <<<

$ ./mp3tag

=====================================
              -- MENU --             
=====================================
1. Help
2. View Details
3. Edit Details
4. Exit
Enter the choice : 2

Enter MP3 file name : sample.mp3

-----------------------  Song Details   ----------------
Title      : Sunny Sunny
Artist     : Arijit Singh
Album      : Yaariyan
Year       : 2013
Genre      : Bollywood Music
Comment    : Downloaded From SongsPk.CC
--------------------------------------------------------
```
