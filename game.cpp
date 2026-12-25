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

    Section: CS 07 B
*/
// ============================================================

#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <iostream>  // for cout / cin
#include <string>    // for string
#include <cmath>     // for cos, sin, sqrt, etc.
#include <cstdlib>   // for rand()
#include <fstream>   // for highscores.txt file handling
using namespace std;


// ============================================================
//  GLOBAL VARIABLES
//  Variables declared here are accessible from every function.
//  Think of them as the "memory" of your game.
// ============================================================


// ==================== update global variable (maaz-dev) ====================
const int ROWS = 20;
const int COLS = 20;
const int CELL_SIZE = 40;

int taxiRow = 0;   // Top row (0 to 19)
int taxiCol = 0;   // Left column (0 to 19)


// ========== MULTIPLE PASSENGERS (SOHAIB) ==========

const int MAX_PASSENGERS = 4;

int* waitingRows = nullptr;
int* waitingCols = nullptr;
bool* waitingActive = nullptr;

// =================================================




int destRow = 0;
int destCol = 0;
bool destActive = false;

float taxiYellow[3] = {1.0f, 1.0f, 0.0f};
float taxiRed[3]    = {1.0f, 0.0f, 0.0f};
float* taxiColor    = taxiYellow;
float obstacleBrown[3] = {0.55f, 0.30f, 0.12f};
float destinationGreen[3] = {0.0f, 0.75f, 0.0f};
// ===================== global varialble END =====================
// ==================== MAAZ WEEK 2 day-1: PASSENGER & DESTINATION ====================
bool hasPassenger = false;   
int timeLeft = 180;        
int gameStartMs = 0;         
bool gameOver = false;     
int gameState = 0;           // 0 = Start Menu, 1 = Playing
int menuStep = 0;            // 0 = Select Taxi Color, 1 = Enter Player Name
string playerName = "";      // Player ka naam
bool isYellowTaxi = true;    // true = Yellow, false = Red   
const int MAX_HIGHSCORES = 5;
string highScoreNames[MAX_HIGHSCORES];
int highScores[MAX_HIGHSCORES];
int highScoreCount = 0;
bool showLeaderboard = false;   // Start Menu par leaderboard screen toggle
bool leaderboardSaved = false;  // Ek game ka score sirf ek dafa save ho
bool madeTop5 = false;          // Game over screen par Top 5 message ke liye       
// ===================== MAAZ (maaz-dev) =====================
// The player's score (increases as the game progresses).
int score = 0;
// ========== NPC CARS (SOHAIB) ==========

const int INITIAL_CARS = 3;
const int MAX_CARS = ROWS * COLS;

bool carHit[MAX_CARS] = {};
// Track overtaking progress for each NPC car
int overtakeState[MAX_CARS] = {};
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
const int MIN_CAR_INTERVAL = 150;
// NPC car colors
float npcColors[3][3] = {
    {0.15f, 0.35f, 0.90f}, // Blue
    {0.60f, 0.20f, 0.80f}, // Purple
    {0.10f, 0.65f, 0.75f}  // Cyan
};
// ======================================

// ================= MAAZ: GUI COLORS =================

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

// ================= GUI COLORS END =================
// ============================================================
//  SetCanvasSize
//
//  Sets up the coordinate system for the game window.
//  After this call, positions go from (0,0) at the
//  bottom-left to (width-1, height-1) at the top-right.
//
//  You do NOT need to change this function.
// ============================================================

void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);  // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


// ======================Sohaib======================================


   // Adding Function for board!!!
    //  BOARD FUNCTIONS (Sohaib)

    // Creates the 20x20 board in memory and sets every cell to 0 (road).
    int** createBoard() {
      int** board = new int*[ROWS];          // layer 1: ROWS row pointers

    for (int r = 0; r < ROWS; r++) {
        board[r] = new int[COLS];          // layer 2: one row of COLS ints

        for (int c = 0; c < COLS; c++) {
            board[r][c] = 0;               // 0 = road
        }
    }
    return board;
}
//  BOARD FUNCTIONS (Sohaib)

// Frees the board from memory: rows first, then the row-pointer array.
void deleteBoard(int** board) {

    if (board == NULL) return;
    for (int r = 0; r < ROWS; r++) {
        delete[] board[r];      // frees row r (made with new int[COLS])
    }
    delete[] board;             // frees the row pointers (made with new int*[ROWS])
}

int** board = NULL;


// Board 20 x 20 == 400 cells in the board By ===Sohaib===
// Converts a column number to the x position (left edge) of that cell.
int cellX(int col) {
    return col * CELL_SIZE;
}

// Converts a row number to the y position (bottom edge) of that cell.
// Row 0 is the TOP of the board, but y = 0 is the BOTTOM of the window,
// so the row number is flipped.
int cellY(int row) {
    return (ROWS - 1 - row) * CELL_SIZE;
}

// Taxi By Sohaib

// Draws the taxi inside its cell: a body and two wheels.
 // City artwork. All dimensions are in pixels inside the original 40px cells.
// Use exact pixel edges (the starter rectangle helper leaves a 1px gap).
float inkCity[] = {0.045f,0.075f,0.12f};
float snowCity[] = {1,1,1};
float glassCity[] = {0.46f,0.85f,0.95f};
float goldCity[] = {1,0.73f,0.12f};
float shadeCity[] = {0.77f,0.82f,0.86f};

void cityRect(int x,int y,int w,int h,float* color) {
    // The starter helper subtracts 1 from both sizes.
    DrawRectangle(x, y, w+1, h+1, color);
}

// One shared car shape. Only the player's car has a roof sign and checks.
void cityCar(int x,int y,float* paint,bool taxi) {
    cityRect(x+4,y+5,32,3,shadeCity);
    cityRect(x+9,y+16,21,12,inkCity);
    cityRect(x+12,y+25,15,5,inkCity);
    cityRect(x+11,y+18,17,9,paint);
    cityRect(x+12,y+19,6,7,glassCity);
    cityRect(x+20,y+19,7,7,glassCity);
    cityRect(x+2,y+9,36,11,inkCity);
    cityRect(x+4,y+11,32,7,paint);
    cityRect(x+33,y+14,3,3,snowCity);
    for(int i=0;i<2;i++) {
        DrawCircle(x+10+20*i,y+10,5,inkCity);
        DrawCircle(x+10+20*i,y+10,2,snowCity);
    }
    if(taxi) {
        cityRect(x+13,y+29,14,7,inkCity);
        cityRect(x+15,y+30,10,4,paint);
        for(int i=0;i<6;i++) {
            cityRect(x+14+2*i,y+12,2,2,i%2 ? inkCity : snowCity);
            cityRect(x+14+2*i,y+14,2,2,i%2 ? snowCity : inkCity);
        }
    }
}

void drawTaxi() {
    cityCar(cellX(taxiCol),cellY(taxiRow),taxiColor,true);
}

// Marks every cell from (rowStart, colStart) to (rowEnd, colEnd) as a building (1).
void placeBlock(int** board, int rowStart, int colStart, int rowEnd, int colEnd) {
    for (int r = rowStart; r <= rowEnd; r++) {
        for (int c = colStart; c <= colEnd; c++) {
            board[r][c] = 1;
        }
    }
}

// Counts how many cells are buildings (used to check the 35% target).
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

// Maaz uses this before moving the taxi. Outside the board counts as not a road.
bool isRoad(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return false;                  // check bounds BEFORE reading board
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
//Memory cleanup Releases dynamically allocated passenger memory.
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

        if (waitingActive[i] &&
            waitingRows[i] == row &&
            waitingCols[i] == col) {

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

        if (carRows[i] == row &&
            carCols[i] == col) {

            return true;
        }
    }

    return false;
}
// Spawns one NPC car on a valid road.


bool spawnCar() {

    if (carRows == nullptr || carCount >= MAX_CARS) {
        return false;
    }

    int validCells[ROWS * COLS];
    int count = 0;

    for (int row = 0; row < ROWS; row++) {

        for (int col = 0; col < COLS; col++) {

            bool onTaxi =
                (row == taxiRow && col == taxiCol);

            bool onDestination =
                (destActive &&
                 row == destRow && col == destCol);

            if (isRoad(row, col) &&
                !onTaxi &&
                !onDestination &&
                !isObstacle(row, col) &&
                !isPassenger(row, col) &&
                !isOtherCar(row, col)) {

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
    for(int i=0;i<carCount;i++)
        cityCar(cellX(carCols[i]),cellY(carRows[i]),npcColors[i%3],false);
}

// Checks whether an NPC car can move into a cell.
bool canCarMove(int row, int col) {

    if (row < 0 || row >= ROWS ||
        col < 0 || col >= COLS) {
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

    if (destActive &&
        row == destRow && col == destCol) {
        return false;
    }

    return true;
}

// Moves one NPC car.
void moveCar(int index) {

    int rowChange[4] = {-1, 1, 0, 0};
    int colChange[4] = {0, 0, -1, 1};

    int direction = carDirections[index];
    int opposite;

    // Find the opposite direction.
    if (direction % 2 == 0) {
        opposite = direction + 1;
    }
    else {
        opposite = direction - 1;
    }

    int validDirections[4];
    int count = 0;

    // Check available directions.
    for (int d = 0; d < 4; d++) {

        // Avoid immediately reversing.
        if (d == opposite) {
            continue;
        }

        int newRow = carRows[index] + rowChange[d];
        int newCol = carCols[index] + colChange[d];

        if (canCarMove(newRow, newCol)) {
            validDirections[count] = d;
            count++;
        }
    }

    // Reverse if no other direction is available.
    if (count == 0) {

        int newRow = carRows[index] + rowChange[opposite];
        int newCol = carCols[index] + colChange[opposite];

        if (!canCarMove(newRow, newCol)) {
            return;
        }

        direction = opposite;
    }
    else {
        direction = validDirections[rand() % count];
    }

    // Update the car position.
    carRows[index] += rowChange[direction];
    carCols[index] += colChange[direction];

  // Reset overtaking if NPC changes direction
if (carDirections[index] != direction) {
    overtakeState[index] = 0;
}

// Remember the direction
carDirections[index] = direction;

// Reset collision when NPC moves
carHit[index] = false;

}
// Check overtaking for each NPC car maaz
void checkOvertaking(int newRow, int newCol) {

    for (int i = 0; i < carCount; i++) {

        int direction = carDirections[i];

        bool behind = false;
        bool beside = false;
        bool ahead = false;
        bool sameDirection = false;

        // Moving right
        if (direction == RIGHT) {

            sameDirection = (newCol > taxiCol);

            if (abs(newRow - carRows[i]) == 1) {

                behind = (newCol < carCols[i]);
                beside = (newCol == carCols[i]);
                ahead = (newCol > carCols[i]);
            }
        }

        // Moving left
        else if (direction == LEFT) {

            sameDirection = (newCol < taxiCol);

            if (abs(newRow - carRows[i]) == 1) {

                behind = (newCol > carCols[i]);
                beside = (newCol == carCols[i]);
                ahead = (newCol < carCols[i]);
            }
        }

        // Moving up
        else if (direction == UP) {

            sameDirection = (newRow < taxiRow);

            if (abs(newCol - carCols[i]) == 1) {

                behind = (newRow > carRows[i]);
                beside = (newRow == carRows[i]);
                ahead = (newRow < carRows[i]);
            }
        }

        // Moving down
        else if (direction == DOWN) {

            sameDirection = (newRow > taxiRow);

            if (abs(newCol - carCols[i]) == 1) {

                behind = (newRow < carRows[i]);
                beside = (newRow == carRows[i]);
                ahead = (newRow > carRows[i]);
            }
        }

        // Reset if taxi changes direction
        if (!sameDirection) {
            overtakeState[i] = 0;
            continue;
        }

        // Taxi is behind the car
        if (behind) {
            overtakeState[i] = 1;
        }

        // Taxi reaches the side of the car
        else if (beside) {
            overtakeState[i] = 2;
        }

        // Successful overtake
        else if (ahead && overtakeState[i] == 2) {

            score += 1;

            cout << "Successful overtake! +1 point" << endl;
            cout << "Current Score: " << score << endl;

            overtakeState[i] = 0;
        }

        else {
            overtakeState[i] = 0;
        }
    }
}

// Automatically updates all NPC cars.
void updateTraffic() {

    // Cars only move during gameplay.
    if (gameState != 1 || gameOver) {
        return;
    }

    int currentTime = glutGet(GLUT_ELAPSED_TIME);

    // Initialize movement timer.
    if (lastCarMoveTime == -1) {
        lastCarMoveTime = currentTime;
        return;
    }

    // Move cars after the specified interval.
    if (currentTime - lastCarMoveTime >= carMoveInterval) {

        for (int i = 0; i < carCount; i++) {
            moveCar(i);
        }

        lastCarMoveTime = currentTime;
    }
}
// Increases traffic difficulty every two deliveries.
void recordSuccessfulDelivery() {

    successfulDeliveries++;

    cout << "Successful deliveries: "
         << successfulDeliveries << endl;

    if (successfulDeliveries % 2 == 0) {

        // Add another NPC car.
        if (spawnCar()) {
            cout << "New NPC car added!" << endl;
        }
        else {
            cout << "Unable to spawn another car." << endl;
        }

        // Increase movement speed.
        if (carMoveInterval > MIN_CAR_INTERVAL) {

            carMoveInterval -= SPEED_INCREASE;

            if (carMoveInterval < MIN_CAR_INTERVAL) {
                carMoveInterval = MIN_CAR_INTERVAL;
            }
        }

        // Display updated difficulty.
        cout << "Total NPC Cars: "
             << carCount << endl;

        cout << "Movement Interval: "
             << carMoveInterval << " ms" << endl;
    }
}
bool allRoadsConnected();

// Spawns one waiting passenger at the specified index.
bool spawnWaitingPassenger(int index) {

    if (waitingActive == nullptr ||
        index < 0 || index >= MAX_PASSENGERS ||
        waitingActive[index]) {

        return false;
    }

    int validCells[ROWS * COLS];
    int count = 0;

    for (int row = 0; row < ROWS; row++) {

        for (int col = 0; col < COLS; col++) {

            bool onTaxi =
                (row == taxiRow && col == taxiCol);

            bool onDestination =
                (destActive &&
                 row == destRow && col == destCol);
            if (isRoad(row, col) &&
                !onTaxi &&
                !onDestination &&
                !isObstacle(row, col) &&
                !isPassenger(row, col) &&
                !isOtherCar(row, col)) {

                validCells[count++] = row * COLS + col;

            } // Close if
        }     // Close inner for loop
    }         // Close outer for loop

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
        if (allRoadsConnected()) return true;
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
    if(waitingActive==nullptr) return;
    for(int i=0;i<MAX_PASSENGERS;i++) {
        if(!waitingActive[i]) continue;
        int x=cellX(waitingCols[i]),y=cellY(waitingRows[i]);
        cityRect(x+10,y+3,20,3,shadeCity);
        cityRect(x+14,y+5,5,12,inkCity);
        cityRect(x+21,y+5,5,12,inkCity);
        cityRect(x+12,y+13,16,12,inkCity);
        cityRect(x+14,y+15,12,9,taxiRed);
        DrawCircle(x+20,y+30,7,inkCity);
        DrawCircle(x+20,y+30,5,taxiRed);
        cityRect(x+27,y+20,4,10,taxiRed);
        cityRect(x+30,y+27,4,6,taxiRed);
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
// Tests passenger positions and prints the results.
void testPassengers() {

    cout << "\n===== PASSENGER TEST =====\n";

    if (waitingActive == nullptr) {
        cout << "Passengers not initialized.\n";
        return;
    }

    cout << "Total waiting passengers: "
         << countWaitingPassengers() << endl;

    for (int i = 0; i < MAX_PASSENGERS; i++) {

        if (!waitingActive[i]) {
            continue;
        }

        int row = waitingRows[i];
        int col = waitingCols[i];

        cout << "\nPassenger " << i + 1 << endl;

        cout << "Row: " << row
             << " | Column: " << col << endl;

        cout << "Valid road: "
             << (isRoad(row, col) ? "YES" : "NO")
             << endl;

        cout << "On obstacle: "
             << (isObstacle(row, col) ? "YES" : "NO")
             << endl;

        cout << "On taxi: "
             << ((row == taxiRow && col == taxiCol)
                 ? "YES" : "NO")
             << endl;

        bool overlap = false;

        for (int j = 0; j < MAX_PASSENGERS; j++) {

            if (i != j && waitingActive[j] &&
                waitingRows[j] == row &&
                waitingCols[j] == col) {

                overlap = true;
            }
        }

        cout << "Passenger overlap: "
             << (overlap ? "YES" : "NO")
             << endl;
    }

    cout << "\n==========================\n";
}
// Finds a passenger standing next to the taxi.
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

            int distance = abs(row - pickupRow)
                         + abs(col - pickupCol);

            if (isRoad(row, col) && !isObstacle(row, col) &&
                !isPassenger(row, col) && !isOtherCar(row, col) &&
                !(row == taxiRow && col == taxiCol) && distance >= 6) {
                validCells[count++] = row * COLS + col;
            }
        }
    }

    if (count == 0) {
        return false;
    }

    int cell = validCells[rand() % count];

    destRow = cell / COLS;
    destCol = cell % COLS;

    destActive = true;

    return true;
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
    if (!spawnWaitingPassenger(index)) {

        waitingRows[index] = pickupRow;
        waitingCols[index] = pickupCol;
        waitingActive[index] = true;

        destActive = false;

        return false;
    }

    hasPassenger = true;

    cout << "Passenger picked up!" << endl;

    cout << "Destination -> Row: " << destRow
         << ", Col: " << destCol << endl;

    cout << "Waiting passengers: "
         << countWaitingPassengers() << endl;

    return true;
}
// Drops off the passenger at the correct destination.
bool dropPassenger() {

    if (!hasPassenger || !destActive) {
        return false;
    }

    if (taxiRow != destRow || taxiCol != destCol) {

        cout << "Drive to the GREEN destination!"
             << endl;

        return false;
    }

    hasPassenger = false;
    destActive = false;

    cout << "Passenger successfully delivered!"
         << endl;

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
    int x=cellX(destCol),y=cellY(destRow);
    cityRect(x+1,y+1,38,38,destinationGreen);
    cityRect(x+5,y+5,30,30,snowCity);
    cityRect(x+12,y+8,3,24,inkCity);
    cityRect(x+15,y+20,15,12,destinationGreen);
}

// Draws a tree inside its grid cell.
void drawTree(int x,int y) {
    float leaf[] = {.27f,.74f,.37f};
    cityRect(x+10,y+3,20,3,shadeCity);
    cityRect(x+17,y+5,6,14,obstacleBrown);
    DrawCircle(x+13,y+21,9,treeGreen);
    DrawCircle(x+26,y+21,10,treeGreen);
    DrawCircle(x+20,y+28,10,treeGreen);
    DrawCircle(x+18,y+29,7,leaf);
    DrawCircle(x+12,y+23,5,leaf);
}

// Draws a wooden box inside its grid cell.
void drawBox(int x,int y) {
    cityRect(x+7,y+4,28,4,shadeCity);
    cityRect(x+6,y+6,28,28,boxBorder);
    cityRect(x+9,y+9,22,22,boxBrown);
    for(int k=0;k<5;k++) {
        cityRect(x+10+k*4,y+10+k*4,4,4,goldCity);
        cityRect(x+10+k*4,y+26-k*4,4,4,goldCity);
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
//=================Sohaib======================
// Makes a bool grid the same size as the board, every cell false.
bool** createVisited() {
    bool** visited = new bool*[ROWS];
    for (int r = 0; r < ROWS; r++) {
        visited[r] = new bool[COLS];
        for (int c = 0; c < COLS; c++) {
            visited[r][c] = false;
        }
    }
    return visited;
}

// Frees the visited grid: rows first, then the row-pointer array.
void deleteVisited(bool** visited) {
    for (int r = 0; r < ROWS; r++) {
        delete[] visited[r];
    }
    delete[] visited;
}

// Marks every road cell reachable from (row, col).
// isRoad() already returns false outside the board, so no extra bounds check.
void floodFill(int row, int col, bool** visited) {
    if (!isRoad(row, col) || isObstacle(row, col) || isPassenger(row, col)) return;
    if (visited[row][col]) return;      // already counted

    visited[row][col] = true;

    floodFill(row - 1, col, visited);   // up
    floodFill(row + 1, col, visited);   // down
    floodFill(row, col - 1, visited);   // left
    floodFill(row, col + 1, visited);   // right
}

// True if every unoccupied road is reachable from the taxi, ignoring moving cars.
bool allRoadsConnected() {
    bool** visited = createVisited();
    floodFill(taxiRow, taxiCol, visited);

    int reached = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (visited[r][c]) reached++;
        }
    }
    deleteVisited(visited);

    int totalRoads = ROWS * COLS - countBuildings(board) - obstacleCount - countWaitingPassengers();
    return reached == totalRoads;
}

// Draws all 400 cells. The colour comes from the board data:
// 0 (road) is white, 1 (building) is black.
// One shop covers one rectangular building. x and y are its lower-left corner.
void drawShop(int x, int y, int width, int height, int type) {
    float paint[4][3] = {
        {0.96f, 0.31f, 0.26f},  // Coral
        {0.05f, 0.70f, 0.63f},  // Teal
        {0.55f, 0.44f, 0.94f},  // Purple
        {1.00f, 0.65f, 0.09f}   // Orange
    };
    float frame[] = {0.19f, 0.26f, 0.34f};
    float blue[] = {0.31f, 0.55f, 0.65f};
    float cream[] = {1.0f, 0.91f, 0.72f};
    int middle = x + width / 2;

    // Black building with a colored roof edge.
    cityRect(x, y, width, height, colors[BLACK]);
    cityRect(x+5, y+height-9, width-10, 4, paint[type]);

    // Each outer loop iteration draws a floor. The inner loop draws its windows.
    int windows = (width - 10) / 18;
    int margin = (width - windows*18) / 2 + 3;
    for (int top = height-16; top >= 56; top -= 20) {
        for (int i = 0; i < windows; i++) {
            int left = margin + i*18;
            cityRect(x+left, y+top-14, 12, 14, frame);
            if ((i + top/20 + type) % 3 == 0)
                cityRect(x+left+1, y+top-12, 10, 11, cream);
            else
                cityRect(x+left+1, y+top-12, 10, 11, blue);
            cityRect(x+left+5, y+top-13, 2, 13, inkCity);
            cityRect(x+left, y+top-8, 12, 2, inkCity);
        }
    }

    // Ground-floor glass and door.
    int panes = (width - 10) / 12;
    int start = (width - panes*12) / 2 + 1;
    for (int i = start; i < start + panes*12; i += 12) {
        cityRect(x+i, y+6, 9, 21, blue);
        cityRect(x+i, y+16, 9, 10, glassCity);
    }
    cityRect(middle-10, y, 20, 28, inkCity);
    cityRect(middle-7, y+3, 14, 23, paint[type]);
    cityRect(middle-5, y+12, 10, 11, cream);

    // Alternate colored and cream stripes using the remainder.
    for (int i = 0; i < width/10-1; i++) {
        int left = x + 5 + i*10;
        float* stripe = paint[type];
        if (i % 2 == 1) stripe = cream;
        cityRect(left, y+29, 10, 10, stripe);
        DrawCircle(left+5, y+29, 4, stripe);
    }

    // Small shops only have windows. Large shops get a landmark sign.
    if (height < 120 || width < 120) return;
    int cy = y + height/2 + 13;
    cityRect(middle-23, cy-21, 46, 42, colors[BLACK]);
    cityRect(middle-20, cy-18, 40, 36, paint[type]);
    cityRect(middle-18, cy-16, 36, 32, inkCity);
    if (type == 0) {                  // Doughnut
        DrawCircle(middle, cy, 12, paint[type]);
        DrawCircle(middle, cy, 6, inkCity);
        cityRect(middle-8, cy+6, 4, 2, cream);
    } else if (type == 1) {           // Pharmacy
        cityRect(middle-4, cy-12, 8, 24, paint[type]);
        cityRect(middle-12, cy-4, 24, 8, paint[type]);
    } else if (type == 2) {           // Music shop
        cityRect(middle+2, cy-6, 4, 18, paint[type]);
        cityRect(middle+5, cy+6, 6, 6, paint[type]);
        DrawCircle(middle-1, cy-6, 6, paint[type]);
    } else {                          // Cafe
        DrawCircle(middle+7, cy, 6, paint[type]);
        DrawCircle(middle+7, cy, 3, inkCity);
        cityRect(middle-11, cy-7, 18, 13, paint[type]);
        cityRect(middle-13, cy-11, 26, 2, cream);
        cityRect(middle-6, cy+8, 2, 5, cream);
        cityRect(middle, cy+8, 2, 5, cream);
    }
}

// Read the existing map. Drawing never changes board values or uses rand().
void drawBoard(int** board) {
    float grid[] = {0.91f, 0.90f, 0.87f};
    float stripe[] = {0.79f, 0.80f, 0.79f};
    cityRect(0, 0, COLS*CELL_SIZE, ROWS*CELL_SIZE, grid);

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int x = cellX(c);
            int y = cellY(r);
            if (board[r][c] == 0) {
                DrawSquare(x, y, CELL_SIZE, snowCity);
                if ((r == 5 || r == 10 || r == 15) && (c == 5 || c == 15)) {
                    for (int i = 0; i < 6; i++)
                        cityRect(x+3+i*6, y+9, 3, 21, stripe);
                }
            } else {
                // Only the top-left cell draws the shop, once per building.
                if (r > 0 && board[r-1][c] == 1) continue;
                if (c > 0 && board[r][c-1] == 1) continue;

                int across = 1;
                int down = 1;
                while (c+across < COLS && board[r][c+across] == 1) across++;
                while (r+down < ROWS && board[r+down][c] == 1) down++;

                // Convert the bottom row into the lower-left drawing position.
                int bottom = cellY(r+down-1);
                int type = (4 + r/5 - c/5) % 4;
                drawShop(x, bottom, across*CELL_SIZE, down*CELL_SIZE, type);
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
// ==========Sohaib==================================================

// Scores aur names dono ko ek saath descending order (highest first) sort karta hai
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

// highscores.txt se top 5 scores read karta hai (missing/empty file par crash nahi hota)
void loadLeaderboard() {
    highScoreCount = 0;
    for (int i = 0; i < MAX_HIGHSCORES; i++) {
        highScoreNames[i] = "";
        highScores[i] = 0;
    }

    ifstream fin("highscores.txt");
    if (!fin) {
        cout << "highscores.txt not found. Starting with an empty leaderboard." << endl;
        return;
    }

    int s = 0;
    string name = "";
    while (highScoreCount < MAX_HIGHSCORES && (fin >> s)) {
        getline(fin, name);
        while (!name.empty() && name[0] == ' ') {
            name.erase(0, 1);
        }
        if (!name.empty() && name[name.size() - 1] == '\r') {
            name.erase(name.size() - 1);
        }
        if (name.empty()) {
            name = "Player";
        }
        highScores[highScoreCount] = s;
        highScoreNames[highScoreCount] = name;
        highScoreCount++;
    }

    fin.close();
    sortLeaderboard();
}

// Sorted top 5 leaderboard ko highscores.txt mein overwrite karke save karta hai
bool saveLeaderboard() {
    ofstream fout("highscores.txt");
    if (!fout) {
        cout << "Error: Could not open highscores.txt for writing!" << endl;
        return false;
    }

    for (int i = 0; i < highScoreCount; i++) {
        fout << highScores[i] << " " << highScoreNames[i] << "\n";
    }
    fout.close();
    return !fout.fail();
}

// Agar naya score Top 5 mein aaye to add/replace, sort, aur file update karta hai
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
            loadLeaderboard();
            return false;
        }
        cout << "Leaderboard updated: " << name << " - " << newScore << endl;
    }
    return updated;
}
// ===================== MAAZ: LEADERBOARD END ====================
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
// Game start hone se pehle Top 5 Leaderboard, Taxi Color aur Player Name dikhata hai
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

            DrawString(365, yPos,
                       highScoreNames[i].substr(0, 18), uiWhite);

            DrawString(690, yPos,
                       Num2Str(highScores[i]), rankColor);

            DrawRectangle(230, yPos - 15, 560, 1, uiBorder);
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
void drawLargeText(int x, int y, string text,
                   float* color, float size) {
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
   DrawString(820, 760, playerName.substr(0, 10), uiWhite);
    drawTaxiPreview(960, 775, taxiColor, 1.2f);

    DrawRectangle(820, 730, 180, 2, uiBorder);

    // Timer
    int mins = timeLeft / 60;
    int secs = timeLeft % 60;

    string secStr = (secs < 10) ?
                    ("0" + Num2Str(secs)) : Num2Str(secs);

    float* timerColor = uiTeal;

    if (timeLeft <= 30) {
        timerColor = uiRed;
    }

    DrawString(820, 690, "TIME LEFT", uiGrey);

 drawLargeText(820, 635,
              Num2Str(mins) + ":" + secStr,
              timerColor, 0.40f);

    // Timer progress bar
    int timeWidth = timeLeft;

    if (timeWidth < 0)
        timeWidth = 0;

    if (timeWidth > 180)
        timeWidth = 180;

    DrawRectangle(820, 610, 180, 10, uiBorder);

    if (timeWidth > 0)
        DrawRectangle(820, 610, timeWidth, 10, timerColor);

    DrawRectangle(820, 590, 180, 2, uiBorder);

    // Score
    DrawString(820, 550, "SCORE", uiGrey);
drawLargeText(820, 495,
              Num2Str(score), uiYellow, 0.40f);

DrawString(950, 495, "/100", uiGrey);

    // Score progress bar
    int barScore = score;

    if (barScore < 0)
        barScore = 0;

    if (barScore > 100)
        barScore = 100;

    int scoreWidth = barScore * 180 / 100;

    DrawRectangle(820, 470, 180, 10, uiBorder);

    if (scoreWidth > 0)
        DrawRectangle(820, 470, scoreWidth, 10, uiYellow);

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
    DrawString(970, 270,
               Num2Str(countWaitingPassengers()), uiWhite);

    DrawString(820, 225, "Delivered", uiGrey);
    DrawString(970, 225,
               Num2Str(successfulDeliveries), uiWhite);

    DrawRectangle(820, 195, 180, 2, uiBorder);

    // Game controls
    DrawString(820, 155, "CONTROLS", uiGrey);

    DrawString(820, 110, "Arrows", uiTeal);
    DrawString(935, 110, "Move", uiWhite);

    DrawString(820, 65, "Space", uiTeal);
    DrawString(915, 65, "Interact", uiWhite);
}
//updated by Maaz khan in week2 function drawGameOverScreen()
// 3 minutes khatam hone par Win (>= 100) ya Lose screen dikhata hai
void drawGameOverScreen() {

    drawMenuBackground();
    drawLargeTitle();

    DrawString(405, 640, "M A R K E T  C I T Y", uiTeal);

    // Select result color
    float* resultColor = uiRed;

    if (score >= 100) {
        resultColor = uiTeal;
    }

    // Result panel
    DrawRectangle(197, 145, 626, 440, resultColor);
    DrawRectangle(200, 148, 620, 434, uiPanel);

    // Win or lose message
    if (score >= 100) {
        DrawString(350, 530, "CONGRATULATIONS! YOU WIN!", resultColor);
    } else {
        DrawString(400, 530, "TIME UP! YOU LOSE!", resultColor);
    }

    DrawRectangle(260, 500, 500, 2, uiBorder);

    // Final score
    DrawString(435, 455, "FINAL SCORE", uiGrey);

    DrawString(450, 410,
               Num2Str(score) + " / 100", resultColor);

    // Player details
    DrawString(300, 355,
               "Player: " + playerName.substr(0, 24), uiWhite);

    DrawString(300, 310,
               "Successful deliveries: " +
               Num2Str(successfulDeliveries), uiWhite);

    // Leaderboard status
    if (madeTop5) {
        DrawString(335, 260, "Score saved to Top 5!", uiYellow);
    } else {
        DrawString(365, 260, "Game completed!", uiGrey);
    }

    // Exit button
    DrawRectangle(350, 175, 320, 50, resultColor);
    DrawString(420, 192, "[ESC] Exit Game", uiNavy);

    DrawString(340, 30, "Sohaib Qayyum & Maaz Khan", uiGrey);
}
// ===================== MAAZ WEEK 2 HELPERS END =====================
//  GameDisplay


//  This function is called automatically every frame to draw
//  everything on screen.
//
//  ORDER MATTERS: things drawn later appear on top of things
//  drawn earlier (like layers of paper).
//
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
// ============================================================
//  NonPrintableKeys
//
//  Called automatically when an arrow key (or similar
//  non-letter key) is pressed.
//
//  key  -> which key was pressed (e.g. GLUT_KEY_LEFT)
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
// non-printablekeys has been updated on week-2 day-3 and again updated on day-4 (maaz-dev)
void NonPrintableKeys(int key, int x, int y) {
   if (gameState != 1 || gameOver) return;
   // Taxi speed control
static int lastMoveTime = -180;
static bool obstacleHit = false;
static bool passengerHit = false;
int currentTime = glutGet(GLUT_ELAPSED_TIME);
int moveDelay;

if (taxiColor == taxiYellow) {
    moveDelay = 100;
}
else {
    moveDelay = 180;
}

if (currentTime - lastMoveTime < moveDelay) {
    return;
}

    int newRow = taxiRow;       // start from the current cell
    int newCol = taxiCol;

    if (key == GLUT_KEY_LEFT) {
        newCol = taxiCol - 1;
    }
    else if (key == GLUT_KEY_RIGHT) {
        newCol = taxiCol + 1;
    }
    else if (key == GLUT_KEY_UP) {
        newRow = taxiRow - 1;   // row 0 is the top, so up lowers the row
    }
    else if (key == GLUT_KEY_DOWN) {
        newRow = taxiRow + 1;
    }

 
// Check road and collision - updated by Maaz
if ((newRow != taxiRow || newCol != taxiCol)
    && isRoad(newRow, newCol)) {

    // Check if taxi hits a passenger
    if (isPassenger(newRow, newCol)) {

        if (!passengerHit) {
            score -= 5;
            passengerHit = true;

            cout << "Passenger hit! -5 points" << endl;
            cout << "Current Score: " << score << endl;
        }
    }

        // Check collision with NPC cars 
    else if (isOtherCar(newRow, newCol)) {

        for (int i = 0; i < carCount; i++) {

            if (carRows[i] == newRow &&
                carCols[i] == newCol) {

                if (!carHit[i]) {

                    if (isYellowTaxi) {
                        score -= 2;
                        cout << "Yellow taxi hit car! -2 points" << endl;
                    }
                    else {
                        score -= 3;
                        cout << "Red taxi hit car! -3 points" << endl;
                    }

                    carHit[i] = true;

                    cout << "Current Score: " << score << endl;
                }

                break;
            }
        }
    }

    // Check if taxi hits an obstacle updated by maaz khan
    else if (isObstacle(newRow, newCol)) {

        if (!obstacleHit) {

            if (isYellowTaxi) {
                score -= 4;
                cout << "Yellow Taxi hit obstacle! -4 points" << endl;
            }
            else {
                score -= 2;
                cout << "Red Taxi hit obstacle! -2 points" << endl;
            }

            obstacleHit = true;

            cout << "Current Score: " << score << endl;
        }
    }

    else {
     // Move taxi on clear road
checkOvertaking(newRow, newCol);

   taxiRow = newRow ;
   taxiCol = newCol;
   lastMoveTime = currentTime;

        // Reset collision after moving away
        obstacleHit = false;
        passengerHit = false;
        for (int i = 0; i < carCount; i++) {
    carHit[i] = false;
}
    }
}

    cout << "Taxi Position -> Row: " << taxiRow
         << ", Col: " << taxiCol << endl;

    glutPostRedisplay();
}
    // ===================== nonprintablekeys function END =====================

// ============================================================
//  PrintableKeys
//
//  Called automatically when a regular key (a letter, number,
//  Enter, Escape, etc.) is pressed.
//
//  key  -> ASCII code of the key pressed
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void PrintableKeys(unsigned char key, int x, int y) {

    if (key == 27) {
    deleteTraffic();
    deletePassengers();
    deleteBoard(board);
    exit(0);
}
   // ==================== MAAZ WEEK 2: day-2 START MENU INPUT ====================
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
                if (playerName.empty()) {
                    playerName = "Player";
                }
                gameStartMs = glutGet(GLUT_ELAPSED_TIME);
                gameState = 1;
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
    // ===================== MAAZ WEEK 2 day-2 START MENU INPUT END ================
    if (gameOver) return;
// printable keys updated (maaz-dev)
     // ==================== MAAZ WEEK 2: SPACEBAR PICKUP / DROP ====================
    if (key == ' ') {
        if (handlePassengerSpace() == 2) {
            score += 10;
            recordSuccessfulDelivery();
            cout << "Passenger dropped off! +10 | Total Score: " << score << endl;
        }
    }
    // ===================== MAAZ WEEK 2 SPACEBAR END =====================
     
    glutPostRedisplay();    // redraw the screen after the key press
}


// ============================================================
//  Timer
//
//  Called automatically at a regular interval (every 50 ms
//  by default, which is about 10 times per second).
//
//  Use this function to:
//    - Move objects automatically
//    - Check for collisions
//    - Update the score
//    - Spawn enemies
//
//  Do NOT remove the glutTimerFunc call at the bottom ÃƒÂ¢Ã¢â€šÂ¬Ã¢â‚¬Å“
//  it schedules the next Timer call.
// ============================================================
void Timer(int unused) {


    // ==================== MAAZ WEEK 2: 3-MINUTE TIMER ====================
    if (gameState == 1 && !gameOver) {
        int elapsedSeconds = (glutGet(GLUT_ELAPSED_TIME) - gameStartMs) / 1000;
        timeLeft = elapsedSeconds >= 180 ? 0 : 180 - elapsedSeconds;
        if (timeLeft == 0) {
            gameOver = true;
            if (!leaderboardSaved) {
                madeTop5 = updateLeaderboard(playerName, score);
                leaderboardSaved = true;
            }
            cout << "Time Up! Final Score: " << score << endl;
        }
    }
    // ===================== MAAZ WEEK 2 TIMER END =====================
    // Update NPC car movement
updateTraffic();

    // Schedule the next Timer call (100 ms = 0.1 seconds from now)
    glutTimerFunc(100, Timer, 0);

    glutPostRedisplay();    // redraw the screen after each timer tick
}


// ============================================================
//  MouseMoved
//
//  Called automatically when the mouse moves inside the window
//  WITHOUT any button being held down.
//
//  x, y -> current mouse position in window pixels
//  Note: y = 0 is the TOP of the window (opposite of drawing coords)
// ============================================================
void MouseMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Mouse at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MousePressedAndMoved
//
//  Called automatically when the mouse moves inside the window
//  WITH a button held down (i.e. click-and-drag).
//
//  x, y -> current mouse position in window pixels
// ============================================================
void MousePressedAndMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Dragging at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MouseClicked
//
//  Called automatically when a mouse button is pressed or
//  released inside the game window.
//
//  button -> which button: GLUT_LEFT_BUTTON or GLUT_RIGHT_BUTTON
//  state  -> GLUT_DOWN (pressed) or GLUT_UP (released)
//  x, y   -> mouse position when the click happened (pixels)
// ============================================================
void MouseClicked(int button, int state, int x, int y) {

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        cout << "Left click at (" << x << ", " << y << ")" << endl;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        cout << "Right click at (" << x << ", " << y << ")" << endl;
    }

    glutPostRedisplay();
}


// ============================================================
//  main
//
//  This is where the program starts.
//  It sets up the window and registers all the callback
//  functions above so the library knows which function to call
//  for drawing, key presses, mouse events, and the timer.
//
//  You generally do NOT need to change this function.
// ============================================================
int main(int argc, char* argv[]) {

    int windowWidth  = 1020;
    int windowHeight = 840;

    InitRandomizer();                              // seed the random number generator

    glutInit(&argc, argv);                         // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
    glutCreateWindow("Rush Hour Drivers Sohaib and Maaz"); // window title bar text
    SetCanvasSize(windowWidth, windowHeight);      // set up the coordinate system

    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);           // draw the scene
    glutSpecialFunc(NonPrintableKeys);      // arrow keys, F-keys, etc.
    glutKeyboardFunc(PrintableKeys);        // letters, numbers, Escape, etc.
    glutMouseFunc(MouseClicked);            // mouse button clicks
    glutPassiveMotionFunc(MouseMoved);      // mouse movement (no button held)
    glutMotionFunc(MousePressedAndMoved);   // mouse movement (button held down)
    board = createBoard();
    fillBoard(board);
    if (!allRoadsConnected()) {
        cout << "WARNING: some roads are cut off" << endl;
    }
    spawnObstacles();
   // Initialize waiting passengers
if (!initPassengers()) {
    cout << "Passenger initialization failed!" << endl;
    deleteBoard(board);
    return 1;
}
// Initialize NPC traffic update by Maaz khan
if (!initTraffic()) {
    cout << "Traffic initialization failed!" << endl;
    deletePassengers();
    deleteBoard(board);
    return 1;
}
// Load existing leaderboard scores
loadLeaderboard();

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