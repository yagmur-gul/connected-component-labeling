# Connected Component Labeling (C)

A C implementation of the classical **two-pass connected component labeling** algorithm. Reads a binary image in PPM (`P1`) format, detects connected groups of `1` pixels (4-connectivity), assigns each group a unique label, and writes the result both as a labeled text grid and as a colored PPM image.

## How It Works

The algorithm runs in two phases:

1. **First pass — provisional labeling.** Scan the image left-to-right, top-to-bottom. For each `1` pixel, look at its left and top neighbors. If at least one of them already has a label, copy the smallest neighbor label. If not, assign a new label.

2. **Second pass — label merging.** Repeatedly sweep the image; for each labeled pixel, replace its label with the smallest label among its 4-connected neighbors. Stop when a full sweep makes no changes. This resolves cases where two seemingly separate label streams actually belong to the same component.

3. **Remap & colorize.** Compress the surviving labels into a contiguous range (1, 2, 3, …), and assign each label a deterministic RGB color for the output image.

## Build & Run

```bash
make
./ccl
```

The program reads `input.ppm` from the current directory and writes:
- `output.txt` — the labeled grid as integers
- `output.ppm` — a P3 (color) PPM with each component in its own color

## Input Format

PPM `P1` (binary, ASCII) — `0` for background, `1` for foreground:

```
P1
8 6
1 1 0 0 0 1 1 0
1 1 0 0 0 1 1 0
0 0 0 1 0 0 0 0
0 0 0 1 1 0 0 1
0 0 0 0 1 0 0 1
0 0 0 0 0 0 0 1
```

For this input, the program detects four connected components and writes:
```
1 1 0 0 0 2 2 0
1 1 0 0 0 2 2 0
0 0 0 3 0 0 0 0
0 0 0 3 3 0 0 4
0 0 0 0 3 0 0 4
0 0 0 0 0 0 0 4
```

## Project Structure

```
.
├── ccl.c       # Full implementation (single file)
├── Makefile
└── README.md
```

## Concepts Demonstrated

- Classical algorithms (two-pass connected component labeling)
- Manual memory management with `malloc` / `free` for 2D dynamic arrays
- File I/O for both text and image (PPM) formats
- Image-processing fundamentals (binary segmentation, label assignment)

## Notes

Developed as part of an undergraduate course at Gebze Technical University.
