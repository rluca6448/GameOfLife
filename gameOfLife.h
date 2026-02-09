#ifndef GAME_OF_LIFE_H
#define GAME_OF_LIFE_H

void printArray(int **arr, int rows, int cols);
void updateBoard(int **arr, int rows, int cols);
int survives(int **arr, int rows, int cols, int x, int y);
void freeArr(int **arr, int size);
void gameOLife(int **arr, int rows, int cols);

extern int isPaused;
extern int speed;
extern int printToConsole;

#endif