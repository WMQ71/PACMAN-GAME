#include <iostream.h>
#include <conio.h>
#include <graphics.h>
#include <dos.h>
#include <stdlib.h>
#include <stdio.h>

#define MAZE_WIDTH 19
#define MAZE_HEIGHT 21
#define CELL_SIZE 20
#define PACMAN_SIZE 10
#define GHOST_SIZE 10

const int COLOR_BLACK = 0;
const int COLOR_BLUE = 1;
const int COLOR_GREEN = 2;
const int COLOR_CYAN = 3;
const int COLOR_RED = 4;
const int COLOR_MAGENTA = 5;
const int COLOR_BROWN = 6;
const int COLOR_LIGHTGRAY = 7;
const int COLOR_DARKGRAY = 8;
const int COLOR_LIGHTBLUE = 9;
const int COLOR_LIGHTGREEN = 10;
const int COLOR_LIGHTCYAN = 11;
const int COLOR_LIGHTRED = 12;
const int COLOR_LIGHTMAGENTA = 13;
const int COLOR_YELLOW = 14;
const int COLOR_WHITE = 15;

int maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,0,1},
    {1,0,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,0,1},
    {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,0,1},
    {1,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,1},
    {1,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,1},
    {1,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,1},
    {1,1,1,1,0,1,0,1,0,0,1,1,0,1,0,1,1,1,1},
    {1,0,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,0,1},
    {1,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1},
    {1,0,0,0,0,1,0,0,0,0,0,0,0,1,0,0,0,0,1},
    {1,1,1,1,0,1,0,1,1,1,1,1,0,1,0,1,1,1,1},
    {1,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,1},
    {1,0,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,0,1},
    {1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,0,0,1},
    {1,1,0,1,0,1,0,1,1,1,1,1,0,1,0,1,0,1,1},
    {1,0,0,0,0,1,0,0,0,1,0,0,0,1,0,0,0,0,1},
    {1,0,1,1,1,1,1,1,0,1,0,1,1,1,1,1,1,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

int score = 0;
int lives = 3;
int dots = 0;
int pacman_x = 9 * CELL_SIZE + CELL_SIZE/2;
int pacman_y = 16 * CELL_SIZE + CELL_SIZE/2;
int pacman_dir = 0; 
int mouth_open = 0;
int mouth_counter = 0;

int ghost_x[4], ghost_y[4], ghost_dir[4];
int ghost_active[4] = {1, 1, 1, 1};
int ghost_stuck_counter[4] = {0, 0, 0, 0};

int game_speed = 60;
int exit_game = 0;

int isWall(int x, int y) {
    int gridX = x / CELL_SIZE;
    int gridY = y / CELL_SIZE;
    
    if (gridX < 0 || gridX >= MAZE_WIDTH || gridY < 0 || gridY >= MAZE_HEIGHT)
        return 1;
    
    return (maze[gridY][gridX] == 1);
}

void redrawCell(int col, int row) {
    if (col < 0 || col >= MAZE_WIDTH || row < 0 || row >= MAZE_HEIGHT) return;
    
    int x = col * CELL_SIZE;
    int y = row * CELL_SIZE;
    int val = maze[row][col];
    
    if (val == 1) { 
        setfillstyle(SOLID_FILL, COLOR_BLUE);
        bar(x, y, x + CELL_SIZE, y + CELL_SIZE);
    } else if (val == 0) { 
        setfillstyle(SOLID_FILL, COLOR_BLACK);
        bar(x, y, x + CELL_SIZE, y + CELL_SIZE); 
        setfillstyle(SOLID_FILL, COLOR_YELLOW);
        fillellipse(x + CELL_SIZE/2, y + CELL_SIZE/2, 3, 3);
    } else { 
        setfillstyle(SOLID_FILL, COLOR_BLACK);
        bar(x, y, x + CELL_SIZE, y + CELL_SIZE);
    }
}

int canMoveInDirection(int ghost_index, int direction) {
    int test_x = ghost_x[ghost_index];
    int test_y = ghost_y[ghost_index];
    int step = 3;
    int tolerance = 6;
    
    switch (direction) {
        case 0: test_x += step; break;
        case 1: test_x -= step; break;
        case 2: test_y -= step; break;
        case 3: test_y += step; break;
    }
    
    if (!isWall(test_x - tolerance, test_y - tolerance) &&
        !isWall(test_x + tolerance, test_y - tolerance) &&
        !isWall(test_x - tolerance, test_y + tolerance) &&
        !isWall(test_x + tolerance, test_y + tolerance)) {
        return 1; 
    }
    
    return 0; 
}

void drawInitialMaze() {
    int row, col;
    
    for (row = 0; row < MAZE_HEIGHT; row++) {
        for (col = 0; col < MAZE_WIDTH; col++) {
            redrawCell(col, row);
        }
    }
}

void drawSidePanel() {
    int panel_x = MAZE_WIDTH * CELL_SIZE + 30; 
    int current_y = 50;

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    setcolor(COLOR_YELLOW);
    outtextxy(panel_x, current_y, "PAC-MAN");
    
    setcolor(COLOR_WHITE);
    line(panel_x, current_y + 35, getmaxx() - 20, current_y + 35);
    
    current_y += 60;
    
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    setcolor(COLOR_LIGHTCYAN);
    outtextxy(panel_x, current_y, "DEVELOPED BY :");
    
    current_y += 25;
    setcolor(COLOR_RED);
    outtextxy(panel_x, current_y, "ENG/ WATHEQ AL-MURISI");
    
    current_y += 20;
    setcolor(COLOR_CYAN);
    outtextxy(panel_x, current_y, "");
    
    current_y += 20;
    setcolor(COLOR_MAGENTA);
    outtextxy(panel_x, current_y, "");
    
    current_y += 20;
    setcolor(COLOR_GREEN);
    outtextxy(panel_x, current_y, "");
    
    current_y += 40;
    
    setcolor(COLOR_WHITE);
    outtextxy(panel_x, current_y, "Instructions:");
    current_y += 20;
    setcolor(COLOR_LIGHTGRAY);
    outtextxy(panel_x, current_y, "Eat all dots");
    current_y += 20;
    outtextxy(panel_x, current_y, "to win.");
    current_y += 30;
    outtextxy(panel_x, current_y, "Avoid ghosts!");
}

void drawPacman() {
    setcolor(COLOR_YELLOW);
    setfillstyle(SOLID_FILL, COLOR_YELLOW);
    
    int start_angle, end_angle;
    
    switch (pacman_dir) {
        case 0:
            start_angle = 45 - (mouth_open ? 30 : 0);
            end_angle = 315 + (mouth_open ? 30 : 0);
            break;
        case 1: 
            start_angle = 225 - (mouth_open ? 30 : 0);
            end_angle = 135 + (mouth_open ? 30 : 0);
            break;
        case 2: 
            start_angle = 135 - (mouth_open ? 30 : 0);
            end_angle = 405 + (mouth_open ? 30 : 0);
            break;
        case 3: 
            start_angle = 315 - (mouth_open ? 30 : 0);
            end_angle = 225 + (mouth_open ? 30 : 0);
            break;
        default:
            start_angle = 45;
            end_angle = 315;
    }
    
    pieslice(pacman_x, pacman_y, start_angle, end_angle, PACMAN_SIZE);
}

void drawGhosts() {
    for (int i = 0; i < 4; i++) {
        if (ghost_active[i]) {
            int ghost_color;
            if (i == 0) ghost_color = COLOR_RED;
            else if (i == 1) ghost_color = COLOR_CYAN;
            else if (i == 2) ghost_color = COLOR_MAGENTA;
            else ghost_color = COLOR_GREEN;
            
            setcolor(ghost_color);
            setfillstyle(SOLID_FILL, ghost_color);
            
            fillellipse(ghost_x[i], ghost_y[i], GHOST_SIZE, GHOST_SIZE);
            
            int points[12];
            points[0] = ghost_x[i] - GHOST_SIZE;
            points[1] = ghost_y[i];
            points[2] = ghost_x[i] - GHOST_SIZE/2;
            points[3] = ghost_y[i] + GHOST_SIZE;
            points[4] = ghost_x[i];
            points[5] = ghost_y[i];
            points[6] = ghost_x[i] + GHOST_SIZE/2;
            points[7] = ghost_y[i] + GHOST_SIZE;
            points[8] = ghost_x[i] + GHOST_SIZE;
            points[9] = ghost_y[i];
            points[10] = ghost_x[i] - GHOST_SIZE;
            points[11] = ghost_y[i];
            
            fillpoly(6, points);
        }
    }
}

void erasePacman() {
    int gx = pacman_x / CELL_SIZE;
    int gy = pacman_y / CELL_SIZE;
    
    for (int r = gy - 1; r <= gy + 1; r++) {
        for (int c = gx - 1; c <= gx + 1; c++) {
            redrawCell(c, r);
        }
    }
}

void eraseGhosts() {
    for (int i = 0; i < 4; i++) {
        if (!ghost_active[i]) continue;
        
        int gx = ghost_x[i] / CELL_SIZE;
        int gy = ghost_y[i] / CELL_SIZE;
        
        for (int r = gy - 1; r <= gy + 1; r++) {
            for (int c = gx - 1; c <= gx + 1; c++) {
                redrawCell(c, r);
            }
        }
    }
}

void movePacman() {
    int next_x = pacman_x;
    int next_y = pacman_y;
    int step = 5;
    int tolerance = 4;
    
    switch (pacman_dir) {
        case 0: next_x += step; break;
        case 1: next_x -= step; break;
        case 2: next_y -= step; break;
        case 3: next_y += step; break;
    }

    if (!isWall(next_x - PACMAN_SIZE + tolerance, next_y - PACMAN_SIZE + tolerance) &&
        !isWall(next_x + PACMAN_SIZE - tolerance, next_y - PACMAN_SIZE + tolerance) &&
        !isWall(next_x - PACMAN_SIZE + tolerance, next_y + PACMAN_SIZE - tolerance) &&
        !isWall(next_x + PACMAN_SIZE - tolerance, next_y + PACMAN_SIZE - tolerance)) {
        
        pacman_x = next_x;
        pacman_y = next_y;
    }

    int gx = pacman_x / CELL_SIZE;
    int gy = pacman_y / CELL_SIZE;
    
    if (gx >= 0 && gx < MAZE_WIDTH && gy >= 0 && gy < MAZE_HEIGHT) {
        if (maze[gy][gx] == 0) { 
            maze[gy][gx] = 2; 
            score += 10;
            dots--;
        }
    }
}

void moveGhosts() {
    for (int i = 0; i < 4; i++) {
        if (!ghost_active[i]) continue;
        
        int step = 3;
        int nx = ghost_x[i];
        int ny = ghost_y[i];
        
        ghost_stuck_counter[i]++;
        
        if (ghost_stuck_counter[i] > 30) {
            int new_dir;
            do {
                new_dir = rand() % 4;
            } while (!canMoveInDirection(i, new_dir));
            
            ghost_dir[i] = new_dir;
            ghost_stuck_counter[i] = 0;
        }
        
        if (rand() % 50 == 0) {
            int new_dir;
            do {
                new_dir = rand() % 4;
            } while (!canMoveInDirection(i, new_dir) || new_dir == ghost_dir[i]);
            
            ghost_dir[i] = new_dir;
        }
        
        switch (ghost_dir[i]) {
            case 0: nx += step; break;
            case 1: nx -= step; break;
            case 2: ny -= step; break;
            case 3: ny += step; break;
        }
        
        int ghost_tolerance = GHOST_SIZE - 2;
        if (!isWall(nx - ghost_tolerance, ny - ghost_tolerance) &&
            !isWall(nx + ghost_tolerance, ny - ghost_tolerance) &&
            !isWall(nx - ghost_tolerance, ny + ghost_tolerance) &&
            !isWall(nx + ghost_tolerance, ny + ghost_tolerance)) {
            
            if (ghost_x[i] != nx || ghost_y[i] != ny) {
                ghost_stuck_counter[i] = 0;
            }
            
            ghost_x[i] = nx;
            ghost_y[i] = ny;
        } else {
            ghost_stuck_counter[i] = 50;
            
            int possible_directions[4];
            int count = 0;
            
            for (int dir = 0; dir < 4; dir++) {
                if (canMoveInDirection(i, dir)) {
                    possible_directions[count++] = dir;
                }
            }
            
            if (count > 0) {
                ghost_dir[i] = possible_directions[rand() % count];
            }
        }
        
        long dx = (long)pacman_x - ghost_x[i];
        long dy = (long)pacman_y - ghost_y[i];
        long distance_sq = (dx * dx) + (dy * dy);
        long collision_range = (PACMAN_SIZE + GHOST_SIZE - 5);
        
        if (distance_sq < (collision_range * collision_range)) {
            lives--;
            
            pacman_x = 9 * CELL_SIZE + CELL_SIZE/2;
            pacman_y = 16 * CELL_SIZE + CELL_SIZE/2;
            pacman_dir = 0;
            
            ghost_x[0] = 8 * CELL_SIZE + CELL_SIZE/2;
            ghost_y[0] = 8 * CELL_SIZE + CELL_SIZE/2;
            ghost_x[1] = 10 * CELL_SIZE + CELL_SIZE/2;
            ghost_y[1] = 8 * CELL_SIZE + CELL_SIZE/2;
            ghost_x[2] = 8 * CELL_SIZE + CELL_SIZE/2;
            ghost_y[2] = 10 * CELL_SIZE + CELL_SIZE/2;
            ghost_x[3] = 10 * CELL_SIZE + CELL_SIZE/2;
            ghost_y[3] = 10 * CELL_SIZE + CELL_SIZE/2;
            
            for (int j = 0; j < 4; j++) {
                ghost_stuck_counter[j] = 0;
                ghost_dir[j] = rand() % 4;
            }
            
            setcolor(COLOR_RED);
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
            outtextxy(getmaxx()/2 - 100, getmaxy()/2, "OUCH! LIFE LOST");
            delay(1000);
            
            cleardevice();
            drawInitialMaze();
            drawSidePanel(); 
            drawPacman();
            drawGhosts();
        }
    }
}

void displayStatus() {
    char scoreStr[20], livesStr[20], speedStr[20];
    
    sprintf(scoreStr, "Score: %d", score);
    sprintf(livesStr, "Lives: %d", lives);
    sprintf(speedStr, "Speed: %d", game_speed);
    
    setcolor(COLOR_WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    
    outtextxy(10, MAZE_HEIGHT * CELL_SIZE + 20, scoreStr);
    outtextxy(200, MAZE_HEIGHT * CELL_SIZE + 20, livesStr);
    outtextxy(MAZE_WIDTH * CELL_SIZE - 150, MAZE_HEIGHT * CELL_SIZE + 20, speedStr);
    
    setcolor(COLOR_LIGHTGRAY);
    outtextxy(10, MAZE_HEIGHT * CELL_SIZE + 40, "Arrows:Move  Space:Pause  +/-:Speed  Esc:Exit  R:Restart");
}

int main() {
    pacman_x = 9 * CELL_SIZE + CELL_SIZE/2;
    pacman_y = 16 * CELL_SIZE + CELL_SIZE/2;
    
    ghost_x[0] = 8 * CELL_SIZE + CELL_SIZE/2;
    ghost_y[0] = 8 * CELL_SIZE + CELL_SIZE/2;
    ghost_dir[0] = rand() % 4;
    
    ghost_x[1] = 10 * CELL_SIZE + CELL_SIZE/2;
    ghost_y[1] = 8 * CELL_SIZE + CELL_SIZE/2;
    ghost_dir[1] = rand() % 4;
    
    ghost_x[2] = 8 * CELL_SIZE + CELL_SIZE/2;
    ghost_y[2] = 10 * CELL_SIZE + CELL_SIZE/2;
    ghost_dir[2] = rand() % 4;
    
    ghost_x[3] = 10 * CELL_SIZE + CELL_SIZE/2;
    ghost_y[3] = 10 * CELL_SIZE + CELL_SIZE/2;
    ghost_dir[3] = rand() % 4;
    
    clrscr();
    cout << "Pacman Game - Turbo C++ 3.0\n";
    cout << "Controls: Arrows to move, Q to Quit\n";
    cout << "Press any key to start...";
    getch();
    
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");
    
    if (graphresult() != grOk) {
        initgraph(&gd, &gm, "");
        if (graphresult() != grOk) {
            cout << "Graphics Error!";
            getch();
            return 1;
        }
    }
    
    cleardevice();
    drawInitialMaze();
    drawSidePanel(); 
    drawPacman();
    drawGhosts();
    displayStatus();

    while (lives > 0 && !exit_game) {
        
        if (kbhit()) {
            char key = getch();
            if (key == 0) {
                key = getch();
                switch (key) {
                    case 72: pacman_dir = 2; break;
                    case 80: pacman_dir = 3; break;
                    case 75: pacman_dir = 1; break;
                    case 77: pacman_dir = 0; break;
                }
            } else {
                if (key == 27 || key == 'q' || key == 'Q') exit_game = 1;
                else if (key == 'r' || key == 'R') {
                    score = 0;
                    lives = 3;
                    pacman_x = 9 * CELL_SIZE + CELL_SIZE/2;
                    pacman_y = 16 * CELL_SIZE + CELL_SIZE/2;
                    pacman_dir = 0;
                    
                    for (int i = 0; i < MAZE_HEIGHT; i++) {
                        for (int j = 0; j < MAZE_WIDTH; j++) {
                            if (maze[i][j] == 2) maze[i][j] = 0;
                        }
                    }
                    
                    cleardevice();
                    drawInitialMaze();
                    drawSidePanel(); 
                    drawPacman();
                    drawGhosts();
                    displayStatus();
                }
            }
        }
        
        erasePacman();
        eraseGhosts();
        
        movePacman();
        moveGhosts();
        
        drawPacman();
        drawGhosts();
        
        displayStatus();
        
        mouth_counter++;
        if (mouth_counter >= 5) {
            mouth_open = !mouth_open;
            mouth_counter = 0;
        }
        
        if (dots == 0) {
            setcolor(COLOR_YELLOW);
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
            outtextxy(getmaxx()/2 - 50, getmaxy()/2, "YOU WIN!");
            getch();
            break;
        }
        
        delay(game_speed);
    }
    
    cleardevice();
    setcolor(COLOR_WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(getmaxx()/2 - 100, getmaxy()/2 - 20, "GAME OVER");
    
    char finalScore[50];
    sprintf(finalScore, "Final Score: %d", score);
    outtextxy(getmaxx()/2 - 80, getmaxy()/2 + 20, finalScore);
    
    outtextxy(getmaxx()/2 - 150, getmaxy()/2 + 60, "Press any key to exit...");
    getch();
    
    closegraph();
    return 0;
}