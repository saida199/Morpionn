#include <stdio.h>

char board[3][3];
char currentPlayer = 'X';

void initializeBoard() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = ' ';
}

void printBoard() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
        if (i < 2) printf("---|---|---\n");
    }
    printf("\n");
}

int isWinner() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == currentPlayer &&
            board[i][1] == currentPlayer &&
            board[i][2] == currentPlayer)
            return 1;
        if (board[0][i] == currentPlayer &&
            board[1][i] == currentPlayer &&
            board[2][i] == currentPlayer)
            return 1;
    }
    if (board[0][0] == currentPlayer &&
        board[1][1] == currentPlayer &&
        board[2][2] == currentPlayer)
        return 1;
    if (board[0][2] == currentPlayer &&
        board[1][1] == currentPlayer &&
        board[2][0] == currentPlayer)
        return 1;

    return 0;
}

int isDraw() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
                return 0;
    return 1;
}

void switchPlayer() {
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
}

void playGame() {
    int row, col;
    initializeBoard();

    while (1) {
        printBoard();
        printf("Joueur %c, entrez votre coup (ligne et colonne de 1 à 3) : ", currentPlayer);
        if (scanf("%d %d", &row, &col) != 2) {
            printf("Entrée invalide. Veuillez entrer deux nombres.\n");
            while (getchar() != '\n'); // vider le buffer
            continue;
        }

        row--; col--;

        if (row < 0 || row > 2 || col < 0 || col > 2) {
            printf("Coordonnées hors limites. Réessayez.\n");
            continue;
        }

        if (board[row][col] != ' ') {
            printf("Case déjà occupée. Réessayez.\n");
            continue;
        }

        board[row][col] = currentPlayer;

        if (isWinner()) {
            printBoard();
            printf("🎉 Le joueur %c a gagné !\n", currentPlayer);
            break;
        }

        if (isDraw()) {
            printBoard();
            printf("🤝 Match nul !\n");
            break;
        }

        switchPlayer();
    }
}

int main() {
    printf("=== Jeu du Morpion ===\n");
    playGame();
    return 0;
}