# Typing-Speed-and-Accuracy-Tester

A command-line typing test that combines **C++** and **x86-64 Assembly (NASM)**.
The program shows a paragraph, times the user while they type it, and reports typing speed and accuracy.

Built as a Computer Organization and Assembly Language (COAL) course project.

## How it works

| Part | Language | Job |
| --- | --- | --- |
| `main.cpp` | C++ | Displays the paragraph, takes input, measures time, calculates WPM and accuracy, prints results |
| `analyze.asm` | Assembly | `analyzeText` compares the original and typed text character by character and returns the number of correct characters |

C++ calls the Assembly procedure through an `extern "C"` declaration, passing the address and length of both texts (Windows x64 calling convention: `rcx`, `rdx`, `r8d`, `r9d`). The result comes back in `eax`.

## Calculations

```
Accuracy = correct characters / total characters x 100
WPM      = words typed / time in minutes
```

**Total characters** is the length of the longer text, so missing and extra characters both count as wrong.

## Version 1: strict position matching

`original[i]` is compared only with `typed[i]`. This means a character is correct only if it is in the right position.

Limitation: if the user misses or adds one character, every character after it shifts and is counted as wrong, so the accuracy can drop sharply. Later versions may add a smarter alignment.

## Build and run

Requires NASM and GCC (tested with MSYS2 UCRT64 on Windows).

```
nasm -f win64 analyze.asm -o analyze.o
g++ main.cpp analyze.o -o typing.exe
./typing.exe
```

## Example output

```
=== RESULTS ===
Time taken         : 18.40 seconds
Words typed        : 18
Typing speed       : 58.70 WPM
Correct characters : 108
Wrong characters   : 4
Accuracy           : 96.43 %
```

(Values are illustrative.)

## Project structure

```
.
├── main.cpp       C++ program (input, timing, results)
├── analyze.asm    Assembly procedure analyzeText
├── README.md
```

## Author

Ilham Batool
