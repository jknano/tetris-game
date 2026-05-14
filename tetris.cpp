#include <raylib.h>
#include <iostream>

using namespace std;

enum Block {BarBlock, BoxBlock, TBlock, LBlock, JBlock, ZBlock, SBlock};
enum Orientation {Up, Right, Down, Left};

const int BOARD_WIDTH = 300;
const int BOARD_HEIGHT = 600;
const int ROWS = 20;
const int COLS = 10;
const int CELL_WIDTH = BOARD_WIDTH / COLS;
const int CELL_HEIGHT = BOARD_HEIGHT / ROWS;

const int INFO_AREA_WIDTH = 250;

const Color WINDOW_BG_COLOR = WHITE;
const Color GRID_LINE_COLOR = LIGHTGRAY;
const Color LOCKED_CELL_COLOR = DARKGRAY;

struct ActiveBlock {
    Block block;
    Orientation orientation;
    int x;
    int y;
    Color color;
};

int cellInfo[ROWS][COLS];
bool gameOver = false;

void init();
void initCells();

void spawnBlock(ActiveBlock &activeBlock);
int findMiddle(Block block, Orientation Orientation);

Block chooseRandomBlock();
Orientation chooseRandomOrientation();

void drawGrid();

void playGame(ActiveBlock &activeBlock);

void drawActiveBlock(ActiveBlock activeBlock);
void drawBarBlock(ActiveBlock activeBlock);
void drawBoxBlock(ActiveBlock activeBlock);
void drawTBlock(ActiveBlock activeBlock);
void drawLBlock(ActiveBlock activeBlock);
void drawJBlock(ActiveBlock activeBlock);
void drawZBlock(ActiveBlock activeBlock);
void drawSBlock(ActiveBlock activeBlock);

bool canBlockGoDown(ActiveBlock activeBlock);
bool canBarGoDown(ActiveBlock activeBlock);
bool canBoxGoDown(ActiveBlock activeBlock);
bool canTGoDown(ActiveBlock activeBlock);
bool canLGoDown(ActiveBlock activeBlock);
bool canJGoDown(ActiveBlock activeBlock);
bool canZGoDown(ActiveBlock activeBlock);
bool canSGoDown(ActiveBlock activeBlock);

void lockActiveBlock(ActiveBlock activeBlock);
void lockBarBlock(ActiveBlock activeBlock);
void lockBoxBlock(ActiveBlock activeBlock);
void lockTBlock(ActiveBlock activeBlock);
void lockLBlock(ActiveBlock activeBlock);
void lockJBlock(ActiveBlock activeBlock);
void lockZBlock(ActiveBlock activeBlock);
void lockSBlock(ActiveBlock activeBlock);
void drawLockedCells();

bool canBlockGoLeft(ActiveBlock activeBlock);
bool canBarGoLeft(ActiveBlock activeBlock);
bool canBoxGoLeft(ActiveBlock activeBlock);
bool canTGoLeft(ActiveBlock activeBlock);
bool canLGoLeft(ActiveBlock activeBlock);
bool canJGoLeft(ActiveBlock activeBlock);
bool canZGoLeft(ActiveBlock activeBlock);
bool canSGoLeft(ActiveBlock activeBlock);

bool canBlockGoRight(ActiveBlock activeBlock);
bool canBarGoRight(ActiveBlock activeBlock);
bool canBoxGoRight(ActiveBlock activeBlock);
bool canTGoRight(ActiveBlock activeBlock);
bool canLGoRight(ActiveBlock activeBlock);
bool canJGoRight(ActiveBlock activeBlock);
bool canZGoRight(ActiveBlock activeBlock);
bool canSGoRight(ActiveBlock activeBlock);

bool canBlockRotate(ActiveBlock activeBlock);
bool canBarRotate(ActiveBlock activeBlock);
bool canBoxRotate(ActiveBlock activeBlock);
bool canTRotate(ActiveBlock activeBlock);
bool canLRotate(ActiveBlock activeBlock);
bool canJRotate(ActiveBlock activeBlock);
bool canZRotate(ActiveBlock activeBlock);
bool canSRotate(ActiveBlock activeBlock);
void rotateBlock(ActiveBlock &activeBlock);

void clearFullRows();
bool isRowFull(int row);
void moveRowsDown(int startRow);
bool isGameOver();

int main(){
    init();
    initCells();
    ActiveBlock activeBlock;
    spawnBlock(activeBlock);
    while(!WindowShouldClose()){
        BeginDrawing();
            ClearBackground(WINDOW_BG_COLOR);
            drawGrid();
            playGame(activeBlock);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

void init(){
    InitWindow(BOARD_WIDTH + INFO_AREA_WIDTH, BOARD_HEIGHT, "TETRIS");
}

void initCells(){
    for(int row = 0; row < ROWS; row ++){
        for(int col = 0; col < COLS; col ++){
            cellInfo[row][col] = 0;
        }
    }
}

void spawnBlock(ActiveBlock &activeBlock){
    activeBlock.block = chooseRandomBlock();
    activeBlock.orientation = chooseRandomOrientation();
    activeBlock.x = findMiddle(activeBlock.block, activeBlock.orientation);
    activeBlock.y = 0;
    activeBlock.color = GetRandomValue(0,1) == 0 ? RED : MAGENTA;
}

int findMiddle(Block block, Orientation orientation){
    switch (block){
        case BarBlock:
            if(orientation == Up || orientation == Down){
                return COLS/2;
            }
            else{
                return (COLS/2) - 2 ;
            }
            break;
        case BoxBlock:
            return (COLS/2) - 1;
            break;
        case TBlock:
        case LBlock:
        case JBlock:
        case ZBlock:
        case SBlock:
                return (COLS/2) - 1;
            break;
    }
    return COLS/2;
}


Block chooseRandomBlock(){
    return Block(GetRandomValue(BarBlock,SBlock));
}

Orientation chooseRandomOrientation(){
    return Orientation(GetRandomValue(Up,Left));
}

void drawGrid(){
    int verticalLineStart = 0;
    int horizontalLineStart = 0;

    for(int row = 0; row <= ROWS; row ++){
        DrawLine(horizontalLineStart, row * CELL_HEIGHT, BOARD_WIDTH, row * CELL_HEIGHT, GRID_LINE_COLOR);
    }

    for(int col = 0; col <= COLS; col ++){
        DrawLine(col * CELL_WIDTH, verticalLineStart, col * CELL_WIDTH, BOARD_HEIGHT, GRID_LINE_COLOR);
    }
}

void playGame(ActiveBlock &activeBlock){
    drawActiveBlock(activeBlock);
    drawLockedCells();
    
    float gameSpeed = 0.2;
    static float fallDelay = 0;
    fallDelay += GetFrameTime();

    if (!gameOver) {
        if(fallDelay > gameSpeed){
            if(canBlockGoDown(activeBlock)){
                activeBlock.y++;       
                fallDelay = 0;
            }
            else {
                lockActiveBlock(activeBlock);
                clearFullRows();

                if(isGameOver()){
                    gameOver = true;
                }
                
                if (!gameOver) {
                    spawnBlock(activeBlock);
                }
            }
        }

        if(IsKeyPressed(KEY_LEFT)){
            if(canBlockGoLeft(activeBlock))
                activeBlock.x--;
        }

        if(IsKeyPressed(KEY_RIGHT)){
            if(canBlockGoRight(activeBlock))
                activeBlock.x++;
        }

        if(IsKeyPressed(KEY_UP)){
            if(canBlockRotate(activeBlock)){
                rotateBlock(activeBlock);
            }
        }

        if(IsKeyPressed(KEY_SPACE)){
            while(canBlockGoDown(activeBlock))
                activeBlock.y++; 
        }
    }
    else {
        DrawText("GAME OVER", BOARD_WIDTH / 2 - 123, BOARD_HEIGHT / 2 - 25, 40, RED);
        DrawText("Click 'R' to retry.", BOARD_WIDTH / 2 - 110, BOARD_HEIGHT / 2 + 13, 25, GREEN);

        if(IsKeyPressed(KEY_R)){
            gameOver = false;
            initCells();
            spawnBlock(activeBlock);
            fallDelay = 0;
        }
    }
}

void drawActiveBlock(ActiveBlock activeBlock){
    switch(activeBlock.block){
        case BarBlock: drawBarBlock(activeBlock); break;
        case BoxBlock: drawBoxBlock(activeBlock); break;
        case TBlock: drawTBlock(activeBlock); break;
        case LBlock: drawLBlock(activeBlock); break;
        case JBlock: drawJBlock(activeBlock); break;
        case ZBlock: drawZBlock(activeBlock); break;
        case SBlock: drawSBlock(activeBlock); break;
    }
}

void drawBarBlock(ActiveBlock activeBlock){
    int barCells = 4;

    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        for(int y = 0; y < barCells; y ++){
            DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else {
        for(int x = 0; x < barCells; x ++){
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
}

void drawBoxBlock(ActiveBlock activeBlock){
    for(int y = 0; y < 2; y ++){
        for(int x = 0; x < 2; x ++){
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
}

void drawTBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up){
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        for(int x = 0; x < 3; x ++){
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else if(activeBlock.orientation == Down){
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        for(int x = 0; x < 3; x ++){
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else if(activeBlock.orientation == Left){
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else {
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
}

void drawLBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        for(int x = 0; x < 3; x ++){
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else {
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
}

void drawJBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        for(int x = 0; x < 3; x ++){
            DrawRectangle((activeBlock.x + x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        }
    }
    else {
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
}

void drawZBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else {
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
}

void drawSBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 2) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
    else {
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x + 1) * CELL_WIDTH, (activeBlock.y + 1) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
        DrawRectangle((activeBlock.x) * CELL_WIDTH, (activeBlock.y + 2) * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, activeBlock.color);
    }
}

bool canBlockGoDown(ActiveBlock activeBlock){
    switch (activeBlock.block){
        case BarBlock: return canBarGoDown(activeBlock);
        case BoxBlock: return canBoxGoDown(activeBlock);
        case TBlock: return canTGoDown(activeBlock);
        case LBlock: return canLGoDown(activeBlock);
        case JBlock: return canJGoDown(activeBlock);
        case ZBlock: return canZGoDown(activeBlock);
        case SBlock: return canSGoDown(activeBlock);
    }
}

bool canBarGoDown(ActiveBlock activeBlock){
    int barCells = 4;
    if (activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.y + barCells >= ROWS) return false;
        if(cellInfo[activeBlock.y + barCells][activeBlock.x] == 1) return false;
    }
    else {
        if(activeBlock.y + 1 >= ROWS) return false;
        for(int x = 0; x < barCells; x ++){
            if(cellInfo[activeBlock.y + 1][activeBlock.x + x] == 1) return false;
        }
    }
    return true;
}

bool canBoxGoDown(ActiveBlock activeBlock){
    if(activeBlock.y + 2 >= ROWS) return false;
    for(int x = 0; x < 2; x ++){
        if(cellInfo[activeBlock.y + 2][activeBlock.x + x] == 1) return false;
    }
    return true;
}

bool canTGoDown(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.y + 2 >= ROWS) return false;
        for(int x = 0; x < 3; x ++){
            if(cellInfo[activeBlock.y + 2][activeBlock.x + x] == 1) return false;
        }
    }
    else {
        if(activeBlock.y + 3 >= ROWS) return false;
        if(cellInfo[activeBlock.y + 3][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 3][activeBlock.x + 1] == 1) return false;
    }
    return true;
}

bool canLGoDown(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.y + 2 >= ROWS) return false;
        for(int x = 0; x < 3; x ++){
            if(cellInfo[activeBlock.y + 2][activeBlock.x + x] == 1) return false;
        }
    }
    else {
        if(activeBlock.y + 3 >= ROWS) return false;
        if(cellInfo[activeBlock.y + 3][activeBlock.x] == 1) return false;
    }
    return true;
}

bool canJGoDown(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.y + 2 >= ROWS) return false;
        for(int x = 0; x < 3; x ++){
            if(cellInfo[activeBlock.y + 2][activeBlock.x + x] == 1) return false;
        }
    }
    else {
        if(activeBlock.y + 3 >= ROWS) return false;
        if(cellInfo[activeBlock.y + 3][activeBlock.x + 1] == 1) return false;
    }
    return true;
}

bool canZGoDown(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.y + 2 >= ROWS) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1) return false;
    }
    else {
        if(activeBlock.y + 3 >= ROWS) return false;
        if(cellInfo[activeBlock.y + 3][activeBlock.x + 1] == 1) return false;
    }
    return true;
}

bool canSGoDown(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.y + 2 >= ROWS) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x + 2] == 1) return false;
    }
    else {
        if(activeBlock.y + 3 >= ROWS) return false;
        if(cellInfo[activeBlock.y + 3][activeBlock.x] == 1) return false;
    }
    return true;
}

void lockActiveBlock(ActiveBlock activeBlock){
    switch (activeBlock.block){
        case BarBlock: lockBarBlock(activeBlock); break;
        case BoxBlock: lockBoxBlock(activeBlock); break;
        case TBlock: lockTBlock(activeBlock); break;
        case LBlock: lockLBlock(activeBlock); break;
        case JBlock: lockJBlock(activeBlock); break;
        case ZBlock: lockZBlock(activeBlock); break;
        case SBlock: lockSBlock(activeBlock); break;
    }
}

void lockBarBlock(ActiveBlock activeBlock){
    int barCells = 4;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        for(int y = 0; y < barCells; y++){
            cellInfo[activeBlock.y + y][activeBlock.x] = 1;
        }
    }
    else {
        for(int x = 0; x < barCells ; x++){
            cellInfo[activeBlock.y][activeBlock.x + x] = 1;
        }
    }
}

void lockBoxBlock(ActiveBlock activeBlock){
    for(int y = 0; y < 2; y++){
        for(int x = 0; x < 2; x++){
            cellInfo[activeBlock.y + y][activeBlock.x + x] = 1;
        }
    }
}

void lockTBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up){
        cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
        for(int x = 0; x < 3; x++){
            cellInfo[activeBlock.y + 1][activeBlock.x + x] = 1;
        }
    }
    else if(activeBlock.orientation == Down){
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
        for(int x = 0; x < 3; x++){
            cellInfo[activeBlock.y ][activeBlock.x + x] = 1;
        }
    }
    else if(activeBlock.orientation == Left){
        cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x ] = 1;
        cellInfo[activeBlock.y + 2][activeBlock.x + 1] = 1;
    }
    else {
        cellInfo[activeBlock.y][activeBlock.x] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 2][activeBlock.x] = 1;
    }
}

void lockLBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        cellInfo[activeBlock.y][activeBlock.x + 2] = 1;
        for(int x = 0; x < 3; x++){
            cellInfo[activeBlock.y + 1][activeBlock.x + x] = 1;
        }
    }
    else {
        cellInfo[activeBlock.y][activeBlock.x] = 1;
        cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
        cellInfo[activeBlock.y + 2][activeBlock.x] = 1;
    }
}

void lockJBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        cellInfo[activeBlock.y][activeBlock.x] = 1;
        for(int x = 0; x < 3; x++){
            cellInfo[activeBlock.y + 1][activeBlock.x + x] = 1;
        }
    }
    else {
        cellInfo[activeBlock.y][activeBlock.x] = 1;
        cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 2][activeBlock.x + 1] = 1;
    }
}

void lockZBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y][activeBlock.x + 2] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
    }
    else {
        cellInfo[activeBlock.y][activeBlock.x] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 2][activeBlock.x + 1] = 1;
    }
}

void lockSBlock(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        cellInfo[activeBlock.y][activeBlock.x] = 1;
        cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x + 2] = 1;
    }
    else {
        cellInfo[activeBlock.y][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x] = 1;
        cellInfo[activeBlock.y + 1][activeBlock.x + 1] = 1;
        cellInfo[activeBlock.y + 2][activeBlock.x] = 1;
    }
}

void drawLockedCells(){
    for(int row = 0; row < ROWS; row++){
        for( int col = 0; col < COLS; col++){
            if(cellInfo[row][col] == 1){
                DrawRectangle(col * CELL_WIDTH, row * CELL_HEIGHT, CELL_WIDTH, CELL_HEIGHT, LOCKED_CELL_COLOR);
            }
        }
    }
}

bool canBlockGoLeft(ActiveBlock activeBlock){
    switch(activeBlock.block){
        case BarBlock: return canBarGoLeft(activeBlock);
        case BoxBlock: return canBoxGoLeft(activeBlock);
        case TBlock: return canTGoLeft(activeBlock);
        case LBlock: return canLGoLeft(activeBlock);
        case JBlock: return canJGoLeft(activeBlock);
        case ZBlock: return canZGoLeft(activeBlock);
        case SBlock: return canSGoLeft(activeBlock);
    }
}

bool canBarGoLeft(ActiveBlock activeBlock){
    int barCells = 4;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x - 1 < 0) return false;
        for(int y = 0; y < barCells; y++){
            if(cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1) return false;
        }
    }
    else {
        if(activeBlock.x - 1 < 0) return false;
        if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
    }
    return true;
}

bool canBoxGoLeft(ActiveBlock activeBlock){
    if(activeBlock.x - 1 < 0) return false;
    for(int y = 0; y < 2; y++){
        if(cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1) return false;
    }
    return true;
}

bool canTGoLeft(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x - 1 < 0) return false;
        if(cellInfo[activeBlock.y][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
    }
    else {
        if(activeBlock.x - 1 < 0) return false;
        for(int y = 0; y < 3; y++){
            if(cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1) return false;
        }
    }
    return true;
}

bool canLGoLeft(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x - 1 < 0) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
    }
    else {
        if(activeBlock.x - 1 < 0) return false;
        for(int y = 0; y < 3; y++){
            if(cellInfo[activeBlock.y + y][activeBlock.x - 1] == 1) return false;
        }
    }
    return true;
}

bool canJGoLeft(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x - 1 < 0) return false;
        if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
    }
    else {
        if(activeBlock.x - 1 < 0) return false;
        if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
    }
    return true;
}

bool canZGoLeft(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x - 1 < 0) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
    }
    else {
        if(activeBlock.x - 1 < 0) return false;
        if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
    }
    return true;
}

bool canSGoLeft(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x - 1 < 0) return false;
        if(cellInfo[activeBlock.y][activeBlock.x - 1] == 1) return false;
    }
    else {
        if(activeBlock.x - 1 < 0) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x - 1] == 1) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x - 1] == 1) return false;
    }
    return true;
}

bool canBlockGoRight(ActiveBlock activeBlock){
    switch(activeBlock.block){
        case BarBlock: return canBarGoRight(activeBlock);
        case BoxBlock: return canBoxGoRight(activeBlock);
        case TBlock: return canTGoRight(activeBlock);
        case LBlock: return canLGoRight(activeBlock);
        case JBlock: return canJGoRight(activeBlock);
        case ZBlock: return canZGoRight(activeBlock);
        case SBlock: return canSGoRight(activeBlock);
    }
}

bool canBarGoRight(ActiveBlock activeBlock){
    int barCells = 4;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 1 >= COLS) return false;
        for(int y = 0; y < barCells; y++){
            if(cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1) return false;
        }
    }
    else {
        if(activeBlock.x + barCells >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + barCells] == 1) return false;
    }
    return true;
}

bool canBoxGoRight(ActiveBlock activeBlock){
    if(activeBlock.x + 2 >= COLS) return false;
    for(int y = 0; y < 2; y++){
        if(cellInfo[activeBlock.y + y][activeBlock.x + 2] == 1) return false;
    }
    return true;
}

bool canTGoRight(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 3 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 3] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 3] == 1) return false;
    }
    else {
        if(activeBlock.x + 2 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x + 2] == 1) return false;
    }
    return true;
}

bool canLGoRight(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 3 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 3] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 3] == 1) return false;
    }
    else {
        if(activeBlock.x + 2 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
    }
    return true;
}

bool canJGoRight(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 3 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 3] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 3] == 1) return false;
    }
    else {
        if(activeBlock.x + 2 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x + 2] == 1) return false;
    }
    return true;
}

bool canZGoRight(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 3 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 3] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
    }
    else {
        if(activeBlock.x + 2 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x + 2] == 1) return false;
    }
    return true;
}

bool canSGoRight(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 3 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 3] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 3] == 1) return false;
    }
    else {
        if(activeBlock.x + 2 >= COLS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
    }
    return true;
}

bool canBlockRotate(ActiveBlock activeBlock){
    switch(activeBlock.block){
        case BarBlock: return canBarRotate(activeBlock);
        case BoxBlock: return canBoxRotate(activeBlock);
        case TBlock: return canTRotate(activeBlock);
        case LBlock: return canLRotate(activeBlock);
        case JBlock: return canJRotate(activeBlock);
        case ZBlock: return canZRotate(activeBlock);
        case SBlock: return canSRotate(activeBlock);
    }
}

bool canBarRotate(ActiveBlock activeBlock){
    int barCells = 4;
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if((activeBlock.x -1) < 0) return false;
        if((activeBlock.x-1) + barCells >= COLS) return false;
        for(int x = -1; x < barCells -1; x++){
            if(cellInfo[activeBlock.y][activeBlock.x + x] == 1) return false;
        }
    }
    else {
        if(activeBlock.y + barCells >= ROWS) return false;
        for(int y = 0; y < barCells; y++){
            if(cellInfo[activeBlock.y + y][activeBlock.x + 1] == 1) return false;
        }
    }
    return true;
}

bool canBoxRotate(ActiveBlock activeBlock){
    return true;
}

bool canTRotate(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 2 >= COLS) return false;
        if(activeBlock.y + 3 >= ROWS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1) return false;
    }
    else {
        if(activeBlock.x + 3 >= COLS) return false;
        if(activeBlock.y + 2 >= ROWS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
    }
    return true;
}

bool canLRotate(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 2 >= COLS) return false;
        if(activeBlock.y + 3 >= ROWS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1) return false;
    }
    else {
        if(activeBlock.x + 3 >= COLS) return false;
        if(activeBlock.y + 2 >= ROWS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 3] == 1) return false;
    }
    return true;
}

bool canJRotate(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 2 >= COLS) return false;
        if(activeBlock.y + 3 >= ROWS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x] == 1) return false;
    }
    else {
        if(activeBlock.x + 3 >= COLS) return false;
        if(activeBlock.y + 2 >= ROWS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1) return false;
    }
    return true;
}

bool canZRotate(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 2 >= COLS) return false;
        if(activeBlock.y + 3 >= ROWS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x + 1] == 1) return false;
    }
    else {
        if(activeBlock.x + 3 >= COLS) return false;
        if(activeBlock.y + 2 >= ROWS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1) return false;
    }
    return true;
}

bool canSRotate(ActiveBlock activeBlock){
    if(activeBlock.orientation == Up || activeBlock.orientation == Down){
        if(activeBlock.x + 2 >= COLS) return false;
        if(activeBlock.y + 3 >= ROWS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y + 2][activeBlock.x] == 1) return false;
    }
    else {
        if(activeBlock.x + 3 >= COLS) return false;
        if(activeBlock.y + 2 >= ROWS) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y][activeBlock.x + 2] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 1] == 1) return false;
        if(cellInfo[activeBlock.y + 1][activeBlock.x + 2] == 1) return false;
    }
    return true;
}

void rotateBlock(ActiveBlock &activeBlock){
    switch(activeBlock.block){
        case BarBlock:
            switch(activeBlock.orientation){
                case Up:
                case Down:
                    activeBlock.x--;
                    activeBlock.orientation = Right;
                    break;
                case Right:
                case Left:
                    activeBlock.x++;
                    activeBlock.y--;
                    activeBlock.orientation = Up;
                    break;
            }
            break;
        case BoxBlock:
            activeBlock.orientation = Orientation((activeBlock.orientation + 1) % 4);
            break;
        case TBlock:
        case LBlock:
        case JBlock:
        case ZBlock:
        case SBlock:
            activeBlock.orientation = Orientation((activeBlock.orientation + 1) % 4);
            break;
    }
}

void clearFullRows(){
    for(int row = ROWS - 1; row >= 0; row--){
        if(isRowFull(row)){
            moveRowsDown(row);
            row++;
        }
    }
}

bool isRowFull(int row){
    for(int col = 0; col < COLS; col++){
        if(cellInfo[row][col] == 0){
            return false;
        }
    }
    return true;
}

void moveRowsDown(int startRow){
    for(int row = startRow; row > 0; row--){
        for(int col = 0; col < COLS; col++){
            cellInfo[row][col] = cellInfo[row - 1][col];
        }
    }

    for(int col = 0; col < COLS; col++){
        cellInfo[0][col] = 0;
    }
}

bool isGameOver(){
    for(int col = 0; col < COLS; col++){
        if(cellInfo[0][col] == 1){
            return true;
        }
    }
    return false;
}