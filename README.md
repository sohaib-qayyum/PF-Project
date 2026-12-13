# Rush Hour

**A one-player taxi game written in C++ with OpenGL (freeglut).**

Drive a taxi through a 20 x 20 city, pick up waiting passengers, drop them at their destinations, and
score as many points as you can before the 3-minute clock runs out. Dodge the traffic and the
obstacles, because every crash costs you points.

Built as the semester project for **Programming Fundamentals (CS07)**, Department of Computing,
Institute of Space Technology (IST), Islamabad, Fall 2026.

## Team

| Name | Section |
|------|---------|
| Sohaib Qayyum | CS 07 B |
| Maaz Khan | CS 07 B |

Instructor: Muhammad Usman Khan

## How to play

1. **Start menu.** View the top-5 leaderboard, choose your taxi (yellow or red, or let the game pick
   one at random), and enter your name.
2. **Drive.** Use the arrow keys to move the taxi one cell at a time. The taxi can only drive on roads.
3. **Pick up.** Park next to a waiting passenger and press **Space**. Their destination is then
   highlighted in **green**.
4. **Drop off.** Take the passenger to their destination and press **Space** again. A passenger can
   only be dropped at their own destination.
5. **Win.** Score **100 points or more** within **3 minutes**.

### Controls

| Key | Action |
|-----|--------|
| Arrow keys | Move the taxi up, down, left or right |
| Space | Pick up or drop off a passenger |
| Esc | Quit the game |

## The city

- A **20 x 20 board**. **White** cells are roads and **black** cells are buildings.
- The layout is hand-designed. Every road cell is reachable from every other, and the game checks
  this when it starts.
- The taxi starts in the **top-left corner**.
- Between **3 and 5 passengers** are always waiting. They never appear on top of cars or obstacles.
- Other cars and obstacles (trees and boxes) are spread randomly over the roads. The other cars are
  never red or yellow, and they keep moving.

## Scoring

| Event | Points |
|-------|--------|
| Drop a passenger at their destination | +10 |
| Overtake another car | +1 per overtake |
| Hit a person | -5 |

Crash penalties depend on which taxi you chose:

| | Hit a tree or box | Hit another car |
|---|---|---|
| **Red taxi** | -2 | -3 |
| **Yellow taxi** | -4 | -2 |

The yellow taxi is faster than the red one, but it pays more for hitting obstacles.

### Difficulty

Every time you successfully drop **two passengers**, one more car joins the road and all cars speed up.

## Getting started

These steps are for **Ubuntu**, including Ubuntu under **WSL** on Windows.

```bash
# 1. Clone the repository
git clone https://github.com/sohaib-qayyum/PF-Project.git
cd PF-Project

# 2. Install the required libraries (only needed once)
bash install-libraries.sh

# 3. Build
make

# 4. Run
./game
```

Libraries used: **freeglut** and **GLEW** for the window and drawing, and **CImg** for image reading.

## Project structure

| File | Purpose |
|------|---------|
| `game.cpp` | The game itself: board, taxi, cars, passengers, scoring, input and `main()` |
| `util.h` / `util.cpp` | Drawing helpers from the course starter code (shapes, text, colours) |
| `Makefile` | Build instructions |
| `install-libraries.sh` | Installs the required libraries |
| `highscores.txt` | Saved leaderboard (top 5 scores with player names) |

## How it is built

The project is written with the concepts taught in Programming Fundamentals:

- **Dynamic memory and pointers.** The board is a 2D array created with `new` and released with
  `delete[]`.
- **Functions.** Board creation, drawing, movement rules and scoring are each their own function.
- **File handling.** The leaderboard is read from and written to `highscores.txt`.
- **Recursion.** A flood fill from the starting cell proves that no road is cut off.
- **Coordinate mapping.** The board counts rows from the top, while the screen counts pixels from
  the bottom, so one pair of helper functions (`cellX`, `cellY`) converts between them.

Cells are stored as `board[row][col]`: `0` is a road and `1` is a building. Movement code asks one
question, `isRoad(row, col)`, which is false for buildings and for anything outside the board.

## Credits

- Course starter code and drawing library: Department of Computing, IST.
- Game design from the Programming Fundamentals (CS07) semester project specification.
