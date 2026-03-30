#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int SIZE = 4; // Global variable for matrix size

class Matrix
{
private:
    int data[SIZE][SIZE]; // 2D array for matrix data (using int for simplicity)

public:
    // 1. Read values from stdin into a matrix
    void readFromStdin();

    // 2. Display a matrix
    void display() const;

    // 3. Add two matrices (operator overloading for +)
    Matrix operator+(const Matrix &other) const;

    // 4. Multiply two matrices (operator overloading for *)
    Matrix operator*(const Matrix &other) const;

    // 5. Compute the sum of matrix diagonal elements
    int sumOfDiagonals() const;

    // 6. Swap matrix rows
    void swapRows(int row1, int row2);
};

int main()
{
    // Example usage:
    Matrix mat1;
    cout << "Enter values for Matrix 1:" << endl;
    mat1.readFromStdin();
    cout << "Matrix 1:" << endl;
    mat1.display();

    Matrix mat2;
    cout << "Enter values for Matrix 2:" << endl;
    mat2.readFromStdin();
    cout << "Matrix 2:" << endl;
    mat2.display();

    Matrix sum = mat1 + mat2;
    cout << "Sum of matrices:" << endl;
    sum.display();

    Matrix product = mat1 * mat2;
    cout << "Product of matrices:" << endl;
    product.display();

    cout << "Sum of diagonals of Matrix 1: " << mat1.sumOfDiagonals() << endl;

    mat1.swapRows(0, 2);
    cout << "Matrix 1 after swapping rows:" << endl;
    mat1.display();

    return 0;
}

// reads matrix values from a the matric.txt file
void Matrix::readFromStdin()
{
    ifstream file("matrix.txt"); // open file

    if (!file.is_open())
    {
        cout << "Error opening file" << endl;
        return;
    }

    // read values into the matrix row by row
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            file >> data[i][j];
        }
    }

    file.close();
}

// prints the matrix
void Matrix::display() const
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            cout << data[i][j] << " "; // print element with space
        }
        cout << endl; // move to next row
    }
}

// adds two matrices and returns the result
Matrix Matrix::operator+(const Matrix &other) const
{
    Matrix result;
    // loop through each cell and ade corresponding elements
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            result.data[i][j] = data[i][j] + other.data[i][j];
        }
    }

    return result;
}

// multiplies two matrices and returns the result
Matrix Matrix::operator*(const Matrix &other) const
{
    Matrix result;

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            result.data[i][j] = 0; // start with 0

            for (int k = 0; k < SIZE; k++)
            {
                result.data[i][j] += data[i][k] * other.data[k][j];
            }
        }
    }

    return result;
}

// returns the sum of main diagonal and secondary diagonal
int Matrix::sumOfDiagonals() const
{
    int mainDiag = 0;
    int secDiag = 0;

    for (int i = 0; i < SIZE; i++)
    {
        mainDiag += data[i][i];           // main diagonal
        secDiag += data[i][SIZE - 1 - i]; // secondary diagonal
    }

    return mainDiag + secDiag;
}

// swaps two rows of the matrix if the indices are valid
void Matrix::swapRows(int row1, int row2)
{
    // check indices
    if (row1 < 0 || row1 >= SIZE || row2 < 0 || row2 >= SIZE)
    {
        cout << "Invalid row indices!" << endl;
        return;
    }

    for (int j = 0; j < SIZE; j++)
    {
        int temp = data[row1][j];
        data[row1][j] = data[row2][j];
        data[row2][j] = temp;
    }
}

