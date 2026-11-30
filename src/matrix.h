#ifndef HAUSUEBUNG1_MATRIX_H
#define HAUSUEBUNG1_MATRIX_H

#include "allocledger_use.h"
#include "stdbool.h"
#include "matrix.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef struct matrix_ {
    unsigned int rows;
    unsigned int cols;
    double* data;
} matrix_t;
//1a) Matrix erzeugen
matrix_t createMatrix_uninit(unsigned int rows, unsigned int cols){
    matrix_t matrix;

    matrix.rows = rows;
    matrix.cols = cols;

    size_t count = (size_t)rows * (size_t)cols;

    // Prüfen, ob die Speichergröße überläuft
    if (cols != 0 && count / cols != rows) {
        matrix.data = NULL;
        return matrix;
    }

    if (count > SIZE_MAX / sizeof(double)) {
        matrix.data = NULL;
        return matrix;
    }

    if (count == 0) {
        matrix.data = NULL;
        return matrix;
    }

    matrix.data = malloc(count * sizeof(double));

    return matrix;
}
matrix_t createMatrix_init(unsigned int rows, unsigned int cols, double* initdata){
    matrix_t t = createMatrix_uninit(rows, cols);
    if (t.data == NULL) {
        return t;
    }
    memcpy(t.data, initdata, rows * cols * sizeof(double));
    return t;
}
matrix_t zerosMatrix(unsigned int rows, unsigned int cols){
    matrix_t t = createMatrix_uninit(rows, cols);
    if (t.data == NULL) {
        return t;
    }
    memset(t.data, 0, rows * cols * sizeof(double));
    return t;
}
matrix_t identityMatrix(unsigned int n){
    matrix_t t = createMatrix_uninit(n, n);
    if (t.data == NULL) {
        return t;
    }
    memset(t.data, 0, n * n * sizeof(double));
    for (unsigned int i = 0; i < n; i++) {
        t.data[i * n + i] = 1.0;
    }
    return t;
}
double getMatrixElement(const matrix_t* a, unsigned int i, unsigned int j){
    if (i >= a->rows || j >= a->cols) {
        return 0.0; // Out of bounds, return 0 or handle error
    }
    return a->data[i * a->cols + j];
}
void setMatrixElement(matrix_t* a, unsigned int i, unsigned int j, double value){
    if (i >= a->rows || j >= a->cols) {
        return; // Out of bounds, do nothing or handle error
    }
    a->data[i * a->cols + j] = value;
}
void freeMatrix(matrix_t* a){
    if (a->data != NULL) {
        free(a->data);
        a->data = NULL;
    }
    a->rows = 0;
    a->cols = 0;
}
void printMatrix(const matrix_t* a){
    for (unsigned int i = 0; i < a->rows; i++) {
        for (unsigned int j = 0; j < a->cols; j++) {
            printf("%f ", getMatrixElement(a, i, j));
        }
        printf("\n");
    }
}

matrix_t addMatrix(const matrix_t* a, const matrix_t* b){
    if (a->rows != b->rows || a->cols != b->cols) {
        matrix_t empty = {0, 0, NULL};
        return empty; // Return an empty matrix if dimensions don't match
    }
    matrix_t result = createMatrix_uninit(a->rows, a->cols);
    if (result.data == NULL) {
        return result; // Return empty matrix if allocation fails
    }
    for (unsigned int i = 0; i < a->rows; i++) {
        for (unsigned int j = 0; j < a->cols; j++) {
            double sum = getMatrixElement(a, i, j) + getMatrixElement(b, i, j);
            setMatrixElement(&result, i, j, sum);
        }
    }
    return result;
}
matrix_t scaleMatrix(const matrix_t* a, double factor){
    matrix_t result = createMatrix_uninit(a->rows, a->cols);
    if (result.data == NULL) {
        return result; // Return empty matrix if allocation fails
    }
    for (unsigned int i = 0; i < a->rows; i++) {
        for (unsigned int j = 0; j < a->cols; j++) {
            double scaledValue = getMatrixElement(a, i, j) * factor;
            setMatrixElement(&result, i, j, scaledValue);
        }
    }
    return result;
}
matrix_t subtractMatrix(const matrix_t* a, const matrix_t* b){
    if (a->rows != b->rows || a->cols != b->cols) {
        matrix_t empty = {0, 0, NULL};
        return empty; // Return an empty matrix if dimensions don't match
    }
    matrix_t result = createMatrix_uninit(a->rows, a->cols);
    if (result.data == NULL) {
        return result; // Return empty matrix if allocation fails
    }
    for (unsigned int i = 0; i < a->rows; i++) {
        for (unsigned int j = 0; j < a->cols; j++) {
            double diff = getMatrixElement(a, i, j) - getMatrixElement(b, i, j);
            setMatrixElement(&result, i, j, diff);
        }
    }
    return result;
}
matrix_t transposeMatrix(const matrix_t* a){
    matrix_t result = createMatrix_uninit(a->cols, a->rows);
    if (result.data == NULL) {
        return result; // Return empty matrix if allocation fails
    }
    for (unsigned int i = 0; i < a->rows; i++) {
        for (unsigned int j = 0; j < a->cols; j++) {
            double value = getMatrixElement(a, i, j);
            setMatrixElement(&result, j, i, value);
        }
    }
    return result;
}

matrix_t multiplyMatrix(const matrix_t* a, const matrix_t* b){
    if (a->cols != b->rows) {
        matrix_t empty = {0, 0, NULL};
        return empty; // Return an empty matrix if dimensions don't match
    }
    matrix_t result = createMatrix_uninit(a->rows, b->cols);
    if (result.data == NULL) {
        return result; // Return empty matrix if allocation fails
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
double determinantMatrix(const matrix_t* a){
    if (a->rows != a->cols) {
        return 0.0; // Not a square matrix, determinant is undefined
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
            return 0.0; // Allocation failed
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
matrix_t adjugateMatrix(const matrix_t* a){
    if (a->rows != a->cols) {
        matrix_t empty = {0, 0, NULL};
        return empty; // Not a square matrix, adjugate is undefined
    }
    matrix_t result = createMatrix_uninit(a->rows, a->cols);
    if (result.data == NULL) {
        return result; // Return empty matrix if allocation fails
    }
    for (unsigned int i = 0; i < a->rows; i++) {
        for (unsigned int j = 0; j < a->cols; j++) {
            matrix_t submatrix = createMatrix_uninit(a->rows - 1, a->cols - 1);
            if (submatrix.data == NULL) {
                freeMatrix(&result);
                return result; // Allocation failed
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
            setMatrixElement(&result, j, i, ((i + j) % 2 == 0 ? 1 : -1) * subdet); // Note the transpose here
        }
    }
    return result;
}
matrix_t inverseMatrix(const matrix_t* a){
    double det = determinantMatrix(a);
    if (fabs(det) < 1e-10) {
        matrix_t empty = {0, 0, NULL};
        return empty; // Not invertible
    }
    matrix_t adj = adjugateMatrix(a);
    if (adj.data == NULL) {
        return adj; // Allocation failed
    }
    matrix_t result = scaleMatrix(&adj, 1.0 / det);
    freeMatrix(&adj);
    return result;
}

#endif  // HAUSUEBUNG1_MATRIX_H
