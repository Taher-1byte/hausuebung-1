#include "matrix.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
//1a) Matrix erzeugen
matrix_t createMatrix_uninit(unsigned int rows, unsigned int cols){
    matrix_t t={rows, cols, NULL};
    size_t count = (size_t)rows * (size_t)cols;
    t.data = NULL;
    // Prüfen, ob die Speichergröße überläuft
    if (cols != 0 && count / cols != rows) {
        t.data = NULL;
        return t;
    }
    if (count > SIZE_MAX / sizeof(double)) {
        t.data = NULL;
        return t;
    }
    if (count == 0) {
        t.data = NULL;
        return t;
    }

    t.data = malloc(count * sizeof(double));

    return t;
}
//1b) Matrix erzeugen und Initialisieren mit vordefinierter Matrix
matrix_t createMatrix_init(unsigned int rows, unsigned int cols,double* initdata){
    matrix_t t = createMatrix_uninit(rows, cols);

    size_t count = (size_t)rows * (size_t)cols;

    if (t.data == NULL || initdata == NULL) {
        free(t.data);
        t.data = NULL;
        return t;
    }

    for (size_t i = 0; i < count; i++) {
        t.data[i] = initdata[i];
    }

    return t;
}
//1c) Null-Matrix
matrix_t zerosMatrix(unsigned int rows, unsigned int cols){
    matrix_t t = createMatrix_uninit(rows, cols);

    if (t.data == NULL) {
        return t;
    }

    size_t count = (size_t)rows * (size_t)cols;

    for (size_t i = 0; i < count; i++) {
        t.data[i] = 0.0;
    }

    return t;
}
//1d) Einheitsmatrix
matrix_t identityMatrix(unsigned int n){
    matrix_t t = zerosMatrix(n, n);

    if (t.data == NULL) {
        return t;
    }

    for (unsigned int i = 0; i < n; i++) {
        t.data[(size_t)i * n + i] = 1.0;
    }

    return t;
}
//1e) Lesen eines Matrixelements
double getMatrixElement(const matrix_t* a, unsigned int i, unsigned int j){
    if (a == NULL || a->data == NULL ||
        i >= a->rows || j >= a->cols) {
        return 0.0;
    }

    return a->data[(size_t)i * a->cols + j];
}
//1f) Ändern eines Matrixelements
void setMatrixElement(matrix_t* a,unsigned int i,unsigned int j,double value) {
    if (a == NULL || a->data == NULL ||
        i >= a->rows || j >= a->cols) {
        return;
    }
a->data[(size_t)i * a->cols + j] = value;
}
//1g) Speicher freigeben
void freeMatrix(matrix_t* a){
    if (a == NULL) {
        return;
    }

    free(a->data);
    a->data = NULL;
}
//1h) Matrix anzeigen
void printMatrix(const matrix_t* a){
    if (a == NULL || a->data == NULL) {
        printf("Matrix is empty or invalid.\n");
        return;
    }

    for (unsigned int i = 0; i < a->rows; i++) {

        for (unsigned int j = 0; j < a->cols; j++) {

            printf("%8.2f ", getMatrixElement(a, i, j));

        }

        printf("\n");
    }
}
//2a) Additition
matrix_t addMatrix(const matrix_t* a, const matrix_t* b){
    if (a->rows != b->rows || a->cols != b->cols) {
        matrix_t empty = {0, 0, NULL};
        return empty; // leere Matrix zurückgeben, wenn die Dimensionen nicht übereinstimmen
    }
    matrix_t result = createMatrix_uninit(a->rows, a->cols);
    if (result.data == NULL) {
        return result; // leere Matrix zurückgeben, wenn die Speicherzuweisung fehlschlägt
    }
    for (unsigned int i = 0; i < a->rows; i++) {
        for (unsigned int j = 0; j < a->cols; j++) {
            double sum = getMatrixElement(a, i, j) + getMatrixElement(b, i, j);
            setMatrixElement(&result, i, j, sum);
        }
    }
    return result;
}
//2b) Skalierung
matrix_t scaleMatrix(const matrix_t* a, double factor){
    matrix_t result = createMatrix_uninit(a->rows, a->cols);
    if (result.data == NULL) {
        return result; // leere Matrix zurückgeben, wenn die Speicherzuweisung fehlschlägt
    }
    for (unsigned int i = 0; i < a->rows; i++) {
        for (unsigned int j = 0; j < a->cols; j++) {
            double scaledValue = getMatrixElement(a, i, j) * factor;
            setMatrixElement(&result, i, j, scaledValue);
        }
    }
    return result;
}
//2c) Subtraktion
matrix_t subtractMatrix(const matrix_t* a, const matrix_t* b){
    if (a->rows != b->rows || a->cols != b->cols) {
        matrix_t empty = {0, 0, NULL};
        return empty; // leere Matrix zurückgeben, wenn die Dimensionen nicht übereinstimmen
    }
    matrix_t result = createMatrix_uninit(a->rows, a->cols);
    if (result.data == NULL) {
        return result; // leere Matrix zurückgeben, wenn die Speicherzuweisung fehlschlägt
    }
    for (unsigned int i = 0; i < a->rows; i++) {
        for (unsigned int j = 0; j < a->cols; j++) {
            double diff = getMatrixElement(a, i, j) - getMatrixElement(b, i, j);
            setMatrixElement(&result, i, j, diff);
        }
    }
    return result;
}
//2d) Transponieren
matrix_t transposeMatrix(const matrix_t* a){
    matrix_t result = createMatrix_uninit(a->cols, a->rows);
    if (result.data == NULL) {
        return result; // leere Matrix zurückgeben, wenn die Speicherzuweisung fehlschlägt
    }
    for (unsigned int i = 0; i < a->rows; i++) {
        for (unsigned int j = 0; j < a->cols; j++) {
            double value = getMatrixElement(a, i, j);
            setMatrixElement(&result, j, i, value);
        }
    }
    return result;
}
//3a) Multiplikation
matrix_t multiplyMatrix(const matrix_t* a, const matrix_t* b){
    if (a->cols != b->rows) {
        matrix_t empty = {0, 0, NULL};
        return empty; // geht nicht, da die Spalten von a nicht mit den Zeilen von b übereinstimmen .
    }
    matrix_t result = createMatrix_uninit(a->rows, b->cols); // neue Matrix erstellen
    if (result.data == NULL) {
        return result; 
    }
    for (unsigned int i = 0; i < a->rows; i++) {
        for (unsigned int j = 0; j < b->cols; j++) {
            double sum = 0.0;
            for (unsigned int k = 0; k < a->cols; k++) {
                sum += getMatrixElement(a, i, k) * getMatrixElement(b, k, j);
            }
            setMatrixElement(&result, i, j, sum);
        }
    }
    return result;
}
//3b) Determinante
double determinantMatrix(const matrix_t* a){
    if (a->rows != a->cols) {// quadratische Matrix
        return 0.0; 
    }
    if (a->rows == 1) {
        return getMatrixElement(a, 0, 0);
    }
    if (a->rows == 2) {
        return getMatrixElement(a, 0, 0) * getMatrixElement(a, 1, 1) - getMatrixElement(a, 0, 1) * getMatrixElement(a, 1, 0);
    }
    double det = 0.0;
    for (unsigned int j = 0; j < a->cols; j++) {
        matrix_t submatrix = createMatrix_uninit(a->rows - 1, a->cols - 1);
        if (submatrix.data == NULL) {
            return 0.0; 
        }
        for (unsigned int i = 1; i < a->rows; i++) {
            unsigned int subcol = 0;
            for (unsigned int k = 0; k < a->cols; k++) {
                if (k == j) continue;
                setMatrixElement(&submatrix, i - 1, subcol++, getMatrixElement(a, i, k));
            }
        }
        double subdet = determinantMatrix(&submatrix);
        freeMatrix(&submatrix);
        det += ((j % 2 == 0) ? 1 : -1) * getMatrixElement(a, 0, j) * subdet;
    }
    return det;
}
//3c) Adjunkte
matrix_t adjugateMatrix(const matrix_t* a){
    if (a->rows != a->cols) {
        matrix_t empty = {0, 0, NULL};
        return empty; // nicht quadratische Matrix, daher keine Adjunkte
    }
    if (a->rows == 1) {
        matrix_t result = createMatrix_uninit(1, 1);
        if (result.data != NULL) {
            result.data[0] = 1.0;
        }
        return result;
    }
    matrix_t result = createMatrix_uninit(a->rows, a->cols);
    if (result.data == NULL) {
        return result; // rückgabe einer leeren Matrix, wenn die Speicherzuweisung fehlschlägt
    }
    for (unsigned int i = 0; i < a->rows; i++) {
        for (unsigned int j = 0; j < a->cols; j++) {
            matrix_t submatrix = createMatrix_uninit(a->rows - 1, a->cols - 1);
            if (submatrix.data == NULL) {
                freeMatrix(&result);
                return result; 
            }
            unsigned int subrow = 0;
            for (unsigned int k = 0; k < a->rows; k++) {
                if (k == i) continue;
                unsigned int subcol = 0;
                for (unsigned int l = 0; l < a->cols; l++) {
                    if (l == j) continue;
                    setMatrixElement(&submatrix, subrow, subcol++, getMatrixElement(a, k, l));
                }
                subrow++;
            }
            double subdet = determinantMatrix(&submatrix);
            freeMatrix(&submatrix);
            setMatrixElement(&result, j, i, ((i + j) % 2 == 0 ? 1 : -1) * subdet); 
        }
    }
    return result;
}
//3d) Inverse
matrix_t inverseMatrix(const matrix_t* a){
    double det = determinantMatrix(a);
    if (fabs(det) < 1e-10) {
        matrix_t empty = {0, 0, NULL};
        return empty; // unterminiert, da die Determinante nahe null ist, was bedeutet, dass die Matrix nicht invertierbar ist
    }
    matrix_t adj = adjugateMatrix(a);
    if (adj.data == NULL) {
        return adj; // fehler bei der Berechnung der Adjunkte, daher Rückgabe einer leeren Matrix
    }
    matrix_t result = scaleMatrix(&adj, 1.0 / det);
    freeMatrix(&adj);
    return result;
}