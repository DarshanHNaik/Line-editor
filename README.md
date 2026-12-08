# Simple Command-Line Line Editor in C

**Course:** Portfolio Building - Studio Course (3rd Semester)
**Team Member:** Darshan H Naik (Roll No: R25EI010)

## Data Structure & Trade-Off
Stores document lines in a 2D character array (`char doc[200][256]`) with `lineCount`:
- **Advantage:** O(1) direct index access to any line without pointer overhead.
- **Trade-off:** O(n) shifting on insert/delete and a fixed limit of 200 lines.

## Features Implemented
- **Core:** Insert (`i`), Delete (`d`), Display (`p`), Save/Load (`s` / `l`).
- **Bonus:** Search (`f`), Find & Replace (`r`), Line/Word/Character Count (`c`).

## How to Compile and Run
Compile: `gcc -Wall -Wextra -o line_editor line_editor.c`
Run: `./line_editor`

See `HELP.md` for command examples and `Line-editor01.jpeg` / `Line-editor02.jpeg` for the hand-written paper design.
