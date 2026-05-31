# DNA Sequence Search (Boyer-Moore)

C++ program that searches for a DNA pattern inside a genome loaded from a FASTA file. It uses the **Boyer-Moore** string-matching algorithm, which is a common choice for bioinformatics because it can skip large chunks of text when there’s no match.

## Contents of the folder
`boyer_moore.cpp` - The search program 
`sequence.fa` - Sample genome (phiX174 phage), the program reads this automatically 

The program skips the first line of the FASTA file (the header with the sequence name) and treats the rest as one long DNA string.

## Prerequisites

- A C++ compiler — **g++** works well on Windows (Eg: via MSYS2)
- `sequence.fa` in the **same folder** as the program when you run it

## How to run

Open the terminal, go to the destination folder and then,

```powershell
g++ boyer_moore.cpp -o boyer_moore.exe
.\boyer_moore.exe
```

When it asks **“Enter the DNA sequence to search:”**, type the pattern you want (letters only, no spaces) and press Enter.

## The Output

- **Match found** — The full sequence is printed again, but every place your pattern appeared is replaced with dashes (`-`), so you can spot where it matched.
- **No match** — You’ll see: `Search sequence not found`

## Troubleshooting

- **“Could not open the FASTA file”** — Make sure `sequence.fa` is in the same directory as `boyer_moore.exe` and that you’re running the program from that folder (or that the file path is correct).
- **`g++` not found** — Install a C++ toolchain (e.g. [MSYS2](https://www.msys2.org/) on Windows) and ensure `g++` is on your PATH.