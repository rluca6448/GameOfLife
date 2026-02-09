#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "gameOfLife.h"

#define TRUE 1

#define LIFE_PROBABILITY 50

int isPaused = 1;
int speed = 1000;
int printToConsole = 0;

void gameOLife(int **arr, int rows, int cols)
{
    while (!isPaused)
    {
            usleep(speed * 1000);
            updateBoard(arr, rows, cols);
            if (printToConsole) {
                printArray(arr, rows, cols);
            }
    }

    freeArr(arr, rows);
}

void updateBoard(int **arr, int rows, int cols)
{
    int **aux = malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++)
    {
        aux[i] = calloc(cols, sizeof(int));
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            aux[i][j] = survives(arr, rows, cols, i, j);
        }
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            arr[i][j] = aux[i][j];
        }
        free(aux[i]);
    }
    free(aux);
}

int survives(int **arr, int rows, int cols, int x, int y)
{
    int count = 0;
    for (int i = -1; i < 2; i++)
        for (int j = -1; j < 2; j++)
            if (i + x >= 0 && j + y >= 0 && i + x < rows && j + y < cols && !(i == 0 && j == 0))
                count += arr[i + x][j + y];

    return (arr[x][y] && (count == 2 || count == 3)) || (!arr[x][y] && count == 3);
}

void printArray(int **arr, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%s ", arr[i][j] ? "#" : ".");
        }
        printf("\n");
    }
}

void freeArr(int **arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        free(arr[i]);
    }
    free(arr);
}