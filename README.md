# Bitboard Checkers — CS 3503 Project 1

A terminal checkers game implemented in **C** with 64-bit **bitboards**.

## Build
```bash
make
```

## Run
```bash
./checkers
```

## Commands
- `board` — print the current board
- `move <from> <to>` — move a piece (e.g., `move a3 b4` or `move 17 26`)
- `save <file>` — save the current game
- `load <file>` — load a saved game
- `help` — list commands
- `quit` — exit

## Rules Implemented
- Regular pieces move diagonally **one step** forward (Red up, Black down)
- Kings move diagonally **one step** both directions
- **Single-jump captures** remove the jumped piece (multi-jumps not implemented)
- **King promotion** on the far rank (Red→row 0, Black→row 7)
- **Win detection**: opponent has no pieces or no legal moves

> Only **dark squares** are valid; they’re shown as `.` when empty.

## Save/Load Format
```
p1
p1k
p2
p2k
turn
```

## Example
```
$ ./checkers
Bitboard Checkers (C) — CS 3503 Project 1

    a   b   c   d   e   f   g   h
  +---+---+---+---+---+---+---+---+
8 |   | b |   | b |   | b |   | b | 8
  +---+---+---+---+---+---+---+---+
7 | b |   | b |   | b |   | b |   | 7
  +---+---+---+---+---+---+---+---+
6 |   | b |   | b |   | b |   | b | 6
  +---+---+---+---+---+---+---+---+
5 | . |   | . |   | . |   | . |   | 5
  +---+---+---+---+---+---+---+---+
4 |   | . |   | . |   | . |   | . | 4
  +---+---+---+---+---+---+---+---+
3 | r |   | r |   | r |   | r |   | 3
  +---+---+---+---+---+---+---+---+
2 |   | r |   | r |   | r |   | r | 2
  +---+---+---+---+---+---+---+---+
1 | r |   | r |   | r |   | r |   | 1
  +---+---+---+---+---+---+---+---+
    a   b   c   d   e   f   g   h
Turn: Player 1 (Red)

> move a3 b4
Move applied.
```

## Layout
- `bitops.c/.h` — bitwise primitives (Phase 1)
- `checkers.c/.h` — bitboard state & rules (Phase 2)
- `main.c` — interactive loop
- `Makefile` — build rules
