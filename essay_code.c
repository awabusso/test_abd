#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 7 // longueur du code (Hamming (7,4))
#define K 4 // longueur du message

// #define N 12
// #define K 6


// Matrice génératrice du code de Hamming (7,4)
int G[K][N] = {
    {1, 0, 0, 0, 1, 1, 0},
    {0, 1, 0, 0, 1, 0, 1},
    {0, 0, 1, 0, 0, 1, 1},
    {0, 0, 0, 1, 1, 1, 1}
};

// Matrice de contrôle pour décodage
int H[3][7] = {
    {1,0,1,0,1,0,1},
    {0,1,1,0,0,1,1},
    {0,0,0,1,1,1,1}
};

// XOR de deux vecteurs binaires
void xor_vec(int *a, int *b, int *res, int len) {
    for (int i = 0; i < len; i++)
        res[i] = a[i] ^ b[i];
}

// Multiplie un vecteur par une matrice binaire
void mul_vec_mat(int *vec, int mat[K][N], int *res) {
    for (int j = 0; j < N; j++) {
        res[j] = 0;
        for (int i = 0; i < K; i++) {
            res[j] ^= vec[i] & mat[i][j];
        }
        res[j] = res[j] & 1;
    }
}

// Ajoute une erreur de poids 1 (aléatoire)
void add_error(int *code, int *err) {
    int pos = rand() % N;
    for (int i = 0; i < N; i++) err[i] = 0;
    err[pos] = 1;
    xor_vec(code, err, code, N);
}

// Encodage du message
void encode(int *msg, int *code) {
    mul_vec_mat(msg, G, code);
}

// Décodage naïf: corrige une erreur de poids 1
void decode(int *recv, int *msg) {
    int syndrome[3] = {0};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < N; j++) {
            syndrome[i] ^= H[i][j] & recv[j];
        }
        syndrome[i] = syndrome[i] & 1;
    }
    int errpos = syndrome[0]*1 + syndrome[1]*2 + syndrome[2]*4;
    int corrected[N];
    memcpy(corrected, recv, N*sizeof(int));
    if (errpos != 0) corrected[errpos-1] ^= 1;
    // Extraction du message original
    for (int i = 0; i < K; i++)
        msg[i] = corrected[i];
}

void print_vec(int *vec, int len) {
    for (int i = 0; i < len; i++)
        printf("%d", vec[i]);
    printf("\n");
}

int main() {
    srand(time(NULL));
    int message[K] = {1,1,1,1};
    int codeword[N] = {0};
    int error[N] = {0};
    int received[N] = {0};
    int decoded[K] = {0};

    printf("Message:     "); print_vec(message, K);
    encode(message, codeword);
    printf("Codeword:    "); print_vec(codeword, N);

    // Ajout d'une erreur de poids 1
    memcpy(received, codeword, N*sizeof(int));
    add_error(received, error);

    printf("Error pos:   "); print_vec(error, N);
    printf("Received:    "); print_vec(received, N);

    decode(received, decoded);
    printf("Decoded msg: "); print_vec(decoded, K);

    return 0;
}