#include <iostream>
#include <Windows.h>
#include <string>
using namespace std;

void addColumn(int**& matrix, int rows, int& cols, int pos);
void removeColumn(int**& matrix, int rows, int& cols, int pos);
void cyclicShift(int** matrix, int rows, int cols, int times, char dir);
void transpose(int**& matrix, int& rows, int& cols);

struct Contact {
    string name;
    string phone;
};
void addOrUpdateContact(Contact contacts[], int size, int index);
int findContactByName(Contact contacts[], int size, string name);
int findContactByPhone(Contact contacts[], int size, string phone);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // 1
    int rows1 = 3, cols1 = 3;
    int** matrix1 = new int* [rows1];
    for (int i = 0; i < rows1; i++) {
        matrix1[i] = new int[cols1];
        for (int j = 0; j < cols1; j++) matrix1[i][j] = i * cols1 + j + 1;
    }
    addColumn(matrix1, rows1, cols1, 1);
    for (int i = 0; i < rows1; i++) {
        for (int j = 0; j < cols1; j++) cout << matrix1[i][j] << " ";
        cout << endl;
    }

    // 2
    removeColumn(matrix1, rows1, cols1, 2);
    for (int i = 0; i < rows1; i++) {
        for (int j = 0; j < cols1; j++) cout << matrix1[i][j] << " ";
        cout << endl;
    }
    for (int i = 0; i < rows1; i++) delete[] matrix1[i];
    delete[] matrix1;

    // 3
    int rows3 = 3, cols3 = 3;
    int** matrix3 = new int* [rows3];
    for (int i = 0; i < rows3; i++) {
        matrix3[i] = new int[cols3];
        for (int j = 0; j < cols3; j++) matrix3[i][j] = i * cols3 + j + 1;
    }
    cyclicShift(matrix3, rows3, cols3, 1, 'r');
    for (int i = 0; i < rows3; i++) {
        for (int j = 0; j < cols3; j++) cout << matrix3[i][j] << " ";
        cout << endl;
    }
    for (int i = 0; i < rows3; i++) delete[] matrix3[i];
    delete[] matrix3;

    // 4
    int rows4 = 2, cols4 = 3;
    int** matrix4 = new int* [rows4];
    for (int i = 0; i < rows4; i++) {
        matrix4[i] = new int[cols4];
        for (int j = 0; j < cols4; j++) matrix4[i][j] = i * cols4 + j + 1;
    }
    transpose(matrix4, rows4, cols4);
    for (int i = 0; i < rows4; i++) {
        for (int j = 0; j < cols4; j++) cout << matrix4[i][j] << " ";
        cout << endl;
    }
    for (int i = 0; i < rows4; i++) delete[] matrix4[i];
    delete[] matrix4;

    // 5
    int nContacts = 2;
    Contact contacts[2];
    addOrUpdateContact(contacts, nContacts, 0);
    addOrUpdateContact(contacts, nContacts, 1);
    string searchName, searchPhone;
    cout << "Введіть ім'я для пошуку: ";
    cin >> searchName;
    int idxName = findContactByName(contacts, nContacts, searchName);
    if (idxName != -1) cout << "Телефон: " << contacts[idxName].phone << endl;
    else cout << "Не знайдено\n";

    cout << "Введіть телефон для пошуку: ";
    cin >> searchPhone;
    int idxPhone = findContactByPhone(contacts, nContacts, searchPhone);
    if (idxPhone != -1) cout << "Ім'я: " << contacts[idxPhone].name << endl;
    else cout << "Не знайдено\n";

}

void addColumn(int**& matrix, int rows, int& cols, int pos)
{
    for (int i = 0; i < rows; i++) {
        int* newRow = new int[cols + 1];
        for (int j = 0; j < pos; j++) newRow[j] = matrix[i][j];
        newRow[pos] = 0;
        for (int j = pos; j < cols; j++) newRow[j + 1] = matrix[i][j];
        delete[] matrix[i];
        matrix[i] = newRow;
    }
    cols++;
}

void removeColumn(int**& matrix, int rows, int& cols, int pos)
{
    for (int i = 0; i < rows; i++) {
        int* newRow = new int[cols - 1];
        for (int j = 0; j < pos; j++) newRow[j] = matrix[i][j];
        for (int j = pos + 1; j < cols; j++) newRow[j - 1] = matrix[i][j];
        delete[] matrix[i];
        matrix[i] = newRow;
    }
    cols--;
}

void cyclicShift(int** matrix, int rows, int cols, int times, char dir)
{
    for (int t = 0; t < times; t++) {
        if (dir == 'r') {
            for (int i = 0; i < rows; i++) {
                int last = matrix[i][cols - 1];
                for (int j = cols - 1; j > 0; j--) matrix[i][j] = matrix[i][j - 1];
                matrix[i][0] = last;
            }
        }
        else if (dir == 'l') {
            for (int i = 0; i < rows; i++) {
                int first = matrix[i][0];
                for (int j = 0; j < cols - 1; j++) matrix[i][j] = matrix[i][j + 1];
                matrix[i][cols - 1] = first;
            }
        }
        else if (dir == 'd') {
            for (int j = 0; j < cols; j++) {
                int last = matrix[rows - 1][j];
                for (int i = rows - 1; i > 0; i--) matrix[i][j] = matrix[i - 1][j];
                matrix[0][j] = last;
            }
        }
        else if (dir == 'u') {
            for (int j = 0; j < cols; j++) {
                int first = matrix[0][j];
                for (int i = 0; i < rows - 1; i++) matrix[i][j] = matrix[i + 1][j];
                matrix[rows - 1][j] = first;
            }
        }
    }
}

void transpose(int**& matrix, int& rows, int& cols)
{
    int** newMatrix = new int* [cols];
    for (int i = 0; i < cols; i++) {
        newMatrix[i] = new int[rows];
        for (int j = 0; j < rows; j++) newMatrix[i][j] = matrix[j][i];
    }
    for (int i = 0; i < rows; i++) delete[] matrix[i];
    swap(rows, cols);
    matrix = newMatrix;
}

void addOrUpdateContact(Contact contacts[], int size, int index)
{
    cout << "Введіть ім'я: ";
    cin >> contacts[index].name;
    cout << "Введіть телефон: ";
    cin >> contacts[index].phone;
}

int findContactByName(Contact contacts[], int size, string name)
{
    for (int i = 0; i < size; i++) if (contacts[i].name == name) return i;
    return -1;
}

int findContactByPhone(Contact contacts[], int size, string phone)
{
    for (int i = 0; i < size; i++) if (contacts[i].phone == phone) return i;
    return -1;
}
