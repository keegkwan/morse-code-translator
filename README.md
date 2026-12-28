# Morse Code Translator

Translates a text file into Morse code using a templated binary search tree for character-to-code lookups.

## Features

- Recursive tree insertion, traversal, search, and destruction
- File-driven character mapping
- Case-insensitive text conversion

## Build and run

**Requirements:** C++17 compiler and GNU Make. Run from the repository root:

```sh
make
./morse-code-translator
```

## Test

```sh
make test
```

The test target builds the program and runs a small regression or smoke test.

## Notes

The example text is included in Convert.txt. The mapping supports English letters, digits and selected punctuation; unsupported characters are skipped. The tree is not self-balancing.

Original implementation by Keegan Hosch. Build instructions, tests, example fixtures, and targeted portability and correctness fixes were added during portfolio preparation. Existing source acknowledgments are retained.
