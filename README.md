# TP3 — Indexing and Search (ED1)

Description
-----------
This repository contains the implementation of Practical Assignment 3 for the Data Structures course (ED1). The program builds data structures (hash tables and linked lists) for indexing and performs searches over a set of documents, handling stopwords and producing ranked results.

Key features
------------
- Building data structures for indexing (hash tables and linked lists).
- Reading and processing stopwords.
- Index construction and query execution to produce document rankings.
- Command-line interface with parameters for input/output files.

Build
-----
Requirements: a C++ compiler (g++ recommended).

To compile the project from the repository root run:

```bash
make
```

The resulting binary is `./bin/buscar` (as defined in the `Makefile`).

Clean build artifacts:

```bash
make clean
```

Usage
-----
Example execution (taken from the `Makefile` comment):

```bash
./bin/buscar -i consulta1 -o ranking1 -c teste -s StopWords
```

Parameters (summary):
- `-i` path to the queries file (input)
- `-o` path for the ranking output file
- `-c` (likely) the corpus directory or corpus file
- `-s` path to the StopWords file

Check the project documentation and the source code comments for details on the exact input formats expected by these parameters.

Repository structure
--------------------
- `bin/`  — generated binary(ies) after building (e.g. `./bin/buscar`).
- `src/`  — C++ source files (e.g. `main.cpp`, `Hash.cpp`, `Indice.cpp`, `StopWords.cpp`, ...).
- `include/` — project headers (`Hash.h`, `StopWords.h`, `Indice.h`, ...).
- `obj/`  — compiled object files (.o) produced by the Makefile.
- `Makefile` — build rules and targets.
- `DocumentacaoTP3_MariaLuiza.pdf` — assignment documentation with usage and implementation details.

Main source files
-----------------
- `src/main.cpp` — program entry point.
- `src/Leitura.cpp` — file reading and parsing logic (likely).
- `src/Hash.cpp`, `src/HashStopWords.cpp` — hash table implementations.
- `src/StopWords.cpp`, `src/ListaEncadeadaStopWords.cpp` — stopwords handling.
- `src/Indice.cpp` — index construction and search logic.
