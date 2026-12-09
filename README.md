# Tic-Tac-Toe

A Tic-Tac-Toe game in C where the computer uses Minimax to find the best possible move.

I built this project to understand how Minimax works in practice, particularly how recursion, backtracking, and game trees come together to make decisions.

The AI explores every possible continuation of the current board and chooses the move with the best outcome, assuming the opponent also plays optimally.

## How it works

The engine builds a game tree by generating every possible move from the current board.

Each node contains a copy of the board, the player to move, its depth, its score, and pointers to its children.

Minimax recursively explores the tree until it reaches a terminal state:

- `10 - depth` if the computer wins
- `depth - 10` if the player wins
- `0` if the game is a draw

It then backtracks through the tree, alternating between maximizing and minimizing the score.

The computer picks the move with the highest resulting score.

## Implementation

- Algorithm: Minimax
- Game tree: Dynamically allocated nodes
- Search: Recursive depth-first traversal
- Memory management: Dynamic allocation using `malloc`

## Running locally

```bash
git clone https://github.com/ItzPrince-cmd/tictactoe.git
cd tictactoe

gcc tictactoe.c -o tictactoe
./tictactoe
```
