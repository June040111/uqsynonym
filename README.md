# UQ Synonym Search Tool (C)

A command-line synonym search program developed in C as a university programming project.

## Overview

The program searches a comma-separated thesaurus file for synonyms of a word. It supports optional result constraints, command-line options, and an interactive mode.

## Features

- Search for synonyms by word (case-insensitive)
- Filter results by exact word length using `#` (for example, `happy#4`)
- Pattern matching with `.` as a single-character wildcard (for example, `happy/.....`)
- Sort results and remove duplicates with `--order`
- Load a custom synonym data file with `--file`
- Interactive search when no query is provided
- Validate input and dictionary file format

## Project Structure

```text
.
├── uqsynonym.c       # Program entry point
├── uqsynonym.h       # Shared declarations and Query structure
├── fileio.c         # CLI arguments and dictionary file processing
├── match.c          # Synonym lookup, filtering, sorting
├── validate.c       # Query validation and interactive input
├── Makefile         # Build configuration
└── data/
    └── synonyms.txt # Example synonym dataset
```

## Requirements

- GCC or another compatible C compiler
- GNU Make
- Linux, macOS, or another POSIX-like environment

## Build

```bash
make
```

## Usage

```bash
./uqsynonym happy
./uqsynonym --order happy
./uqsynonym happy#4
./uqsynonym happy/.....
./uqsynonym --file data/synonyms.txt happy
./uqsynonym
```

The example data file uses one synonym group per line, with words separated by commas. Each line must contain at least two alphabetic words, and duplicate words within a line are not allowed.

## Technologies

- C (C99)
- Linux / command-line development
- Vim
- GCC and Make

## Learning Outcomes

- Practiced modular programming by separating file processing, validation, and matching logic
- Worked with pointers, dynamic memory allocation, and cleanup
- Implemented command-line argument handling and interactive input
- Built search constraints, wildcard matching, sorting, and duplicate filtering
- Developed error handling for invalid input and malformed data files

## Project Background

This project was originally completed as university coursework. This repository is a personal portfolio adaptation intended to make the program easier to build and run outside the original university environment.
