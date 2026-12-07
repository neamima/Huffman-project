# Huffman Compression

A text file compressor and decompressor written in C, based on **Huffman coding**: frequent characters get short binary codes and rare characters get longer ones, which reduces the file size without losing any data.

## How it works

1. Count how often each character appears in the text.
2. Build a priority queue of characters sorted by frequency.
3. Merge the two least frequent nodes until a single binary tree remains (the Huffman tree).
4. Walk the tree to give each character its binary code (left = `0`, right = `1`).
5. Write the frequency table and the encoded bits to a `.dat` file.

Decompression reads the frequency table back, rebuilds the same tree and decodes the bits.

## Build

```bash
gcc src/main.c src/huffman.c src/bt.c -Iinclude -o huffman
```

## Usage

```bash
./huffman
```

An interactive menu lets you:

1. **Compress** a `.txt` file into a `.dat` file
2. **Decompress** a `.dat` file back into text
3. **Exit**

## Project structure

```text
include/bt.h        binary tree structure
include/huffman.h   priority queue and Huffman functions
src/bt.c            binary tree implementation
src/huffman.c       frequency count, tree building, encoding, file I/O
src/main.c          interactive menu
```
