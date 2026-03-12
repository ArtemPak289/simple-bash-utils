# 🐚 SimpleBashUtils

> Hand-rolled implementations of the Unix classics `cat` and `grep` — built from scratch in pure C11 with full flag and regex support.

[![Language](https://img.shields.io/badge/language-C11-blue.svg)](https://en.wikipedia.org/wiki/C11_(C_standard_revision))
[![Standard](https://img.shields.io/badge/standard-POSIX.1--2017-lightgrey.svg)](https://pubs.opengroup.org/onlinepubs/9699919799/)
[![Style](https://img.shields.io/badge/style-Google%20C%2B%2B-orange.svg)](https://google.github.io/styleguide/cppguide.html)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

---

## 📖 About

`SimpleBashUtils` is a pet project in which I built fully-compatible clones of two essential Unix text utilities — `cat` and `grep` — entirely from scratch in C. Both utilities pass integration tests that compare their output byte-for-byte against the real GNU/BSD implementations.

This project deepened my understanding of POSIX file I/O, regular expression engines, command-line argument parsing, and writing structured, modular C code.

---

## ✨ Features

### `s21_cat` — Display & concatenate files

Supports all standard flags, including the GNU long-option variants:

| Flag | GNU Long Flag | Description |
|---|---|---|
| `-b` | `--number-nonblank` | Number only non-empty output lines |
| `-e` | – | Show end-of-line characters as `$` (implies `-v`) |
| `-E` | `--show-ends` | Same as `-e` without implying `-v` |
| `-n` | `--number` | Number all output lines |
| `-s` | `--squeeze-blank` | Suppress repeated empty lines |
| `-t` | – | Show tabs as `^I` (implies `-v`) |
| `-T` | `--show-tabs` | Same as `-t` without implying `-v` |
| `-v` | `--show-nonprinting` | Display non-printing characters visibly |

### `s21_grep` — Search text using patterns

Supports all standard flags plus pair flag combinations (e.g. `-iv`, `-in`):

| Flag | Description |
|---|---|
| `-e` | Specify a pattern (can be used multiple times) |
| `-i` | Case-insensitive matching |
| `-v` | Invert match — print non-matching lines |
| `-c` | Count matching lines only |
| `-l` | Print only filenames with matches |
| `-n` | Prefix each matching line with its line number |
| `-h` | Do not print filenames before matches |
| `-s` | Suppress error messages for missing/unreadable files |
| `-f file` | Read patterns from a file |
| `-o` | Print only the matching part of each line |

---

## 🏗️ Project Structure

```
src/
├── cat/
│   ├── s21_cat.c       # cat implementation
│   ├── s21_cat.h
│   └── Makefile
├── grep/
│   ├── s21_grep.c      # grep implementation
│   ├── s21_grep.h
│   └── Makefile
└── common/             # Shared utilities (if any)
```

---

## 🚀 Getting Started

### Prerequisites

- `gcc` (C11 support)
- `make`
- POSIX `regex.h` (ships with all Unix-like systems)

### Build

```bash
# Build s21_cat
cd src
make s21_cat

# Build s21_grep
make s21_grep

# Build both
make all
```

### Usage

```bash
# cat examples
./s21_cat -n file.txt              # Number all lines
./s21_cat -b -s file.txt           # Number non-blank, squeeze blanks
./s21_cat file1.txt file2.txt      # Concatenate two files

# grep examples
./s21_grep "pattern" file.txt          # Basic search
./s21_grep -i "pattern" file.txt       # Case-insensitive
./s21_grep -r -n "TODO" src/*.c        # Line-numbered, multiple files
./s21_grep -e "foo" -e "bar" file.txt  # Multiple patterns
./s21_grep -f patterns.txt file.txt    # Patterns from file
```

### Clean

```bash
make clean
```

---

## 🧪 Testing

Integration tests compare the output of `s21_cat`/`s21_grep` against the system `cat`/`grep` commands across a comprehensive matrix of:
- All individual flags
- All valid pairwise flag combinations
- Edge cases: empty files, binary input, no-match inputs, multiple files

Run the tests with:
```bash
make test
```

---

## 🧠 Key Implementation Notes

- **`s21_grep`** uses the POSIX `regex.h` (`regcomp` / `regexec`) for regular expression matching — fully compliant with POSIX ERE syntax.
- **Flag parsing** uses `getopt_long` for clean, standard-compliant argument handling.
- **Shared modules** between `cat` and `grep` live in `src/common/` to eliminate code duplication.
- **`-e` / `-f` stacking**: Multiple patterns from `-e` and `-f` flags are OR-combined exactly like in GNU grep.

---

## 📐 Architecture

```
┌─────────────────────────────────────────────┐
│                   s21_cat                   │
│  arg_parse → file_reader → line_formatter   │
└─────────────────────────────────────────────┘

┌─────────────────────────────────────────────┐
│                  s21_grep                   │
│  arg_parse → pattern_compiler → file_scan   │
│           └─ regex_match → output_writer    │
└─────────────────────────────────────────────┘
```

---

## 🤝 Contributing

Pull requests are welcome! See [CONTRIBUTING.md](CONTRIBUTING.md) for guidelines.

---

## 📜 License

This project is licensed under the MIT License — see the [LICENSE](LICENSE) file for details.