# cpp-text-stats

A lightweight command-line text statistics tool in **C++17** that counts lines, words, and characters, and prints the top recurring words either from a given text file or from a built-in demo text.

## Build & Run

Compile and run demo mode:
`g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o text_stats`
`./text_stats`

Analyze a text file:
`./text_stats sample.txt`