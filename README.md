# Snaze — Autonomous Snake-in-a-Maze Terminal Simulation

A **C++17** terminal simulation that blends the classic **Snake** game with maze pathfinding. Controlled by an autonomous AI agent, the snake navigates custom ASCII mazes in search of food pellets using either **recursive backtracking** or **random safe-move** intelligence, driven by a structured game loop and finite state machine.

## Features

- **Autonomous AI modes (`--playertype`):**
  - **`backtracking` (default):** recursively searches the maze while simulating the snake's body state to compute a valid, collision-free path to the current food pellet.
  - **`random`:** selects a random collision-free direction at each step.
- **Game Loop & State Machine architecture:** runs a clean `process_events()` → `update()` → `render()` loop backed by an 11-state simulation machine (`STARTING`, `WELCOME`, `LOAD_LEVEL`, `THINKING`, `RUNNING`, `CRASHED`, `LEVEL_UP`, `EATING`, `WON`, `LOST`, `END`).
- **Multi-level maze support:** parses and validates single- or multi-level `.dat` map files, including 20+ pre-built test and challenge mazes in `assets/`.
- **Configurable simulation:** customize frame rate (`--fps`), starting lives (`--lives`), food target per level (`--food`), and AI mode (`--playertype`) via CLI flags.
- **Real-time terminal HUD & scoring:** renders the live board, remaining lives, food progress, and dynamic score (`+5 × snake size` per pellet eaten).

## Project Structure

```text
.
├── README.md
├── assets/                          # Sample single- and multi-level maze files (.dat)
└── source/
    ├── main.cpp                     # Entry point and main game loop
    ├── simulation.hpp / .cpp        # SnazeSimulation controller, FSM, HUD, and rendering
    ├── validate_arg/
    │   └── module_cli.hpp / .cpp    # CLI argument parsing, validation, and help text
    └── SnakeSubclasses/
        ├── Level.hpp / .cpp         # Maze parser, validator, and level container
        ├── Snake.hpp / .cpp         # Snake body (std::deque), movement, growth, and collision checks
        └── Player.hpp / .cpp        # Backtracking pathfinder and random safe-move AI
```

## Prerequisites

- A **C++17**-compatible compiler (e.g., `g++` or `clang++`, required for `std::filesystem`).

## Building

Compile all source files from the project root:

```bash
g++ -std=c++17 -O2 -Wall \
  source/main.cpp \
  source/simulation.cpp \
  source/validate_arg/module_cli.cpp \
  source/SnakeSubclasses/Level.cpp \
  source/SnakeSubclasses/Player.cpp \
  source/SnakeSubclasses/Snake.cpp \
  -o snaze
```

## Usage

```bash
./snaze [<options>] <input_level_file>
```

### Options

| Option | Description | Default |
| :--- | :--- | :--- |
| `--help` | Displays the usage guide and exits. | — |
| `--fps <num>` | Frame rate (boards rendered per second). | `10` |
| `--lives <num>` | Total number of lives for the snake. | `5` |
| `--food <num>` | Number of food pellets required per level. | `10` |
| `--playertype <type>` | Snake AI mode: `backtracking` or `random`. | `backtracking` |

### Examples

Run with default settings (backtracking AI, 10 FPS, 5 lives, 10 food pellets):

```bash
./snaze assets/level0.dat
```

Run a multi-level maze file at 15 FPS with 3 lives and 8 food pellets per level:

```bash
./snaze --fps 15 --lives 3 --food 8 assets/levels.dat
```

Run using the random movement AI:

```bash
./snaze --playertype random --fps 12 assets/level1.dat
```

## Level File Format

Level files are plain-text `.dat` files containing one or more mazes. Each maze starts with its dimensions (`<rows> <columns>`), followed by the ASCII grid:

```text
6 10
##########
#        #
# #### # #
# #    # #
#&  ##   #
##########
```

- `#` — Wall
- `&` — Snake spawn position
- ` ` (space) — Open path cell

## Architecture Highlights

- **Backtracking Pathfinder (`Player`):** during the `THINKING` state, `callSolution()` invokes a recursive search (`find_solution()`) that tracks visited cells and simulates copies of the `Snake` state to avoid wall and self-collisions. The resulting sequence of moves is stored in a `std::deque<Directions>` and consumed frame by frame in `RUNNING`.
- **Snake Representation (`Snake`):** models the body as a `std::deque<std::pair<int, int>>` for $O(1)$ head insertion and tail removal during movement and growth.

## Authors

- **Olavo Henrique Duarte Gomes** — [GitHub](https://github.com/OlavoGomes) · [LinkedIn](https://www.google.com/search?q=https%3A%2F%2Fwww.linkedin.com%2Fin%2Folavogomesdev)
- **Luca Fernandes França** — [GitHub](https://github.com/lucafranca23)
