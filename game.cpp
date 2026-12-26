/*
    Institute of Space Technology, Islamabad
    Department of Computing

    Course: Programming Fundamentals (CS07)
    Semester: Fall 2026
    Project: Rush Hour

    Group Members:

    1. Name: Sohaib Qayyum
       Registration No: 260201061

    2. Name: Maaz Khan
       Registration No: 260201104

    Section: CS-07 B
*/

#include "util.h" // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <sstream>
#include <cstdio>
#include <fstream>
using namespace std;

// Game settings and shared state
const int GAME_SECONDS = 180;
const int WIN_SCORE = 100;
const int FARE = 10;
const int YELLOW_DELAY = 100;
const int RED_DELAY = 180;
const int ROWS = 20;
const int COLS = 20;
const int CELL_SIZE = 40;

int taxiRow = 0; // Top row (0 to 19)
int taxiCol = 0; // Left column (0 to 19)

const int MAX_PASSENGERS = 4;
bool passengerHit[MAX_PASSENGERS] = {};

int* waitingRows = nullptr;
int* waitingCols = nullptr;
bool* waitingActive = nullptr;

int destRow = 0;
int destCol = 0;
bool destActive = false;

float taxiYellow[3] = {1.0f, 1.0f, 0.0f};
float taxiRed[3] = {1.0f, 0.0f, 0.0f};
float* taxiColor = taxiYellow;
float obstacleBrown[3] = {0.55f, 0.30f, 0.12f};
float destinationGreen[3] = {0.0f, 0.75f, 0.0f};
bool hasPassenger = false;
int timeLeft = GAME_SECONDS;
int gameStartMs = 0;
bool gameOver = false;
int gameState = 0; // 0 = Start Menu, 1 = Playing
int menuStep = 0;  // 0 = Select Taxi Color, 1 = Enter Player Name
string playerName = "";
bool isYellowTaxi = true; // true = Yellow, false = Red
const int MAX_HIGHSCORES = 5;
string highScoreNames[MAX_HIGHSCORES];
int highScores[MAX_HIGHSCORES];
int highScoreCount = 0;
bool showLeaderboard = false;
bool saveFailed = false;
bool madeTop5 = false;
// The player's score (increases as the game progresses).
int score = 0;

const int INITIAL_CARS = 3;
const int MAX_CARS = ROWS * COLS;

bool carHit[MAX_CARS] = {};
// Track overtaking progress for each NPC car
bool wasBeside[MAX_CARS] = {};
int carCount = 0;

int* carRows = nullptr;
int* carCols = nullptr;
int* carDirections = nullptr;

// Directions
const int UP = 0;
const int DOWN = 1;
const int LEFT = 2;
const int RIGHT = 3;

// NPC movement timing
const int TIMER_TICK_MS = 50;
int carMoveInterval = 500;
int lastCarMoveTime = -1;

// NPC difficulty progression
int successfulDeliveries = 0;

const int SPEED_INCREASE = 50;
const int MIN_CAR_INTERVAL = TIMER_TICK_MS;
// NPC car colors
float npcColors[3][3] = {
    {0.15f, 0.35f, 0.90f}, // Blue
    {0.60f, 0.20f, 0.80f}, // Purple
    {0.10f, 0.65f, 0.75f}  // Cyan
};

// Background and panels
float uiNavy[3] = {0.04f, 0.09f, 0.16f};
float uiPanel[3] = {0.08f, 0.15f, 0.24f};
float uiBorder[3] = {0.20f, 0.31f, 0.40f};

// Text and highlights
float uiYellow[3] = {1.0f, 0.80f, 0.20f};
float uiRed[3] = {1.0f, 0.31f, 0.33f};
float uiPurple[3] = {0.65f, 0.55f, 0.98f};
float uiTeal[3] = {0.30f, 0.84f, 0.75f};
float uiWhite[3] = {0.96f, 0.96f, 0.93f};
float uiGrey[3] = {0.65f, 0.74f, 0.82f};

// City background
float uiBuilding[3] = {0.07f, 0.13f, 0.21f};
float uiWindow[3] = {0.18f, 0.28f, 0.37f};
float uiRoad[3] = {0.06f, 0.12f, 0.19f};

// The window origin is at the lower left.
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1); // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

//  BOARD FUNCTIONS (Sohaib)

// Creates the 20x20 board in memory and sets every cell to 0 (road).
int** createBoard() {
    int** board = new int*[ROWS]; // layer 1: ROWS row pointers

    for (int r = 0; r < ROWS; r++) {
        board[r] = new int[COLS]; // layer 2: one row of COLS ints

        for (int c = 0; c < COLS; c++) {
            board[r][c] = 0; // 0 = road
        }
    }
    return board;
}

// Frees the board from memory: rows first, then the row-pointer array.
void deleteBoard(int** board) {
    if (board == NULL) return;
    for (int r = 0; r < ROWS; r++) {
        delete[] board[r]; // frees row r (made with new int[COLS])
    }
    delete[] board; // frees the row pointers (made with new int*[ROWS])
}

int** board = nullptr;

// Converts a column number to the x position (left edge) of that cell.
int cellX(int col) { return col * CELL_SIZE; }

// Converts a row number to the y position (bottom edge) of that cell.
// Row 0 is the TOP of the board, but y = 0 is the BOTTOM of the window,
// so the row number is flipped.
int cellY(int row) { return (ROWS - 1 - row) * CELL_SIZE; }

// Taxi artwork (Sohaib)
// City artwork. All dimensions are in pixels inside the original 40px cells.
// Use exact pixel edges (the starter rectangle helper leaves a 1px gap).
float inkCity[] = {0.045f, 0.075f, 0.12f};
float snowCity[] = {1, 1, 1};
float glassCity[] = {0.46f, 0.85f, 0.95f};
float goldCity[] = {1, 0.73f, 0.12f};
float shadeCity[] = {0.77f, 0.82f, 0.86f};

void cityRect(int x, int y, int w, int h, float* color) {
    // The starter helper subtracts 1 from both sizes.
    DrawRectangle(x, y, w + 1, h + 1, color);
}

// One shared car shape. Only the player's car has a roof sign and checks.
void cityCar(int x, int y, float* paint, bool taxi) {
    cityRect(x + 4, y + 5, 32, 3, shadeCity);
    cityRect(x + 9, y + 16, 21, 12, inkCity);
    cityRect(x + 12, y + 25, 15, 5, inkCity);
    cityRect(x + 11, y + 18, 17, 9, paint);
    cityRect(x + 12, y + 19, 6, 7, glassCity);
    cityRect(x + 20, y + 19, 7, 7, glassCity);
    cityRect(x + 2, y + 9, 36, 11, inkCity);
    cityRect(x + 4, y + 11, 32, 7, paint);
    cityRect(x + 33, y + 14, 3, 3, snowCity);
    for (int i = 0; i < 2; i++) {
        DrawCircle(x + 10 + 20 * i, y + 10, 5, inkCity);
        DrawCircle(x + 10 + 20 * i, y + 10, 2, snowCity);
    }
    if (taxi) {
        cityRect(x + 13, y + 29, 14, 7, inkCity);
        cityRect(x + 15, y + 30, 10, 4, paint);
        for (int i = 0; i < 6; i++) {
            cityRect(x + 14 + 2 * i, y + 12, 2, 2, i % 2 ? inkCity : snowCity);
            cityRect(x + 14 + 2 * i, y + 14, 2, 2, i % 2 ? snowCity : inkCity);
        }
    }
}

void drawTaxi() { cityCar(cellX(taxiCol), cellY(taxiRow), taxiColor, true); }

// Marks every cell from (rowStart, colStart) to (rowEnd, colEnd) as a building (1).
void placeBlock(int** board, int rowStart, int colStart, int rowEnd, int colEnd) {
    for (int r = rowStart; r <= rowEnd; r++) {
        for (int c = colStart; c <= colEnd; c++) {
            board[r][c] = 1;
        }
    }
}

// Count the blocked cells in the fixed map.
int countBuildings(int** board) {
    int count = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] == 1) {
                count++;
            }
        }
    }
    return count;
}

// Check the bounds before indexing the board.
bool isRoad(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return false; // check bounds BEFORE reading board
    }
    return board[row][col] == 0;
}

const int MAX_OBSTACLES = 5;
int obstacleRow[MAX_OBSTACLES];
int obstacleCol[MAX_OBSTACLES];
int obstacleCount = 0;

// Obstacle types
const int TREE = 0;
const int BOX = 1;

int obstacleType[MAX_OBSTACLES];

// Custom obstacle colours
float treeGreen[3] = {0.10f, 0.45f, 0.15f};
float boxBrown[3] = {0.75f, 0.45f, 0.20f};
float boxBorder[3] = {0.40f, 0.22f, 0.10f};

// True if there is already an obstacle on this cell.
bool isObstacle(int row, int col) {
    for (int i = 0; i < obstacleCount; i++) {
        if (obstacleRow[i] == row && obstacleCol[i] == col) {
            return true;
        }
    }
    return false;
}

// Allocates memory for all waiting passengers.
void createPassengers() {
    waitingRows = new int[MAX_PASSENGERS];
    waitingCols = new int[MAX_PASSENGERS];
    waitingActive = new bool[MAX_PASSENGERS];

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        waitingRows[i] = -1;
        waitingCols[i] = -1;
        waitingActive[i] = false;
    }
}

// Release the three parallel arrays together.
void deletePassengers() {
    delete[] waitingRows;
    delete[] waitingCols;
    delete[] waitingActive;

    waitingRows = nullptr;
    waitingCols = nullptr;
    waitingActive = nullptr;
}

// Checks whether a waiting passenger occupies a cell.
bool isPassenger(int row, int col) {
    if (waitingActive == nullptr) {
        return false;
    }

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (waitingActive[i] && waitingRows[i] == row && waitingCols[i] == col) {
            return true;
        }
    }

    return false;
}

// Allocates memory for NPC cars.
void createTraffic() {
    carRows = new int[MAX_CARS];
    carCols = new int[MAX_CARS];
    carDirections = new int[MAX_CARS];

    carCount = 0;
}

// Releases NPC car memory.
void deleteTraffic() {
    delete[] carRows;
    delete[] carCols;
    delete[] carDirections;

    carRows = nullptr;
    carCols = nullptr;
    carDirections = nullptr;

    carCount = 0;
}

// Checks whether an NPC car occupies a cell.
bool isOtherCar(int row, int col) {
    for (int i = 0; i < carCount; i++) {
        if (carRows[i] == row && carCols[i] == col) {
            return true;
        }
    }

    return false;
}

const int rowStep[4] = {-1, 1, 0, 0};
const int colStep[4] = {0, 0, -1, 1};

// Remove dead ends from the NPC network. The taxi can still use every road.
// Repeating this step also removes long one-way pockets behind a blockage.
bool trafficRoad[ROWS][COLS];
bool buildTrafficRoads() {
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            trafficRoad[r][c] = isRoad(r, c) && !isObstacle(r, c) && !isPassenger(r, c) &&
                                !(destActive && r == destRow && c == destCol);
        }
    }
    bool changed;
    do {
        changed = false;
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                if (!trafficRoad[r][c]) continue;
                int exits = 0;
                for (int d = 0; d < 4; d++) {
                    int y = r + rowStep[d], x = c + colStep[d];
                    if (isRoad(y, x) && trafficRoad[y][x]) exits++;
                }
                if (exits < 2) {
                    trafficRoad[r][c] = false;
                    changed = true;
                }
            }
        }
    } while (changed);
    for (int i = 0; i < carCount; i++) {
        if (!trafficRoad[carRows[i]][carCols[i]]) return false;
    }
    return true;
}

// Spawn one car on a free traffic road.
bool spawnCar() {
    if (carRows == nullptr || carCount >= MAX_CARS) {
        return false;
    }

    int validCells[ROWS * COLS];
    int count = 0;

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            bool onTaxi = (row == taxiRow && col == taxiCol);

            bool onDestination = (destActive && row == destRow && col == destCol);

            if (trafficRoad[row][col] && !onTaxi && !onDestination && !isObstacle(row, col) &&
                !isPassenger(row, col) && !isOtherCar(row, col)) {
                validCells[count++] = row * COLS + col;
            }
        }
    }

    if (count == 0) {
        return false;
    }

    int cell = validCells[rand() % count];

    carRows[carCount] = cell / COLS;
    carCols[carCount] = cell % COLS;

    carDirections[carCount] = rand() % 4;
    carHit[carCount] = false;
    wasBeside[carCount] = false;

    carCount++;

    return true;
}

// Initializes the NPC traffic system.
bool initTraffic() {
    successfulDeliveries = 0;
    carMoveInterval = 500;
    lastCarMoveTime = -1;

    deleteTraffic();
    createTraffic();
    buildTrafficRoads();

    for (int i = 0; i < INITIAL_CARS; i++) {
        if (!spawnCar()) {
            deleteTraffic();
            return false;
        }
    }

    return true;
}

// Draws all NPC cars.
void drawCars() {
    for (int i = 0; i < carCount; i++)
        cityCar(cellX(carCols[i]), cellY(carRows[i]), npcColors[i % 3], false);
}

// Checks whether an NPC car can move into a cell.
bool canCarMove(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return false;
    }

    if (!isRoad(row, col)) {
        return false;
    }

    if (isObstacle(row, col)) {
        return false;
    }

    if (isPassenger(row, col)) {
        return false;
    }

    if (isOtherCar(row, col)) {
        return false;
    }

    if (row == taxiRow && col == taxiCol) {
        return false;
    }

    if (destActive && row == destRow && col == destCol) {
        return false;
    }

    return true;
}

// Each car picks one destination. Empty roads come first. A car may also
// follow another car into a cell that will be empty after this tick.
int chooseDirection(int car, bool reserved[][COLS]) {
    int start = rand() % 4;
    // Directions are ordered UP, DOWN, LEFT, RIGHT.
    const int opposite[4] = {DOWN, UP, RIGHT, LEFT};
    int behind = opposite[carDirections[car]];
    int reverse = -1;
    int follow = -1;
    for (int k = 0; k < 4; k++) {
        int d = (start + k) % 4;
        int row = carRows[car] + rowStep[d];
        int col = carCols[car] + colStep[d];
        if (!isRoad(row, col) || !trafficRoad[row][col]) continue;
        if (reserved[row][col] || (row == taxiRow && col == taxiCol)) continue;
        if (isOtherCar(row, col))
            follow = d;
        else if (d == behind)
            reverse = d;
        else
            return d;
    }
    if (reverse != -1) return reverse;
    return follow;
}

// Reserve first, then move. If a car has no exit, let it choose first on the next attempt.
bool planTraffic(int nextDirection[], int& first) {
    bool reserved[ROWS][COLS] = {};
    for (int k = 0; k < carCount; k++) {
        int i = (first + k) % carCount;
        int d = chooseDirection(i, reserved);
        if (d == -1) {
            first = i;
            return false;
        }
        nextDirection[i] = d;
        int row = carRows[i] + rowStep[d];
        int col = carCols[i] + colStep[d];
        reserved[row][col] = true;
    }
    return true;
}

// Apply one planned step. A turn interrupts a pass.
void moveCar(int i, int d) {
    carRows[i] += rowStep[d];
    carCols[i] += colStep[d];
    if (carDirections[i] != d) wasBeside[i] = false;
    carDirections[i] = d;
    carHit[i] = false;
}

// A one-cell move from behind to alongside starts a pass.
// A second move in the same direction must take the taxi ahead.
void checkOvertaking(int newRow, int newCol) {
    for (int i = 0; i < carCount; i++) {
        int d = carDirections[i];
        bool sameDirection = newRow - taxiRow == rowStep[d] && newCol - taxiCol == colStep[d];
        bool beside = false;
        bool ahead = false;
        if (sameDirection) {
            if (d == LEFT || d == RIGHT) {
                bool nextLane = abs(newRow - carRows[i]) == 1;
                beside = nextLane && newCol == carCols[i];
                ahead = nextLane && newCol == carCols[i] + colStep[d];
            } else {
                bool nextLane = abs(newCol - carCols[i]) == 1;
                beside = nextLane && newRow == carRows[i];
                ahead = nextLane && newRow == carRows[i] + rowStep[d];
            }
        }
        if (wasBeside[i] && ahead) {
            score++;
            cout << "Overtake +1 | Score: " << score << endl;
        }
        wasBeside[i] = beside;
    }
}

void advanceTraffic() {
    int nextDirection[MAX_CARS];
    int first = 0;
    for (int attempt = 0; attempt < carCount; attempt++) {
        if (planTraffic(nextDirection, first)) {
            for (int i = 0; i < carCount; i++)
                moveCar(i, nextDirection[i]);
            return;
        }
    }

    // In a jam, cars move one at a time into empty cells only.
    for (int i = 0; i < carCount; i++) {
        for (int d = 0; d < 4; d++) {
            int row = carRows[i] + rowStep[d];
            int col = carCols[i] + colStep[d];
            if (canCarMove(row, col) && trafficRoad[row][col]) {
                moveCar(i, d);
                break;
            }
        }
    }
}

void updateTraffic() {
    if (gameState != 1 || gameOver) return;
    int now = glutGet(GLUT_ELAPSED_TIME);
    if (now - lastCarMoveTime < carMoveInterval) return;
    advanceTraffic();
    lastCarMoveTime += carMoveInterval;
    // A slow frame should not cause a burst of catch-up moves.
    if (now - lastCarMoveTime >= carMoveInterval) lastCarMoveTime = now;
}

// Increases traffic difficulty every two deliveries.
void recordSuccessfulDelivery() {
    successfulDeliveries++;

    cout << "Successful deliveries: " << successfulDeliveries << endl;

    if (successfulDeliveries % 2 == 0) {
        // Add another NPC car.
        if (spawnCar()) {
            cout << "New NPC car added!" << endl;
        } else {
            cout << "Unable to spawn another car." << endl;
        }

        // Increase movement speed.
        if (carMoveInterval > MIN_CAR_INTERVAL) {
            // After 14 deliveries, use smaller increases to keep traffic playable.
            int step = carMoveInterval > 150 ? SPEED_INCREASE : 5;
            carMoveInterval -= step;

            if (carMoveInterval < MIN_CAR_INTERVAL) {
                carMoveInterval = MIN_CAR_INTERVAL;
            }
        }

        // Display updated difficulty.
        cout << "Total NPC Cars: " << carCount << endl;

        cout << "Movement Interval: " << carMoveInterval << " ms" << endl;
    }
}

bool allRoadsConnected();

// Spawns one waiting passenger at the specified index.
bool spawnWaitingPassenger(int index, int oldRow = -1, int oldCol = -1) {
    if (waitingActive == nullptr || index < 0 || index >= MAX_PASSENGERS || waitingActive[index]) {
        return false;
    }

    int validCells[ROWS * COLS];
    int count = 0;

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            // A replacement must visibly leave the pickup cell empty.
            if (row == oldRow && col == oldCol) continue;
            bool onTaxi = (row == taxiRow && col == taxiCol);

            bool onDestination = (destActive && row == destRow && col == destCol);
            if (isRoad(row, col) && !onTaxi && !onDestination && !isObstacle(row, col) &&
                !isPassenger(row, col) && !isOtherCar(row, col)) {
                validCells[count++] = row * COLS + col;
            }
        }
    }

    if (count == 0) {
        return false;
    }

    // Try each candidate at most once. Waiting people must not block a route.
    while (count > 0) {
        int choice = rand() % count;
        int cell = validCells[choice];
        validCells[choice] = validCells[--count];
        waitingRows[index] = cell / COLS;
        waitingCols[index] = cell % COLS;
        waitingActive[index] = true;
        if (allRoadsConnected() && buildTrafficRoads()) {
            passengerHit[index] = false;
            return true;
        }
        waitingActive[index] = false;
    }
    return false;
}

// Initializes all waiting passengers.
bool initPassengers() {
    deletePassengers();
    createPassengers();

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (!spawnWaitingPassenger(i)) {
            deletePassengers();
            return false;
        }
    }

    return true;
}

// Draws all active waiting passengers.
void drawPassengers() {
    if (waitingActive == nullptr) return;
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (!waitingActive[i]) continue;
        int x = cellX(waitingCols[i]), y = cellY(waitingRows[i]);
        cityRect(x + 10, y + 3, 20, 3, shadeCity);
        cityRect(x + 14, y + 5, 5, 12, inkCity);
        cityRect(x + 21, y + 5, 5, 12, inkCity);
        cityRect(x + 12, y + 13, 16, 12, inkCity);
        cityRect(x + 14, y + 15, 12, 9, taxiRed);
        DrawCircle(x + 20, y + 30, 7, inkCity);
        DrawCircle(x + 20, y + 30, 5, taxiRed);
        cityRect(x + 27, y + 20, 4, 10, taxiRed);
        cityRect(x + 30, y + 27, 4, 6, taxiRed);
    }
}

// Returns the number of waiting passengers.
int countWaitingPassengers() {
    if (waitingActive == nullptr) {
        return 0;
    }

    int count = 0;

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (waitingActive[i]) {
            count++;
        }
    }

    return count;
}

// Only the four side-adjacent cells count for pickup.
int findAdjacentPassenger() {
    if (waitingActive == nullptr) {
        return -1;
    }

    for (int i = 0; i < MAX_PASSENGERS; i++) {
        if (waitingActive[i]) {
            int rowDiff = abs(taxiRow - waitingRows[i]);
            int colDiff = abs(taxiCol - waitingCols[i]);

            if (rowDiff + colDiff == 1) {
                return i;
            }
        }
    }

    return -1;
}

// Generates a valid destination for the selected passenger.
bool spawnDestinationForPassenger(int pickupRow, int pickupCol) {
    int validCells[ROWS * COLS];
    int count = 0;

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            int distance = abs(row - pickupRow) + abs(col - pickupCol);

            if (isRoad(row, col) && !isObstacle(row, col) && !isPassenger(row, col) &&
                !isOtherCar(row, col) && !(row == taxiRow && col == taxiCol) && distance >= 6) {
                validCells[count++] = row * COLS + col;
            }
        }
    }

    if (count == 0) {
        return false;
    }

    // Try a different flag if this one would trap a car.
    while (count > 0) {
        int i = rand() % count;
        int cell = validCells[i];
        validCells[i] = validCells[--count];
        destRow = cell / COLS;
        destCol = cell % COLS;
        destActive = true;
        if (buildTrafficRoads()) return true;
        destActive = false;
    }
    buildTrafficRoads();
    return false;
}

// Picks up an adjacent passenger and spawns a replacement.
bool pickupPassenger() {
    if (hasPassenger) {
        return false;
    }

    int index = findAdjacentPassenger();

    if (index == -1) {
        cout << "No passenger nearby!" << endl;
        return false;
    }

    int pickupRow = waitingRows[index];
    int pickupCol = waitingCols[index];

    if (!spawnDestinationForPassenger(pickupRow, pickupCol)) {
        cout << "No valid destination available!" << endl;
        return false;
    }

    waitingActive[index] = false;

    // Immediately replenish the waiting passenger.
    if (!spawnWaitingPassenger(index, pickupRow, pickupCol)) {
        waitingRows[index] = pickupRow;
        waitingCols[index] = pickupCol;
        waitingActive[index] = true;

        destActive = false;
        buildTrafficRoads();
        return false;
    }

    hasPassenger = true;

    cout << "Passenger picked up!" << endl;

    cout << "Destination -> Row: " << destRow << ", Col: " << destCol << endl;

    cout << "Waiting passengers: " << countWaitingPassengers() << endl;

    return true;
}

// Drops off the passenger at the correct destination.
bool dropPassenger() {
    if (!hasPassenger || !destActive) {
        return false;
    }

    if (taxiRow != destRow || taxiCol != destCol) {
        cout << "Drive to the GREEN destination!" << endl;

        return false;
    }

    hasPassenger = false;
    destActive = false;
    buildTrafficRoads();

    cout << "Passenger successfully delivered!" << endl;

    return true;
}

// Handles passenger pickup and drop-off.
// 0 = unsuccessful interaction
// 1 = successful pickup
// 2 = successful delivery

int handlePassengerSpace() {
    if (gameOver) {
        return 0;
    }

    if (!hasPassenger) {
        if (pickupPassenger()) {
            return 1;
        }
    } else {
        if (dropPassenger()) {
            return 2;
        }
    }

    return 0;
}

// Places MAX_OBSTACLES obstacles on random road cells.
// Call after creating the board, before initializing passengers.
void spawnObstacles() {
    obstacleCount = 0;

    int validCells[ROWS * COLS];
    int count = 0;
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            bool onTaxi = (row == taxiRow && col == taxiCol);
            bool onPassenger = isPassenger(row, col);

            if (isRoad(row, col) && !onTaxi && !onPassenger && !isObstacle(row, col)) {
                validCells[count++] = row * COLS + col;
            }
        }
    }
    while (obstacleCount < MAX_OBSTACLES && count > 0) {
        int index = rand() % count;
        int cell = validCells[index];
        obstacleRow[obstacleCount] = cell / COLS;
        obstacleCol[obstacleCount] = cell % COLS;

        // Assign tree or box alternately.
        obstacleType[obstacleCount] = obstacleCount % 2;
        obstacleCount++;

        // Reject an obstacle if it cuts off any remaining road.
        if (!allRoadsConnected()) {
            obstacleCount--;
        }
        validCells[index] = validCells[--count]; // remove chosen cell
    }
}

// Draws the destination as a green square with a smaller white square inside it.
void drawDestination() {
    int x = cellX(destCol), y = cellY(destRow);
    cityRect(x + 1, y + 1, 38, 38, destinationGreen);
    cityRect(x + 5, y + 5, 30, 30, snowCity);
    cityRect(x + 12, y + 8, 3, 24, inkCity);
    cityRect(x + 15, y + 20, 15, 12, destinationGreen);
}

// Draws a tree inside its grid cell.
void drawTree(int x, int y) {
    float leaf[] = {.27f, .74f, .37f};
    cityRect(x + 10, y + 3, 20, 3, shadeCity);
    cityRect(x + 17, y + 5, 6, 14, obstacleBrown);
    DrawCircle(x + 13, y + 21, 9, treeGreen);
    DrawCircle(x + 26, y + 21, 10, treeGreen);
    DrawCircle(x + 20, y + 28, 10, treeGreen);
    DrawCircle(x + 18, y + 29, 7, leaf);
    DrawCircle(x + 12, y + 23, 5, leaf);
}

// Draws a wooden box inside its grid cell.
void drawBox(int x, int y) {
    cityRect(x + 7, y + 4, 28, 4, shadeCity);
    cityRect(x + 6, y + 6, 28, 28, boxBorder);
    cityRect(x + 9, y + 9, 22, 22, boxBrown);
    for (int k = 0; k < 5; k++) {
        cityRect(x + 10 + k * 4, y + 10 + k * 4, 4, 4, goldCity);
        cityRect(x + 10 + k * 4, y + 26 - k * 4, 4, 4, goldCity);
    }
}

// Draws every obstacle according to its type.
void drawObstacles() {
    for (int i = 0; i < obstacleCount; i++) {
        int x = cellX(obstacleCol[i]);
        int y = cellY(obstacleRow[i]);

        if (obstacleType[i] == TREE) {
            drawTree(x, y);
        } else if (obstacleType[i] == BOX) {
            drawBox(x, y);
        }
    }
}

// Start at the taxi. Each scan marks free neighbours of known reachable cells.
// Stop when another scan adds nothing. Moving cars are temporary, so ignore them.
bool allRoadsConnected() {
    bool visited[ROWS][COLS] = {};
    visited[taxiRow][taxiCol] = true;
    int reached = 1;
    bool changed;
    do {
        changed = false;
        for (int row = 0; row < ROWS; row++) {
            for (int col = 0; col < COLS; col++) {
                if (!visited[row][col]) continue;
                for (int d = 0; d < 4; d++) {
                    int r = row + rowStep[d];
                    int c = col + colStep[d];
                    if (!isRoad(r, c) || visited[r][c]) continue;
                    if (isObstacle(r, c) || isPassenger(r, c)) continue;
                    visited[r][c] = true;
                    reached++;
                    changed = true;
                }
            }
        }
    } while (changed);
    int freeRoads = ROWS * COLS - countBuildings(board) - obstacleCount - countWaitingPassengers();
    return reached == freeRoads;
}

// Draws all 400 cells. The colour comes from the board data:
// 0 (road) is white, 1 (building) is black.
// One shop covers one rectangular building. x and y are its lower-left corner.
void drawShop(int x, int y, int width, int height, int type) {
    float paint[4][3] = {
        {0.96f, 0.31f, 0.26f}, // Coral
        {0.05f, 0.70f, 0.63f}, // Teal
        {0.55f, 0.44f, 0.94f}, // Purple
        {1.00f, 0.65f, 0.09f}  // Orange
    };
    float frame[] = {0.19f, 0.26f, 0.34f};
    float blue[] = {0.31f, 0.55f, 0.65f};
    float cream[] = {1.0f, 0.91f, 0.72f};
    int middle = x + width / 2;

    // Black building with a colored roof edge.
    cityRect(x, y, width, height, colors[BLACK]);
    cityRect(x + 5, y + height - 9, width - 10, 4, paint[type]);

    // Each outer loop iteration draws a floor. The inner loop draws its windows.
    int windows = (width - 10) / 18;
    int margin = (width - windows * 18) / 2 + 3;
    for (int top = height - 16; top >= 56; top -= 20) {
        for (int i = 0; i < windows; i++) {
            int left = margin + i * 18;
            cityRect(x + left, y + top - 14, 12, 14, frame);
            if ((i + top / 20 + type) % 3 == 0)
                cityRect(x + left + 1, y + top - 12, 10, 11, cream);
            else
                cityRect(x + left + 1, y + top - 12, 10, 11, blue);
            cityRect(x + left + 5, y + top - 13, 2, 13, inkCity);
            cityRect(x + left, y + top - 8, 12, 2, inkCity);
        }
    }

    // Ground-floor glass and door.
    int panes = (width - 10) / 12;
    int start = (width - panes * 12) / 2 + 1;
    for (int i = start; i < start + panes * 12; i += 12) {
        cityRect(x + i, y + 6, 9, 21, blue);
        cityRect(x + i, y + 16, 9, 10, glassCity);
    }
    cityRect(middle - 10, y, 20, 28, inkCity);
    cityRect(middle - 7, y + 3, 14, 23, paint[type]);
    cityRect(middle - 5, y + 12, 10, 11, cream);

    // Alternate colored and cream stripes using the remainder.
    for (int i = 0; i < width / 10 - 1; i++) {
        int left = x + 5 + i * 10;
        float* stripe = paint[type];
        if (i % 2 == 1) stripe = cream;
        cityRect(left, y + 29, 10, 10, stripe);
        DrawCircle(left + 5, y + 29, 4, stripe);
    }

    // Small shops only have windows. Large shops get a landmark sign.
    if (height < 120 || width < 120) return;
    int cy = y + height / 2 + 13;
    cityRect(middle - 23, cy - 21, 46, 42, colors[BLACK]);
    cityRect(middle - 20, cy - 18, 40, 36, paint[type]);
    cityRect(middle - 18, cy - 16, 36, 32, inkCity);
    if (type == 0) { // Doughnut
        DrawCircle(middle, cy, 12, paint[type]);
        DrawCircle(middle, cy, 6, inkCity);
        cityRect(middle - 8, cy + 6, 4, 2, cream);
    } else if (type == 1) { // Pharmacy
        cityRect(middle - 4, cy - 12, 8, 24, paint[type]);
        cityRect(middle - 12, cy - 4, 24, 8, paint[type]);
    } else if (type == 2) { // Music shop
        cityRect(middle + 2, cy - 6, 4, 18, paint[type]);
        cityRect(middle + 5, cy + 6, 6, 6, paint[type]);
        DrawCircle(middle - 1, cy - 6, 6, paint[type]);
    } else { // Cafe
        DrawCircle(middle + 7, cy, 6, paint[type]);
        DrawCircle(middle + 7, cy, 3, inkCity);
        cityRect(middle - 11, cy - 7, 18, 13, paint[type]);
        cityRect(middle - 13, cy - 11, 26, 2, cream);
        cityRect(middle - 6, cy + 8, 2, 5, cream);
        cityRect(middle, cy + 8, 2, 5, cream);
    }
}

// Read the existing map. Drawing never changes board values or uses rand().
void drawBoard(int** board) {
    float grid[] = {0.91f, 0.90f, 0.87f};
    float stripe[] = {0.79f, 0.80f, 0.79f};
    cityRect(0, 0, COLS * CELL_SIZE, ROWS * CELL_SIZE, grid);

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int x = cellX(c);
            int y = cellY(r);
            if (board[r][c] == 0) {
                DrawSquare(x, y, CELL_SIZE, snowCity);
                if ((r == 5 || r == 10 || r == 15) && (c == 5 || c == 15)) {
                    for (int i = 0; i < 6; i++)
                        cityRect(x + 3 + i * 6, y + 9, 3, 21, stripe);
                }
            } else {
                // Only the top-left cell draws the shop, once per building.
                if (r > 0 && board[r - 1][c] == 1) continue;
                if (c > 0 && board[r][c - 1] == 1) continue;

                int across = 1;
                int down = 1;
                while (c + across < COLS && board[r][c + across] == 1)
                    across++;
                while (r + down < ROWS && board[r + down][c] == 1)
                    down++;

                // Convert the bottom row into the lower-left drawing position.
                int bottom = cellY(r + down - 1);
                int type = (4 + r / 5 - c / 5) % 4;
                drawShop(x, bottom, across * CELL_SIZE, down * CELL_SIZE, type);
            }
        }
    }
}

void fillBoard(int** board) {
    // Row of blocks 1 (rows 2-4)
    placeBlock(board, 2, 2, 4, 4);
    placeBlock(board, 2, 6, 4, 9);
    placeBlock(board, 2, 11, 4, 14);
    placeBlock(board, 2, 16, 4, 17);

    // Row of blocks 2 (rows 6-9), with a small block in the middle plaza
    placeBlock(board, 6, 2, 9, 4);
    placeBlock(board, 7, 7, 8, 8);
    placeBlock(board, 6, 11, 9, 14);
    placeBlock(board, 6, 16, 9, 17);

    // Row of blocks 3 (rows 11-14), with a small block in the second plaza
    placeBlock(board, 11, 2, 14, 4);
    placeBlock(board, 11, 6, 14, 9);
    placeBlock(board, 12, 12, 13, 13);
    placeBlock(board, 11, 16, 14, 17);

    // Row of blocks 4 (rows 16-17)
    placeBlock(board, 16, 2, 17, 4);
    placeBlock(board, 16, 6, 17, 9);
    placeBlock(board, 16, 11, 17, 14);
    placeBlock(board, 16, 16, 17, 17);
}

// Sort from highest to lowest, moving each name with its score.
void sortLeaderboard() {
    for (int i = 0; i < highScoreCount - 1; i++) {
        for (int j = i + 1; j < highScoreCount; j++) {
            if (highScores[j] > highScores[i]) {
                int tempScore = highScores[i];
                highScores[i] = highScores[j];
                highScores[j] = tempScore;

                string tempName = highScoreNames[i];
                highScoreNames[i] = highScoreNames[j];
                highScoreNames[j] = tempName;
            }
        }
    }
}

// Skip invalid records, keep names with spaces and retain the best five.
void loadLeaderboard() {
    highScoreCount = 0;
    ifstream fin("highscores.txt");
    if (!fin) return;

    string line;
    while (getline(fin, line)) {
        istringstream record(line);
        int points;
        if (!(record >> points)) continue;
        string name;
        getline(record >> ws, name);
        if (!name.empty() && name.back() == '\r') name.pop_back();
        if (name.empty()) name = "Player";
        if (highScoreCount == MAX_HIGHSCORES && points <= highScores[highScoreCount - 1]) continue;

        int slot = MAX_HIGHSCORES - 1;
        if (highScoreCount < MAX_HIGHSCORES) {
            slot = highScoreCount;
            highScoreCount++;
        }
        highScores[slot] = points;
        highScoreNames[slot] = name;
        sortLeaderboard();
    }
    fin.close();
}

// Replace the previous scores only after writing a complete file on Linux/WSL.
bool saveLeaderboard() {
    const char* temp = "highscores.txt.tmp";
    ofstream fout(temp);
    if (!fout) return false;
    for (int i = 0; i < highScoreCount; i++) {
        fout << highScores[i] << " " << highScoreNames[i] << '\n';
    }
    fout.close();
    if (!fout || std::rename(temp, "highscores.txt") != 0) {
        std::remove(temp);
        return false;
    }
    return true;
}

// Save a qualifying score and reload the old list if writing fails.
bool updateLeaderboard(string name, int newScore) {
    if (name.empty()) {
        name = "Player";
    }

    bool updated = false;
    if (highScoreCount < MAX_HIGHSCORES) {
        highScoreNames[highScoreCount] = name;
        highScores[highScoreCount] = newScore;
        highScoreCount++;
        updated = true;
    } else if (newScore > highScores[MAX_HIGHSCORES - 1]) {
        highScoreNames[MAX_HIGHSCORES - 1] = name;
        highScores[MAX_HIGHSCORES - 1] = newScore;
        updated = true;
    }

    if (updated) {
        sortLeaderboard();
        if (!saveLeaderboard()) {
            saveFailed = true;
            loadLeaderboard();
            return false;
        }
        cout << "Leaderboard updated: " << name << " - " << newScore << endl;
    }
    return updated;
}

string fitName(string name, int width) {
    int used = 0;
    for (int i = 0; i < (int)name.size(); i++) {
        used += glutBitmapWidth(GLUT_BITMAP_TIMES_ROMAN_24, (unsigned char)name[i]);
        if (used > width) return name.substr(0, i);
    }
    return name;
}

void drawMenuBackground() {
    DrawRectangle(0, 0, 1020, 840, uiNavy);
    int heights[6] = {120, 230, 160, 280, 190, 250};

    for (int i = 0; i < 17; i++) {
        int x = i * 60;
        int h = heights[i % 6];

        DrawRectangle(x, 90, 55, h, uiBuilding);
        for (int wy = 100; wy < 90 + h - 15; wy += 20) {
            for (int wx = x + 8; wx < x + 45; wx += 15) {
                if ((wx + wy) % 7 == 0)
                    DrawRectangle(wx, wy, 8, 12, uiYellow);
                else
                    DrawRectangle(wx, wy, 8, 12, uiWindow);
            }
        }
    }
    // Road
    DrawRectangle(0, 0, 1020, 90, uiRoad);
    DrawRectangle(0, 90, 1020, 4, uiTeal);

    // Road markings
    for (int x = 0; x < 1020; x += 80) {
        DrawRectangle(x, 70, 40, 4, uiGrey);
    }

    // Night sky stars
    for (int i = 0; i < 40; i++) {
        int sx = (i * 137 + 19) % 1020;
        int sy = 400 + (i * 73) % 430;

        DrawSquare(sx, sy, 2, uiGrey);
    }
}

// Draw a larger taxi preview for the menu
void drawTaxiPreview(int x, int y, float* color, float size) {
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(size, size, 1);

    cityCar(0, 0, color, true);

    glPopMatrix();
}

// Draw scalable menu title
void drawLargeTitle() {
    glPushMatrix();

    glTranslatef(290, 700, 0);
    glScalef(0.55f, 0.55f, 1.0f);
    glColor3fv(uiYellow);
    glLineWidth(7.0f);

    string title = "RUSH HOUR";

    for (int i = 0; i < (int)title.size(); i++) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, title[i]);
    }

    glLineWidth(1.0f);
    glPopMatrix();
}

// Menu steps: choose a taxi, then type a name.
void drawStartMenu() {
    drawMenuBackground();
    drawLargeTitle();
    // Checkered flags
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 5; c++) {
            if ((r + c) % 2 == 0) {
                DrawSquare(160 + c * 15, 730 + r * 15, 15, uiWhite);
                DrawSquare(785 + c * 15, 730 + r * 15, 15, uiWhite);
            }
        }
    }
    DrawString(405, 640, "M A R K E T  C I T Y", uiTeal);
    DrawString(340, 30, "Sohaib Qayyum & Maaz Khan", uiGrey);
    if (showLeaderboard) {
        // Leaderboard panel
        DrawRectangle(197, 145, 626, 440, uiBorder);
        DrawRectangle(200, 148, 620, 434, uiPanel);

        DrawString(385, 545, "TOP 5 LEADERBOARD", uiYellow);

        // Table headings
        DrawString(240, 490, "RANK", uiGrey);
        DrawString(365, 490, "PLAYER NAME", uiGrey);
        DrawString(690, 490, "SCORE", uiGrey);

        DrawRectangle(230, 475, 560, 2, uiBorder);

        // Ranking colors
        float silver[3] = {0.75f, 0.75f, 0.75f};
        float bronze[3] = {0.80f, 0.50f, 0.20f};

        if (highScoreCount == 0) {
            DrawString(400, 380, "No high scores yet!", uiWhite);
            DrawString(330, 335, "Play a game to set the first record.", uiGrey);
        } else {
            for (int i = 0; i < highScoreCount; i++) {
                int yPos = 440 - i * 50;

                float* rankColor = uiWhite;

                if (i == 0)
                    rankColor = uiYellow;
                else if (i == 1)
                    rankColor = silver;
                else if (i == 2)
                    rankColor = bronze;

                DrawString(260, yPos, Num2Str(i + 1), rankColor);

                DrawString(365, yPos, fitName(highScoreNames[i], 300), uiWhite);

                DrawString(690, yPos, Num2Str(highScores[i]), rankColor);

                DrawRectangle(230, yPos - 15, 560, 2, uiBorder);
            }
        }

        DrawString(375, 175, "[B / L] Back to Menu", uiTeal);

        return;
    }

    if (menuStep == 0) {
        DrawString(405, 575, "Choose your taxi", uiWhite);

        // Yellow taxi card
        DrawRectangle(105, 300, 255, 220, uiYellow);
        DrawRectangle(108, 303, 249, 214, uiPanel);

        // Red taxi card
        DrawRectangle(382, 300, 255, 220, uiRed);
        DrawRectangle(385, 303, 249, 214, uiPanel);

        // Random taxi card
        DrawRectangle(659, 300, 255, 220, uiPurple);
        DrawRectangle(662, 303, 249, 214, uiPanel);
        // Taxi previews
        drawTaxiPreview(162, 365, taxiYellow, 3.5f);
        drawTaxiPreview(439, 365, taxiRed, 3.5f);

        // Random taxi previews
        drawTaxiPreview(680, 390, taxiYellow, 2.5f);
        drawTaxiPreview(790, 390, taxiRed, 2.5f);
        DrawString(165, 340, "[1] Yellow", uiYellow);
        DrawString(450, 340, "[2] Red", uiRed);
        DrawString(715, 340, "[3] Random", uiPurple);

        // Leaderboard option
        DrawRectangle(280, 165, 460, 60, uiNavy);
        DrawString(325, 185, "[L] Top 5 Leaderboard  [ESC] Exit", uiWhite);
    } else {
        // Player name panel
        DrawRectangle(197, 155, 626, 425, uiBorder);
        DrawRectangle(200, 158, 620, 419, uiPanel);

        // Selected taxi preview
        drawTaxiPreview(450, 450, taxiColor, 3.0f);

        string chosen = isYellowTaxi ? "Yellow Taxi" : "Red Taxi";
        DrawString(435, 425, chosen, taxiColor);

        // Player name input box
        DrawString(264, 382, "PLAYER NAME", uiGrey);

        DrawRectangle(264, 310, 492, 58, uiTeal);
        DrawRectangle(267, 313, 486, 52, uiNavy);

        DrawString(282, 330, playerName.substr(0, 24) + "_", uiWhite);

        // Start game button
        DrawRectangle(264, 230, 492, 55, uiYellow);
        DrawString(385, 248, "ENTER - Start Game", uiNavy);

        // Instructions
        DrawString(345, 180, "Backspace to edit / ESC to exit", uiGrey);
    }
}

// Draw large text for dashboard
void drawLargeText(int x, int y, string text, float* color, float size) {
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(size, size, 1.0f);
    glColor3fv(color);
    glLineWidth(3.0f);

    for (int i = 0; i < (int)text.size(); i++) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, text[i]);
    }

    glLineWidth(1.0f);
    glPopMatrix();
}

void drawHUD() {
    // Dashboard background and border
    DrawRectangle(800, 0, 220, 840, uiNavy);
    DrawRectangle(800, 0, 3, 840, uiBorder);

    // Board top heading
    DrawRectangle(0, 800, 800, 40, uiNavy);
    DrawString(15, 812, "MARKET CITY", uiYellow);
    DrawString(650, 812, "RUSH HOUR", uiWhite);

    // Player information
    DrawString(820, 800, "DRIVER", uiGrey);
    DrawString(820, 760, fitName(playerName, 135), uiWhite);
    drawTaxiPreview(960, 775, taxiColor, 1.2f);

    DrawRectangle(820, 730, 180, 2, uiBorder);

    // Timer
    int mins = timeLeft / 60;
    int secs = timeLeft % 60;

    string secStr = (secs < 10) ? ("0" + Num2Str(secs)) : Num2Str(secs);

    float* timerColor = uiTeal;

    if (timeLeft <= 30) {
        timerColor = uiRed;
    }

    DrawString(820, 690, "TIME LEFT", uiGrey);

    drawLargeText(820, 635, Num2Str(mins) + ":" + secStr, timerColor, 0.40f);

    // Timer progress bar
    int timeWidth = timeLeft * 180 / GAME_SECONDS;

    if (timeWidth < 0) timeWidth = 0;

    if (timeWidth > 180) timeWidth = 180;

    DrawRectangle(820, 610, 180, 10, uiBorder);

    if (timeWidth > 0) DrawRectangle(820, 610, timeWidth, 10, timerColor);

    DrawRectangle(820, 590, 180, 2, uiBorder);

    // Score
    DrawString(820, 550, "SCORE", uiGrey);
    drawLargeText(820, 495, Num2Str(score), uiYellow, score < -99 ? 0.29f : 0.38f);

    DrawString(950, 495, "/" + Num2Str(WIN_SCORE), uiGrey);

    // Score progress bar
    int barScore = score;

    if (barScore < 0) barScore = 0;

    if (barScore > WIN_SCORE) barScore = WIN_SCORE;

    int scoreWidth = barScore * 180 / WIN_SCORE;

    DrawRectangle(820, 470, 180, 10, uiBorder);

    if (scoreWidth > 0) DrawRectangle(820, 470, scoreWidth, 10, uiYellow);

    DrawRectangle(820, 450, 180, 2, uiBorder);

    // Current mission
    DrawString(820, 410, "MISSION", uiGrey);

    if (hasPassenger) {
        DrawString(820, 370, "Drop off", uiTeal);
        DrawString(820, 340, "at GREEN cell", uiTeal);
    } else {
        DrawString(820, 370, "Pick up a", uiWhite);
        DrawString(820, 340, "passenger", uiWhite);
    }

    DrawRectangle(820, 310, 180, 2, uiBorder);

    // Passenger statistics
    DrawString(820, 270, "Waiting", uiGrey);
    DrawString(970, 270, Num2Str(countWaitingPassengers()), uiWhite);

    DrawString(820, 225, "Delivered", uiGrey);
    DrawString(970, 225, Num2Str(successfulDeliveries), uiWhite);

    DrawRectangle(820, 195, 180, 2, uiBorder);

    // Make difficulty changes visible after each pair of deliveries.
    DrawString(820, 162, "Cars", uiGrey);
    DrawString(960, 162, Num2Str(carCount), uiWhite);
    DrawString(820, 125, "Delay", uiGrey);
    DrawString(920, 125, Num2Str(carMoveInterval) + " ms", uiWhite);
    DrawRectangle(820, 104, 180, 2, uiBorder);
    DrawString(820, 70, "Arrows", uiTeal);
    DrawString(935, 70, "Move", uiWhite);
    DrawString(820, 30, "Space", uiTeal);
    DrawString(915, 30, "Interact", uiWhite);
}

// Show the result after the timer expires.
void drawGameOverScreen() {
    drawMenuBackground();
    drawLargeTitle();

    DrawString(405, 640, "M A R K E T  C I T Y", uiTeal);

    // Select result color
    float* resultColor = uiRed;

    if (score >= WIN_SCORE) {
        resultColor = uiTeal;
    }

    // Result panel
    DrawRectangle(197, 145, 626, 440, resultColor);
    DrawRectangle(200, 148, 620, 434, uiPanel);

    // Win or lose message
    if (score >= WIN_SCORE) {
        DrawString(350, 530, "CONGRATULATIONS! YOU WIN!", resultColor);
    } else {
        DrawString(400, 530, "TIME UP! YOU LOSE!", resultColor);
    }

    DrawRectangle(260, 500, 500, 2, uiBorder);

    // Final score
    DrawString(435, 455, "FINAL SCORE", uiGrey);

    DrawString(450, 410, Num2Str(score) + " / " + Num2Str(WIN_SCORE), resultColor);

    // Player details
    DrawString(300, 355, "Player: " + playerName.substr(0, 24), uiWhite);

    DrawString(300, 310, "Successful deliveries: " + Num2Str(successfulDeliveries), uiWhite);

    // Leaderboard status
    if (saveFailed) {
        DrawString(315, 260, "Could not save highscores.txt", uiRed);
    } else if (madeTop5) {
        DrawString(335, 260, "Score saved to Top 5!", uiYellow);
    } else {
        DrawString(365, 260, "Game completed!", uiGrey);
    }

    // Exit button
    DrawRectangle(350, 175, 320, 50, resultColor);
    DrawString(420, 192, "[ESC] Exit Game", uiNavy);

    DrawString(340, 30, "Sohaib Qayyum & Maaz Khan", uiGrey);
}

// Draw the board before the objects that sit on it.
void GameDisplay() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);

    // Start Menu
    if (gameState == 0) {
        drawStartMenu();
        glutSwapBuffers();
        return;
    }

    // Game Over Screen
    if (gameOver) {
        drawGameOverScreen();
        glutSwapBuffers();
        return;
    }

    // Draw game board
    drawBoard(board);

    // Draw destination
    if (destActive) {
        drawDestination();
    }

    // Draw game objects
    drawObstacles();
    drawPassengers();
    drawCars();

    drawTaxi();

    // Draw HUD
    drawHUD();

    // Display the completed frame
    glutSwapBuffers();
}

// Check time on key events too, so late input cannot change the final score.
void checkClock() {
    if (gameState != 1 || gameOver) return;
    int seconds = (glutGet(GLUT_ELAPSED_TIME) - gameStartMs) / 1000;
    timeLeft = seconds < GAME_SECONDS ? GAME_SECONDS - seconds : 0;
    if (timeLeft > 0) return;
    gameOver = true;
    madeTop5 = updateLeaderboard(playerName, score);
    glutPostRedisplay();
}

// Move one tile on each accepted arrow key.
void NonPrintableKeys(int key, int, int) {
    checkClock();
    if (gameState != 1 || gameOver) return;

    static int lastMoveTime = -RED_DELAY;
    static bool obstacleHit[4] = {};
    int currentTime = glutGet(GLUT_ELAPSED_TIME);
    int moveDelay = isYellowTaxi ? YELLOW_DELAY : RED_DELAY;
    if (currentTime - lastMoveTime < moveDelay) return;

    int direction;
    switch (key) {
        case GLUT_KEY_UP:
            direction = UP;
            break;
        case GLUT_KEY_DOWN:
            direction = DOWN;
            break;
        case GLUT_KEY_LEFT:
            direction = LEFT;
            break;
        case GLUT_KEY_RIGHT:
            direction = RIGHT;
            break;
        default:
            return;
    }
    int newRow = taxiRow + rowStep[direction];
    int newCol = taxiCol + colStep[direction];
    if (!isRoad(newRow, newCol)) return;

    // Each blocked cell can charge once until the taxi moves away.
    int penalty = 0;
    if (isPassenger(newRow, newCol)) {
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (waitingActive[i] && waitingRows[i] == newRow && waitingCols[i] == newCol) {
                if (passengerHit[i]) return;
                passengerHit[i] = true;
                penalty = 5;
                break;
            }
        }
    } else if (isObstacle(newRow, newCol)) {
        if (obstacleHit[direction]) return;
        obstacleHit[direction] = true;
        penalty = isYellowTaxi ? 4 : 2;
    } else if (isOtherCar(newRow, newCol)) {
        for (int i = 0; i < carCount; i++) {
            if (carRows[i] == newRow && carCols[i] == newCol) {
                if (carHit[i]) return;
                carHit[i] = true;
                penalty = isYellowTaxi ? 2 : 3;
                break;
            }
        }
    } else {
        checkOvertaking(newRow, newCol);
        taxiRow = newRow;
        taxiCol = newCol;
        lastMoveTime = currentTime;
        for (int d = 0; d < 4; d++)
            obstacleHit[d] = false;
        for (int i = 0; i < MAX_PASSENGERS; i++)
            passengerHit[i] = false;
        for (int i = 0; i < carCount; i++)
            carHit[i] = false;
    }
    if (penalty > 0) {
        score -= penalty;
        cout << "Collision! -" << penalty << " | Score: " << score << endl;
    }

    glutPostRedisplay();
}

// Enter starts the clock. Space handles pickup and delivery.
void PrintableKeys(unsigned char key, int, int) {
    checkClock();

    if (key == 27) {
        deleteTraffic();
        deletePassengers();
        deleteBoard(board);
        exit(0);
    }
    if (gameState == 0) {
        if (menuStep == 0) {
            if (showLeaderboard) {
                if (key == 'b' || key == 'B' || key == 'l' || key == 'L') {
                    showLeaderboard = false;
                }
            } else if (key == 'l' || key == 'L') {
                loadLeaderboard();
                showLeaderboard = true;
            } else if (key == '1') {
                taxiColor = taxiYellow;
                isYellowTaxi = true;
                menuStep = 1;
            } else if (key == '2') {
                taxiColor = taxiRed;
                isYellowTaxi = false;
                menuStep = 1;
            } else if (key == '3') {
                if (rand() % 2 == 0) {
                    taxiColor = taxiYellow;
                    isYellowTaxi = true;
                } else {
                    taxiColor = taxiRed;
                    isYellowTaxi = false;
                }
                menuStep = 1;
            }
        } else if (menuStep == 1) {
            if (key == 13) { // Enter key
                if (playerName.find_first_not_of(' ') == string::npos) {
                    playerName = "Player";
                }
                gameStartMs = glutGet(GLUT_ELAPSED_TIME);
                gameState = 1;
                lastCarMoveTime = gameStartMs;
                cout << "Game Started! Player: " << playerName
                     << " | Taxi: " << (isYellowTaxi ? "Yellow" : "Red") << endl;
            } else if (key == 8 || key == 127) { // Backspace key
                if (!playerName.empty()) {
                    playerName.erase(playerName.size() - 1);
                }
            } else if (key >= 32 && key <= 126 && playerName.length() < 15) {
                playerName += (char)key;
            }
        }
        glutPostRedisplay();
        return;
    }
    if (gameOver) return;
    if (key == ' ') {
        if (handlePassengerSpace() == 2) {
            score += FARE;
            recordSuccessfulDelivery();
            cout << "Passenger dropped off! +" << FARE << " | Total Score: " << score << endl;
        }
    }

    glutPostRedisplay(); // redraw the screen after the key press
}

// GLUT needs a new timer callback after each tick.
void Timer(int) {
    checkClock();
    updateTraffic();
    glutTimerFunc(TIMER_TICK_MS, Timer, 0);
    glutPostRedisplay(); // redraw the screen after each timer tick
}

// Register callbacks and construct the game once.
int main(int argc, char* argv[]) {
    int windowWidth = 1020;
    int windowHeight = 840;

    InitRandomizer(); // seed the random number generator

    glutInit(&argc, argv);                         // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
    glutCreateWindow("Rush Hour Drivers Sohaib and Maaz"); // window title bar text
    SetCanvasSize(windowWidth, windowHeight);              // set up the coordinate system

    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);      // draw the scene
    glutSpecialFunc(NonPrintableKeys); // arrow keys, F-keys, etc.
    glutKeyboardFunc(PrintableKeys);   // letters, numbers, Escape, etc.
    board = createBoard();
    fillBoard(board);
    if (!allRoadsConnected()) {
        cerr << "Disconnected map." << endl;
        deleteBoard(board);
        return 1;
    }
    spawnObstacles();

    // Spawn passengers first so traffic can avoid their cells.
    if (!initPassengers()) {
        cout << "Passenger initialization failed!" << endl;
        deleteBoard(board);
        return 1;
    }

    if (!initTraffic()) {
        cout << "Traffic initialization failed!" << endl;
        deletePassengers();
        deleteBoard(board);
        return 1;
    }

    // Load existing scores even if the player never opens the leaderboard.
    loadLeaderboard();
    // The countdown starts on Enter. This callback also drives NPC movement.
    glutTimerFunc(TIMER_TICK_MS, Timer, 0);
    glutMainLoop();
    deleteTraffic();
    deletePassengers();
    deleteBoard(board);
    return 0;
}