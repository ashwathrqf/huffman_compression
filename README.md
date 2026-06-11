# Huffman Text Compression

This project is a C++ implementation of **Huffman Coding**, a widely used algorithmic technique for lossless data compression. It demonstrates how to significantly reduce the spatial footprint of text data by assigning variable-length binary codes to characters based on their frequency of occurrence.

## Features

* **Lossless Compression & Decompression:** Encodes text into a compressed binary format and accurately reconstructs the original string to ensure zero data loss.
* **Frequency-Based Binary Tree:** Utilizes a custom Node structure and a priority queue (min-heap) to efficiently build the Huffman tree.
* **Diagnostic Statistics:** Automatically calculates and displays the original bit size, the compressed bit size, and the total percentage of space reduction.

## Prerequisites

To compile and run this project, you need a C++ compiler installed on your system, such as GCC (MinGW for Windows) or Clang (for macOS/Linux).

## How to Run

1. **Clone the repository** (or download the source code):
   ```bash
   git clone [https://github.com/yourusername/Huffman-Text-Compression.git](https://github.com/yourusername/Huffman-Text-Compression.git)
   cd Huffman-Text-Compression
