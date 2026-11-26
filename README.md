# Peg Solitaire Solver (Resta Um) in C

Solver for **Resta Um** (peg solitaire) on the classic 33-hole cross-shaped board, written in C with **recursive backtracking**. It reads the starting board from a text file, searches for a sequence of jumps that leaves a single peg in the center, and writes every step of the solution to `restaum.out`.

Built for an Algorithms course at Mackenzie Presbyterian University.

## How it works

- The board is a 9x9 matrix: `#` is outside the board, `o` is a peg, a space is an empty hole.
- `mudaPeca` scans the board and, for each peg, tries the four jumps (up, down, left, right) over an adjacent peg into an empty hole.
- Each jump is applied to a **copy** of the board (`memcpy`) and explored recursively, so undoing a move needs no extra bookkeeping.
- The search stops at the first board with exactly one peg left, in the center `[4][4]`. The boards along the winning path are stored and printed from the first to the last step.
- Depth is capped at 32 moves.

## Build and run

```bash
gcc -O2 restaum.c -o restaum
./restaum            # reads input.txt, writes restaum.out
```

`input.txt` holds the starting board (the standard one, with the center hole empty):

```
#########
###ooo###
###ooo###
#ooooooo#
#ooo ooo#
#ooooooo#
###ooo###
###ooo###
#########
```

## Result

On the standard board, the solver finds a solution of **31 jumps (32 boards)** in about **0.6 s** (`-O2`). I counted roughly **7.7 million recursive calls** along the way. I also checked the output with a script: every step is a legal jump (two pegs removed, one placed) and the last board has a single peg in the center.

Excerpt of `examples/restaum.out` (first and last step):

```
Step 1                        Step 32

#########                     #########
###ooo###                     ###   ###
###ooo###                     ###   ###
#ooooooo#                     #       #
#ooo ooo#                     #   o   #
#ooooooo#                     #       #
###ooo###                     ###   ###
###ooo###                     ###   ###
#########                     #########
```

## Limitations

- Plain depth-first search: no pruning and no memory of boards already seen, so other starting boards can take much longer.
- Only 9x9 inputs, and the board must follow the format above.
- State is kept in global variables.
- Source comments and output messages are in Portuguese, the language of the course.

## Author

- [Diego Sugai](https://github.com/DiegoSugai)
