#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

using Matrix = vector<vector<int>>;

void printMatrix(const Matrix &m) {
    for (const auto &row : m) {
        for (int val : row)
            cout << setw(4) << val;
        cout << endl;
    }
    cout << endl;
}

bool loadMatrices(const string &filename, Matrix &A, Matrix &B, int &N) {
    ifstream file(filename);
    if (!file) {
        cerr << "Error: Could not open file " << filename << endl;
        return false;
    }

    file >> N;
    if (N <= 0) {
        cerr << "Invalid matrix size." << endl;
        return false;
    }

    A.assign(N, vector<int>(N));
    B.assign(N, vector<int>(N));

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            file >> A[i][j];

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            file >> B[i][j];

    return true;
}

Matrix addMatrices(const Matrix &A, const Matrix &B) {
    int N = A.size();
    Matrix result(N, vector<int>(N, 0));

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            result[i][j] = A[i][j] + B[i][j];

    return result;
}

Matrix multiplyMatrices(const Matrix &A, const Matrix &B) {
    int N = A.size();
    Matrix result(N, vector<int>(N, 0));

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            for (int k = 0; k < N; k++)
                result[i][j] += A[i][k] * B[k][j];

    return result;
}

void sumDiagonals(const Matrix &A) {
    int N = A.size();
    int mainSum = 0, secSum = 0;

    for (int i = 0; i < N; i++) {
        mainSum += A[i][i];
        secSum += A[i][N - 1 - i];
    }

    cout << "Main diagonal sum: " << mainSum << endl;
    cout << "Secondary diagonal sum: " << secSum << endl << endl;
}

void swapRows(Matrix &A, int r1, int r2) {
    int N = A.size();
    if (r1 < 0 || r1 >= N || r2 < 0 || r2 >= N) {
        cout << "Invalid row indices.\n";
        return;
    }
    swap(A[r1], A[r2]);
}

void swapCols(Matrix &A, int c1, int c2) {
    int N = A.size();
    if (c1 < 0 || c1 >= N || c2 < 0 || c2 >= N) {
        cout << "Invalid column indices.\n";
        return;
    }
    for (int i = 0; i < N; i++)
        swap(A[i][c1], A[i][c2]);
}

void updateValue(Matrix &A, int row, int col, int value) {
    int N = A.size();
    if (row < 0 || row >= N || col < 0 || col >= N) {
        cout << "Invalid indices.\n";
        return;
    }
    A[row][col] = value;
}

int main() {
    Matrix A, B;
    int N;
    string filename;

    cout << "Enter filename: ";
    cin >> filename;

    if (!loadMatrices(filename, A, B, N)) return 1;

    cout << "\nMatrix A:\n";
    printMatrix(A);
    cout << "Matrix B:\n";
    printMatrix(B);

    cout << "Matrix A + B:\n";
    Matrix addResult = addMatrices(A, B);
    printMatrix(addResult);

    cout << "Matrix A x B:\n";
    Matrix multResult = multiplyMatrices(A, B);
    printMatrix(multResult);

    cout << "Diagonal sums for Matrix A:\n";
    sumDiagonals(A);

    cout << "Swapping row 0 and 1 in Matrix A:\n";
    swapRows(A, 0, 1);
    printMatrix(A);

    cout << "Swapping column 0 and 1 in Matrix A:\n";
    swapCols(A, 0, 1);
    printMatrix(A);

    cout << "Updating A[0][0] = 99:\n";
    updateValue(A, 0, 0, 99);
    printMatrix(A);

    return 0;
}