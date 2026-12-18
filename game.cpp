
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


// Position of the player's car (x = horizontal, y = vertical).
// (0, 0) is the bottom-left corner of the window.
int carX = 400;
int carY = 400;
// ==================== update global variable (maaz-dev) ====================
const int ROWS = 20;
const int COLS = 20;
const int CELL_SIZE = 40;

int taxiRow = 0;   // Top row (0 to 19)
int taxiCol = 0;   // Left column (0 to 19)

//Passenger var by sohaib
int passengerRow = 0;
int passengerCol = 0;
bool passengerActive = false;


float taxiYellow[3] = {1.0f, 1.0f, 0.0f};
float taxiRed[3]    = {1.0f, 0.0f, 0.0f};
float* taxiColor    = taxiYellow;
// ===================== global varialble END =====================
// ==================== MAAZ WEEK 2 day-1: PASSENGER & DESTINATION ====================
bool hasPassenger = false;   
int destRow = 0;             
int destCol = 0;  
int timeLeft = 180;        
int timerTicks = 0;         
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

// Controls which direction the demo car is moving.
// true  -> moving left
// false -> moving right
bool movingLeft = true;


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


// ============================================================
//  drawCar
//
//  Draws the player's car as a white square at (carX, carY).
//  To change the car's appearance, modify what's inside here.
// ============================================================
// we use another function instead of this void drawCar() {
//     // DrawSquare(carX, carY, 20, colors[WHITE]);
// }

// ============================================================
//  moveDemoCar
//
//  Automatically bounces the car left and right across the
//  screen to demonstrate the Timer function.
//  This is just an example – you can replace it with your
//  own movement logic.
// ============================================================
void moveDemoCar() {
    if (movingLeft) {
        carX -= 10;             // move left by 10 pixels
        if (carX < 100) {
            movingLeft = false; // reverse direction at the left edge
        }
    } else {
        carX += 10;             // move right by 10 pixels
        if (carX > 900) {
            movingLeft = true;  // reverse direction at the right edge
        }
    }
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
 void drawTaxi() {
    int x = cellX(taxiCol);     // left edge of the taxi's cell
    int y = cellY(taxiRow);     // bottom edge of the taxi's cell

    DrawRectangle(x + 4, y + 10, 32, 18, taxiColor);    // body

    DrawCircle(x + 12, y + 10, 5, colors[BLACK]);       // left wheel
    DrawCircle(x + 28, y + 10, 5, colors[BLACK]);       // right wheel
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
//Puts the pessanger in random place on the road. Sohaib on  15/12/2026
// Puts the passenger on a random road cell that is not the taxi's cell.
void spawnPassenger() {
    int row, col;

    do {
        row = rand() % ROWS;    // random row 0 to 19
        col = rand() % COLS;    // random column 0 to 19
    } while (!isRoad(row, col) || (row == taxiRow && col == taxiCol));
    // repeat while the cell is a building OR it is the taxi's cell

    passengerRow = row;
    passengerCol = col;
    passengerActive = true;
}

// Draws the passenger as a small circle in the middle of its cell.
void drawPassenger() {
    int x = cellX(passengerCol) + CELL_SIZE / 2;   // centre of the cell
    int y = cellY(passengerRow) + CELL_SIZE / 2;

    DrawCircle(x, y, 8, colors[RED]);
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
    if (!isRoad(row, col)) return;      // building or outside the board
    if (visited[row][col]) return;      // already counted

    visited[row][col] = true;

    floodFill(row - 1, col, visited);   // up
    floodFill(row + 1, col, visited);   // down
    floodFill(row, col - 1, visited);   // left
    floodFill(row, col + 1, visited);   // right
}

// True if every road cell can be reached from (0, 0).
bool allRoadsConnected() {
    bool** visited = createVisited();
    floodFill(0, 0, visited);

    int reached = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (visited[r][c]) reached++;
        }
    }
    deleteVisited(visited);

    int totalRoads = ROWS * COLS - countBuildings(board);
    return reached == totalRoads;
}

// Draws all 400 cells. The colour comes from the board data:
// 0 (road) is white, 1 (building) is black.
void drawBoard(int** board) {
    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            if (board[row][col] == 0) {
                DrawSquare(cellX(col), cellY(row), CELL_SIZE, colors[WHITE]);
            } else {
                DrawSquare(cellX(col), cellY(row), CELL_SIZE, colors[BLACK]);
            }
        }
    }
}
    
//================Sohaib Khan===================================
// Places the buildings. createBoard() already made every cell a road (0).
// Each line is one block: (rowStart, colStart) to (rowEnd, colEnd).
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
// ==================== MAAZ WEEK 2: HELPER FUNCTIONS ====================
// Random road cell par green destination banata hai (taxi ki current cell se alag)
void spawnDestination() {
    int r, c;
    do {
        r = rand() % ROWS;
        c = rand() % COLS;
    } while (!isRoad(r, c) || (r == taxiRow && c == taxiCol));

    destRow = r;
    destCol = c;
}

// Green destination cell draw karta hai
void drawDestination() {
    DrawSquare(cellX(destCol), cellY(destRow), CELL_SIZE, colors[GREEN]);
}
// ==================== MAAZ: LEADERBOARD (highscores.txt) ====================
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
void saveLeaderboard() {
    ofstream fout("highscores.txt");
    if (!fout) {
        cout << "Error: Could not open highscores.txt for writing!" << endl;
        return;
    }

    for (int i = 0; i < highScoreCount; i++) {
        fout << highScores[i] << " " << highScoreNames[i] << "\n";
    }
    fout.close();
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
        saveLeaderboard();
        cout << "Leaderboard updated: " << name << " - " << newScore << endl;
    }
    return updated;
}
// ===================== MAAZ: LEADERBOARD END ====================

// Game start hone se pehle Top 5 Leaderboard, Taxi Color aur Player Name dikhata hai
void drawStartMenu() {
    DrawString(390, 680, "=== RUSH HOUR TAXI ===", colors[YELLOW]);
    DrawString(355, 635, "By Sohaib Qayyum & Maaz Khan", colors[WHITE]);

    if (showLeaderboard) {
        DrawString(375, 575, "=== TOP 5 LEADERBOARD ===", colors[GREEN]);
        if (highScoreCount == 0) {
            DrawString(360, 480, "No high scores yet!", colors[YELLOW]);
            DrawString(305, 435, "Play a game to set the first record.", colors[WHITE]);
        } else {
            for (int i = 0; i < highScoreCount; i++) {
                int yPos = 515 - i * 45;
                string rankName = Num2Str(i + 1) + ". " + highScoreNames[i];
                DrawString(330, yPos, rankName, colors[WHITE]);
                DrawString(640, yPos, Num2Str(highScores[i]), colors[YELLOW]);
            }
        }
        DrawString(345, 250, "Press B or L -> Back to Menu", colors[GREEN]);
        return;
    }

    if (menuStep == 0) {
        DrawString(345, 530, "STEP 1: Select Your Taxi Color", colors[GREEN]);
        DrawString(365, 480, "Press 1 -> YELLOW Taxi", colors[YELLOW]);
        DrawString(365, 440, "Press 2 -> RED Taxi", colors[RED]);
        DrawString(365, 400, "Press 3 -> RANDOM Taxi", colors[WHITE]);
        DrawString(335, 330, "Press L -> View Top 5 Leaderboard", colors[YELLOW]);
    } else {
        string chosen = isYellowTaxi ? "YELLOW" : "RED";
        DrawString(365, 540, "Selected Taxi: " + chosen, isYellowTaxi ? colors[YELLOW] : colors[RED]);
        DrawString(335, 480, "STEP 2: Type Your Name & Press ENTER", colors[GREEN]);
        DrawString(365, 430, "Player Name: " + playerName + "_", colors[YELLOW]);
        DrawString(335, 370, "(Backspace to edit | ESC to exit)", colors[WHITE]);
    }
}

// Right side panel (x = 820) par live Time, Score, Name aur Status dikhata hai
void drawHUD() {
    int mins = timeLeft / 60;
    int secs = timeLeft % 60;
    string secStr = (secs < 10) ? ("0" + Num2Str(secs)) : Num2Str(secs);

    DrawString(820, 800, "Time: " + Num2Str(mins) + ":" + secStr, colors[YELLOW]);
    DrawString(820, 760, "Score: " + Num2Str(score), colors[WHITE]);
    DrawString(820, 720, "Player: " + playerName, colors[WHITE]);

    if (hasPassenger) {
        DrawString(820, 680, "Status: Drop at GREEN", colors[GREEN]);
    } else {
        DrawString(820, 680, "Status: Pick RED", colors[YELLOW]);
    }
}
//updated by Maaz khan in week2 function drawGameOverScreen()
// 3 minutes khatam hone par Win (>= 100) ya Lose screen dikhata hai
void drawGameOverScreen() {
    if (score >= 100) {
        DrawString(380, 490, "CONGRATULATIONS! YOU WIN!", colors[GREEN]);
    } else {
        DrawString(410, 490, "TIME UP! YOU LOSE!", colors[RED]);
    }
    DrawString(410, 440, "Player: " + playerName, colors[YELLOW]);
    DrawString(410, 400, "Final Score: " + Num2Str(score) + " / 100", colors[WHITE]);
    if (madeTop5) {
        DrawString(355, 355, "NEW HIGH SCORE! Saved to Top 5!", colors[GREEN]);
    }
    DrawString(380, 310, "Press ESC to exit", colors[YELLOW]);
}
// ===================== MAAZ WEEK 2 HELPERS END =====================
//  GameDisplay
//// ==================== update the drawcar function (maaz-dev) ====================
void drawCar() {

    int pixelX = taxiCol * CELL_SIZE;
    int pixelY = (ROWS - 1 - taxiRow) * CELL_SIZE;
    DrawSquare(pixelX, pixelY, CELL_SIZE, colors[YELLOW]);

}
    // ===================== drawcar function END =====================
//  This function is called automatically every frame to draw
//  everything on screen.
//
//  ORDER MATTERS: things drawn later appear on top of things
//  drawn earlier (like layers of paper).
//
void GameDisplay() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);
// ==================== MAAZ WEEK-2 day-2 START MENU ====================
    if (gameState == 0) {
        drawStartMenu();
        glutSwapBuffers();
        return;
    }
    // ===================== MAAZ WEEK-2 day-2 START MENU END ================
    // ==================== MAAZ WEEK 2 GAME OVER ====================
    if (gameOver) {
        drawGameOverScreen();
        glutSwapBuffers();
        return;
    }
    // ===================== MAAZ WEEK 2 GAME OVER END ================

    drawBoard(board);   

    // ==================== MAAZ WEEK 2 DISPLAY ====================
    if (hasPassenger) {
        drawDestination(); 
    }
    // ===================== MAAZ WEEK 2 DISPLAY END ===============

    if (passengerActive) {
        drawPassenger();     
    }
    drawTaxi();           

    drawHUD();             
    // ===================== MAAZ WEEK 2 HUD END ===============

    glutSwapBuffers();     // once, at the very end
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
// non-printablekeys has been updated on day-3 and again updated on day-4 (maaz-dev)
void NonPrintableKeys(int key, int x, int y) {
   if (gameState != 1 || gameOver) return;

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

    // Move only if the new cell is a road inside the board.
    if (isRoad(newRow, newCol)) {
        taxiRow = newRow;
        taxiCol = newCol;
    }

    cout << "Taxi Position -> Row: " << taxiRow << ", Col: " << taxiCol << endl;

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
    // Press 'b' or 'B' to place a bomb (placeholder – add your logic here)
    if (key == 'b' || key == 'B') {
        cout << "Bomb placed at (" << carX << ", " << carY << ")" << endl;
    }
     // ==================== MAAZ WEEK 2: SPACEBAR PICKUP / DROP ====================
    if (key == ' ') {
        // Case 1: Taxi khali hai aur passenger road par hai -> Pickup check
        if (!hasPassenger && passengerActive) {
            int rowDiff = abs(taxiRow - passengerRow);
            int colDiff = abs(taxiCol - passengerCol);

            // Taxi passenger ke upar ho ya bilkul saath wale cell (1 step) par ho
            if (rowDiff + colDiff <= 1) {
                passengerActive = false;
                hasPassenger = true;
                spawnDestination();
                cout << "Passenger Picked Up! Destination -> Row: "
                     << destRow << ", Col: " << destCol << endl;
            } else {
                cout << "Too far from passenger to pick up!" << endl;
            }
        }
        // Case 2: Passenger taxi mein hai -> Green destination par Drop-off check
        else if (hasPassenger) {
            if (taxiRow == destRow && taxiCol == destCol) {
                hasPassenger = false;
                score += 10;
                cout << "Passenger Dropped Off! +10 Score | Total Score: " << score << endl;
                spawnPassenger();   // agla passenger road par spawn karo
            } else {
                cout << "Drive to the GREEN cell to drop off!" << endl;
            }
        }
    }
    // ===================== MAAZ WEEK 2 SPACEBAR END =====================
     
    glutPostRedisplay();    // redraw the screen after the key press
}


// ============================================================
//  Timer
//
//  Called automatically at a regular interval (every 100 ms
//  by default, which is about 10 times per second).
//
//  Use this function to:
//    - Move objects automatically
//    - Check for collisions
//    - Update the score
//    - Spawn enemies
//
//  Do NOT remove the glutTimerFunc call at the bottom –
//  it schedules the next Timer call.
// ============================================================
void Timer(int unused) {

    // Move the demo car back and forth automatically
    moveDemoCar();

    // ==================== MAAZ WEEK 2: 3-MINUTE TIMER ====================
   if (gameState == 1 && !gameOver) {
        timerTicks++;
        if (timerTicks >= 10) {       // 10 * 100ms = 1 second
            timerTicks = 0;
            if (timeLeft > 0) {
                timeLeft--;
            }
           if (timeLeft == 0) {
                gameOver = true;
                if (!leaderboardSaved) {
                    madeTop5 = updateLeaderboard(playerName, score);
                    leaderboardSaved = true;
                }
                cout << "Time Up! Final Score: " << score << endl;
            }
        }
    }
    // ===================== MAAZ WEEK 2 TIMER END =====================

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
    glutTimerFunc(100, Timer, 0);           // start the timer (fires every 100 ms)

    // Hand control to the library – it will call our functions as needed.
    // This line never returns.
    board = createBoard();
    fillBoard(board);
    if (allRoadsConnected()) {
        cout << "All roads connected" << endl;
    } else {
        cout << "WARNING: some roads are cut off" << endl;
    }
    
    for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
        cout << isRoad(r, c);
    }
    cout << endl;
    }
        board = createBoard();
    fillBoard(board);
    spawnPassenger();          // new: board must exist before this
    cout << isRoad(-1, 0) << isRoad(20, 5) << isRoad(5, 20) << isRoad(5, -1) << endl;
    glutMainLoop();
    return 0;

}
