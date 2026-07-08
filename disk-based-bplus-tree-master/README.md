# External Merge Sort Engine (C)

Educational systems project that implements external merge sort for heap files using block-level storage primitives.

Built for the course Database Systems Implementation, this repository focuses on sorting large record sets when RAM is limited and data must be processed in disk blocks.

## Project Goal

The implementation sorts heap-file records by person name and surname through a two-stage external sorting pipeline:

1. Sort phase: split the input into chunks and sort each chunk in place.
2. Merge phases: repeatedly perform b-way merge passes until a single sorted run remains.

This mirrors real DBMS behavior where data does not fit entirely in memory.

## Key Features

- External merge sort over block-managed heap files
- Configurable chunk size and b-way merge factor
- Chunk iterators and record iterators for streaming access
- Multi-pass merge output into intermediate files
- Validation utilities in the demo for sorted-chunk correctness

## Core Modules

- Sorting module: shouldSwap, sort_Chunk, sort_FileInChunks
- Merge module: merge input_FileDesc, chunkSize, bWay, output_FileDesc
- Chunk module: CHUNK representation, chunk traversal, per-record access/update
- Demo driver: creates datasets, runs sort plus merge passes, prints chunk counts per phase

## Record Order

Records are ordered lexicographically by:

1. name
2. surname

## Build and Execution

Requirements:
- GCC
- Make
- Shared libraries available under ./lib

```bash
# Compile
make sort

# Compile and run demo scenarios
make run

# Remove build artifact
make clean
```

Binary:

```bash
./build/sort_main
```

## Demo Scenarios

The example program runs two configurations:

- test1: 4608 records, chunk size 1 block, 2-way merge
- test2: 11520 records, chunk size 5 blocks, 4-way merge

It reports:

- initial block count
- chunk count after sort phase
- chunk count after each merge phase

This makes it easy to compare how chunk size and merge fan-in affect the number of passes.

## Contributors

https://github.com/sdi2200200

