#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define ROWS 3
#define COLS 3

char PLAYER, COMPUTER;

char **alloc_arr(int rows, int cols){
    char **arr = malloc(rows * sizeof(*arr));
    for(int i=0; i<rows; i++){
        *(arr+i) = malloc(cols * sizeof(**arr));
    }
    for(int i=0; i<rows; i++){
        for(int j=0; j<cols; j++){
            arr[i][j] = ' ';
        }
    }
    return arr;
}

typedef struct Node{
    char **board;
    char player;
    int depth;
    int score;
    struct Node **children;
    int child_count;
} node;

char swapPlayer(char player){
    if(player=='X') return 'O';
    if(player=='O') return 'X';
}

void displayGrid(char ***grid){
    printf("\n");
    for(int i=0; i<ROWS; i++){
        for(int j=0; j<COLS; j++){
            if((*grid)[i][j] == ' ') printf("|   ");
            else printf("| %c ", (*grid)[i][j]);
            if(j==2) printf("|");
        }
        printf("\n");
    }
    printf("\n");
}

void fillGrid(char ***grid, int input, char choice){
    int row = (input-1)/3;
    int col = (input-1)%3;
    if((*grid)[row][col]!=' '){
        printf("This cell is already occupied! Choose another cell.\n");
        return;
    }
    (*grid)[row][col] = choice;
}

void askInput(int *input){
    scanf(" %d", &(*input));
    if(*input>9 || *input<1){
        printf("Invalid input. Please select a number from 1 to 9 to play!\n");
        scanf(" %d", &(*input));
    }
}

int totalEmpty(char **grid){
    int count=0;
    for(int i=0; i<ROWS; i++){
        for(int j=0; j<COLS; j++){
            if(grid[i][j]==' ') count++;
        }
    }
    return count;
}

int *findEmpty(char **grid){
    int count = totalEmpty(grid);
    int *empty = malloc(count*sizeof(int));
    if(empty==NULL && count>0) return NULL;
    int index=0;
    for(int i=0; i<ROWS; i++){
        for(int j=0; j<COLS; j++){
            if(grid[i][j]==' '){
                empty[index]=3*i+j+1;
                index++;
            }
        }
    }
    return empty;
}

int isWin(char **grid, char currentPlayer){
    for(int i=0; i<ROWS; i++){if(grid[i][0] == grid[i][1] && grid[i][1] == grid[i][2] && grid[i][0] == currentPlayer) return 1;}
    for(int j=0; j<COLS; j++){if(grid[0][j] == grid[2][j] && grid[1][j] == grid[2][j] && grid[0][j] == currentPlayer) return 1;}
    if(grid[0][0] == grid[1][1] && grid[1][1] == grid[2][2] && grid[0][0] == currentPlayer) return 1;
    if(grid[0][2] == grid[1][1] && grid[1][1] == grid[2][0] && grid[2][0] == currentPlayer) return 1;
    return 0;
}
int isDraw(char **grid){
    for(int i=0; i<ROWS; i++){
        for(int j=0; j<COLS; j++){
            if(grid[i][j] == ' ') return 0;
        }
    }
    return 1;
}

char **copyBoard(char **board){
    char **copy=alloc_arr(ROWS, COLS);
    for(int i=0; i<ROWS; i++){
        for(int j=0; j<COLS; j++){
            copy[i][j]=board[i][j];
        }
    }
    return copy;
}

node *createNode(char **simulatedgrid, char currentPlayer, int depth){
    node *parent = malloc(sizeof(node));
    if (parent==NULL) return NULL;
    parent->board = copyBoard(simulatedgrid);
    parent->player = currentPlayer;
    parent->depth = depth;
    parent->score = 0;
    parent->child_count = 0;
    parent->children = NULL;
    return parent;
}

void minimax(node *parent, char currentPlayer, int depth){
    if(parent==NULL) return;
    if(isWin(parent->board, COMPUTER)){parent->score=10-depth; return;}
    if(isWin(parent->board, PLAYER)){parent->score=depth-10; return;}
    if(isDraw(parent->board)){parent->score=0; return;}
    parent->child_count = totalEmpty(parent->board);
    parent->children = malloc(parent->child_count * sizeof(node *));
    int *empty=findEmpty(parent->board);
    for(int i=0; i<parent->child_count; i++){
        parent->children[i] = createNode(parent->board, swapPlayer(currentPlayer), depth+1);
        if(parent->children[i]==NULL) return;
        fillGrid(&parent->children[i]->board, empty[i], currentPlayer);
        minimax(parent->children[i], parent->children[i]->player, depth+1);
    }
    if(currentPlayer==COMPUTER){
        parent->score=INT_MIN;
        for(int i=0; i<parent->child_count; i++){
            if(parent->children[i]->score>parent->score){
                parent->score=parent->children[i]->score;
            }
        }
    } else{
        parent->score=INT_MAX;
        for(int i=0; i<parent->child_count; i++){
            if(parent->children[i]->score<parent->score){
                parent->score=parent->children[i]->score;
            }
        }
    }
    free(empty);
}

int findBestMove(node *root){
    if(root==NULL) return -1;
    int *empty = findEmpty(root->board);
    int bestScore = INT_MIN;
    int bestMove = -1;
    for(int i=0; i<root->child_count; i++){
        if(root->children[i]->score>bestScore){
            bestScore = root->children[i]->score;
            bestMove = empty[i];
        }
    }
    free(empty);
    return bestMove;
}

void play(char ***grid, int **inputs){
    int bound = (PLAYER=='X')?5:4;
    if (PLAYER == 'O') {
        node *root = createNode(*grid, COMPUTER, 0);
        minimax(root, COMPUTER, 0);
        int bestMove = findBestMove(root);
        if (bestMove != -1)
            fillGrid(grid, bestMove, COMPUTER);
        displayGrid(grid);
    }
    for (int i = 0; i < bound; i++) {
        askInput(&((*inputs)[i]));
        fillGrid(grid, (*inputs)[i], PLAYER);
        if (isDraw(*grid)) {
            displayGrid(grid);
            printf("Draw!\n");
            break;
        }
        node *root = createNode(*grid, COMPUTER, 0);
        minimax(root, COMPUTER, 0);
        int bestMove = findBestMove(root);
        if (bestMove != -1)
            fillGrid(grid, bestMove, COMPUTER);
        if (isWin(*grid, COMPUTER)) {
            displayGrid(grid);
            printf("Computer won!\n");
            break;
        }
        if (isDraw(*grid)) {
            displayGrid(grid);
            printf("Draw!\n");
            break;
        }
        displayGrid(grid);
    }
}

int main(void) {
    char **grid = alloc_arr(ROWS, COLS);
    int *user_inputs = malloc(5 * sizeof(int));
    printf("----------WELCOME TO TIC-TAC-TOE----------\n\n");
    printf("To start the game, enter either X or O (X moves first, choose O if you want computer to play first):\n");
    char player_choice;
    scanf(" %c", &player_choice);
    while(player_choice != 'X' && player_choice != 'O' && player_choice != 'x' && player_choice != 'o'){
        printf("\nInvalid choice!\n");
        printf("Choose either X or O to play\n");
        scanf(" %c", &player_choice);
    }
    if(player_choice == 'X' || player_choice == 'x'){
        COMPUTER = 'O';
        PLAYER = 'X';
    } else {
        COMPUTER = 'X';
        PLAYER = 'O';
    }
    printf("\n");
    for(int i=0; i<ROWS; i++){
        for(int j=0; j<COLS; j++){
            printf("| %d ", 3*i+j+1);
            if(j==2) printf("|");
        }
        printf("\n-------------\n");
    }
    printf("Now choose a number from the board to play:\n");
    play(&grid, &user_inputs);
    return 0;
}