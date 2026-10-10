# QR Code Generator (C++ from Scratch)

A fully self-contained QR Code generator written in C++ with no external QR libraries. Produces scannable PNG, BMP, and PGM output files.

---

## Features

- Encodes any text: numbers, URLs, plain text, symbols
- Auto-selects **Numeric** or **Byte** mode
- Supports all 4 error correction levels: **L / M / Q / H**
- Auto-selects the smallest valid QR version (1–40)
- Evaluates all 8 mask patterns and picks the best one (lowest penalty score)
- Outputs: **PNG** (via lodepng), **BMP** (raw, no external lib), **PGM** (binary)
- Renders QR in terminal using block characters

---

## Build

Requires a C++17-compatible compiler (`g++` recommended).

```bash
g++ -O2 main.cpp QRCode.cpp lodepng.cpp -o main.exe
```

---

## Usage

```bash
# Pass message as command-line argument
.\main.exe "https://github.com"

# Or run interactively
.\main.exe
```

Outputs:
- `qr.png` — recommended for scanning
- `qr.bmp` — raw 24-bit bitmap
- `qr.pgm` — binary PGM (grayscale)

---

## Code Flow

The entire pipeline lives in `QRCode::getQRCode()`, which calls the stages below in sequence.

```mermaid
flowchart TD
    A([User Input]) --> B[Stage 1: Encode to Bit Stream]
    B --> C[Stage 2: Error Correction Codewords]
    C --> D[Stage 3: Final Bit Stream]
    D --> E[Stage 4: Matrix Construction & Masking]
    E --> F[Stage 5: Image Export]
```

---

### Stage 1 — Bit Stream Encoding (`getEncodedBitStream`)

Converts the raw input string into a QR-compliant bit stream.

```mermaid
flowchart TD
    S1[getECLevel] --> S2[getMode]
    S2 --> S3[getSmallestVersion]
    S3 --> S4[getModeIndicator]
    S4 --> S5[getCharacterCountIndicator]
    S5 --> S6{Mode?}
    S6 -- Numeric --> S7[numericModeEncoding]
    S6 -- Byte --> S8[byteModeEncoding]
    S7 --> S9[addBits]
    S8 --> S9
    S9 --> S10[addTerminatorBits]
    S10 --> S11[makeBitStreamMultipleOfEight]
    S11 --> S12[padBitStream]
```

| Step | Function | What it does |
|---|---|---|
| 1 | `getECLevel` | Passes through the chosen EC level (L/M/Q/H) |
| 2 | `getMode` | Detects **NUMERIC** (all digits) or **BYTE** (everything else) |
| 3 | `getSmallestVersion` | Looks up `CAPACITY_TABLE` to find the smallest version (1–40) that fits the data |
| 4 | `getModeIndicator` | Emits 4-bit mode prefix: `0001`=Numeric, `0100`=Byte |
| 5 | `getCharacterCountIndicator` | Emits character count in N bits (N depends on mode and version group) |
| 6a | `numericModeEncoding` | Groups digits into 3s → 10 bits, 2 → 7 bits, 1 → 4 bits |
| 6b | `byteModeEncoding` | Each UTF-8 byte → 8 bits |
| 7 | `addBits` | Concatenates: mode indicator + char count + encoded data |
| 8 | `addTerminatorBits` | Appends up to 4 zero bits to terminate the stream |
| 9 | `makeBitStreamMultipleOfEight` | Zero-pads to the next byte boundary |
| 10 | `padBitStream` | Fills remaining capacity with alternating pad bytes `0xEC` / `0x11` |

---

### Stage 2 — Error Correction (`getErrorCodeWords`)

Computes Reed-Solomon error correction codewords using Galois Field GF(256).

```mermaid
flowchart TD
    E1[divideBitStreamInEightBits] --> E2[groupBitStreamByBlock]
    E2 --> E3[generateLogAntiLog]
    E3 --> E4[generateGeneratorCodeWords]
    E4 --> E5[generateMessageCodeWords]
    E5 --> E6[generateErrorCodeWords]
```

| Step | Function | What it does |
|---|---|---|
| 1 | `divideBitStreamInEightBits` | Splits the bit stream into 8-bit codeword integers |
| 2 | `groupBitStreamByBlock` | Looks up `EC_TABLE` for block/group layout; calls `allocateBlockBits` to split codewords into blocks |
| 3 | `generateLogAntiLog` | Builds GF(256) log and antilog tables using primitive polynomial `x⁸+x⁴+x³+x²+1` (= 285) |
| 4 | `generateGeneratorCodeWords` | Constructs the RS generator polynomial of the required degree over GF(256) |
| 5 | `generateMessageCodeWords` | Converts bit strings into integer message polynomials per block |
| 6 | `generateErrorCodeWords` | Polynomial long division in GF(256) → EC codewords per block |

---

### Stage 3 — Final Bit Stream (`structureFinalBitStream`)

Interleaves data and EC blocks and produces the final flat bit stream.

```mermaid
flowchart TD
    F1[interleaveBlockMessageCodeWord] --> F3[mergeMessageAndErrorCodeWords]
    F2[interleaveBlockErrorCodeWord] --> F3
    F3 --> F4[convertMergedCodeWordToBitStream]
    F4 --> F5[addRemainderBits]
```

| Step | Function | What it does |
|---|---|---|
| 1 | `interleaveBlockMessageCodeWord` | Round-robin interleaves message codeword blocks |
| 2 | `interleaveBlockErrorCodeWord` | Round-robin interleaves EC codeword blocks |
| 3 | `mergeMessageAndErrorCodeWords` | Concatenates interleaved message bytes + interleaved EC bytes |
| 4 | `convertMergedCodeWordToBitStream` | Converts each integer back to its 8-bit string representation |
| 5 | `addRemainderBits` | Appends 0–7 remainder zero bits (version-specific, from `qrRemainderMap`) |

---

### Stage 4 — Matrix Construction & Masking (`modulePlacement` + `getBestMask`)

Builds the full QR symbol grid, places all function patterns, fills data, and selects the optimal mask.

```mermaid
flowchart TD
    M1[setMatrix] --> M2[setFinderPattern x3]
    M2 --> M3[setSeparatorLines]
    M3 --> M4[setTimingLines]
    M4 --> M5[setAlignmentPattern]
    M5 --> M6[setDarkModule]
    M6 --> M7[reserveFormatInfo / reserveVersionInfo]
    M7 --> M8[setBitStream - zigzag data placement]
    M8 --> M9[getBestMask]
    M9 --> M10[applyMask with best mask]
    M10 --> M11[generateFormatBits]
    M11 --> M12[writeFormatInfo - Copy 1 and Copy 2]
    M12 --> M13[generateVersionBits / writeVersionInfo]
```

| Step | Function | What it does |
|---|---|---|
| 1 | `setMatrix` | Allocates `N×N` grid where `N = 21 + 4*(version-1)` |
| 2 | `setFinderPattern` | Places 7×7 finder patterns at top-left, top-right, bottom-left |
| 3 | `setSeparatorLines` | 1-module white border around each finder pattern |
| 4 | `setTimingLines` | Alternating black/white strip on row 6 and column 6 |
| 5 | `setAlignmentPattern` | 5×5 alignment patterns for version ≥ 2 (positions from `ALIGNMENT_TABLE`) |
| 6 | `setDarkModule` | Forces module at `(4*version+9, 8)` to black (QR spec requirement) |
| 7 | `reserveFormatInfo` | Marks format/version info areas so they are skipped during data placement |
| 8 | `setBitStream` | Zigzag right-to-left, bottom-to-top data bit placement |
| 9 | `getBestMask` | Tests all 8 mask patterns; scores each with `calculatePenalty`; selects lowest score |
| 10 | `applyMask` | XORs data modules with the winning mask pattern function |
| 11 | `generateFormatBits` | Produces the 15-bit BCH-encoded format word, XOR'd with mask `101010000010010` |
| 12 | `writeFormatInfo` | Writes format bits to both Copy 1 (around top-left finder) and Copy 2 (top-right + bottom-left) |
| 13 | `generateVersionBits` / `writeVersionInfo` | For version ≥ 7: BCH-encoded 18-bit version info written at two reserved areas |

#### Penalty Scoring (`calculatePenalty`)

Four conditions per the QR spec:

| Rule | Description |
|---|---|
| **P1** | 5+ consecutive same-color modules in a row/column |
| **P2** | 2×2 blocks of same-color modules |
| **P3** | Patterns resembling the finder pattern `1011101` in rows/columns |
| **P4** | Deviation from 50% dark module ratio |

---

### Stage 5 — Image Export

| Function | Output | Notes |
|---|---|---|
| `printMatrix` | Terminal | Renders using `██` (dark) and spaces (light) |
| `generatePNG` | `qr.png` | Scale=12, quiet zone=4; encoded via **lodepng** |
| `generateBMP` | `qr.bmp` | Raw 24-bit BMP header + pixel data, no external library |
| `generateImage` | `qr.pgm` | Binary PGM (P5), legacy format |

---

## Project Structure

```
QR-Code/
├── main.cpp          # Entry point: CLI arg or interactive input → calls QRCode
├── QRCode.h          # Class declaration, tables (CAPACITY_TABLE, EC_TABLE, ALIGNMENT_TABLE, ...)
├── QRCode.cpp        # Full QR pipeline (~1240 lines)
├── lodepng.cpp       # PNG encoder (third-party, single-file)
├── lodepng.h
└── README.md
```

---

## Supported Modes

| Mode | Trigger | Encoding |
|---|---|---|
| **Numeric** | Input contains only digits `0–9` | Groups of 3 digits → 10 bits |
| **Byte** | Any other character present | Each byte → 8 bits (UTF-8 compatible) |

---

## Error Correction Levels

| Level | Recovery Capacity |
|---|---|
| L | ~7% |
| M | ~15% |
| Q | ~25% |
| H | ~30% |

Default in `main.cpp` is **M**. Change `ecLevel` in `main.cpp` to use a different level.

---

## Dependencies

| Library | Purpose | Source |
|---|---|---|
| `lodepng` | PNG encoding | [lodev.org/lodepng](https://lodev.org/lodepng/) — included in repo |

All QR logic (encoding, Reed-Solomon, matrix construction, masking, format/version info) is implemented from scratch with no external QR libraries.
