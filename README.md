# log_parser

A simple C11 command-line tool for parsing and filtering log files with entries formatted as:

```text
[timestamp] [tag] message
```

(For example, Arch Linux `pacman` / `ALPM` logs.)

## Build

Requires `gcc` and `make`:

```sh
make
```

To remove the compiled binary:

```sh
make clean
```

## Usage

```sh
./log_parser <logfile> [filter]
```

- `<logfile>`: Path to the log file to read.
- `[filter]`: Optional substring to filter lines by (case-sensitive). If omitted, all lines are printed.

### Example

```sh
./log_parser sample.log neovim
```

Output:

```text
[Line 25] 2026-12-07T21:37:09+0100 | ALPM -> upgraded neovim (0.12.6-1.1 -> 0.12.7-1.1)
[Line 160] 2026-12-07T21:38:11+0100 | ALPM-SCRIPTLET -> Found snapshot: 2026-11-23 15:11:36 | @/.snapshots/40/snapshot | post   | libluv libutf8proc libvterm lua51-lpeg luajit msgpack-c neovim tree-sitt |
[Line 161] 2026-12-07T21:38:11+0100 | ALPM-SCRIPTLET -> Found snapshot: 2026-11-23 15:11:36 | @/.snapshots/39/snapshot | pre    | pacman -S neovim                                                         |
[total lines: 200] matched lines: 3
```

Lines that do not match the `[timestamp] [tag] message` format are printed with `(unparsed)`.

## Notes & Limits

- Reads lines using a 1024-byte buffer (`main.c`).
- Parsed field limits (`include/parser.h`):
  - `timestamp`: up to 31 characters
  - `tag`: up to 31 characters
  - `message`: up to 511 characters

## Project Structure

- `main.c` — CLI entry point, file reading, filtering, and output formatting
- `include/parser.h` — `LogEntry` struct and `parse_log_line` declaration
- `src/parser.c` — Log line parser implementation
- `Makefile` — Build configuration (`-std=c11 -Wall -Wextra -Werror -g`)
