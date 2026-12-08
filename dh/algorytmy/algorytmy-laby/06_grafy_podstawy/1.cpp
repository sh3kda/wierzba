#include <iostream>
#include <iomanip>

using namespace std;

const int N = 5;   // liczba wierzchołków (rozmiar macierzy N x N)

// Wypisz macierz sąsiedztwa
void wypiszMacierz(const int M[][N], int n)
{
    cout << "   ";
    for (int j = 0; j < n; j++)
        cout << setw(3) << j;
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << setw(3) << i;

        for (int j = 0; j < n; j++) {
            cout << setw(3) << M[i][j];
        }

        cout << endl;
    }
}

// Wypisz sąsiadów (wychodzących) każdego wierzchołka
void sasiedzi(const int M[][N], int n)
{
    for (int i = 0; i < n; i++) {
        cout << "sąsiedzi " << i << ":";

        for (int j = 0; j < n; j++) {
            if (M[i][j] == 1) {
                cout << " " << j;
            }
        }

        cout << endl;
    }
}

// Wypisz stopień wychodzący i wchodzący każdego wierzchołka
void stopnie(const int M[][N], int n)
{
    int wych = 0, wch = 0;

    for (int i = 0; i < n; i++) {
        wych = 0;
        wch = 0;

        for (int j = 0; j < n; j++) {
            if (M[i][j] == 1) wych++;
            if (M[j][i] == 1) wch++;
        }

        cout << "Stopień wychodzący " << i << ": " << wych << endl;
        cout << "Stopień wchodzący  " << i << ": " << wch << endl;
        cout << endl;
    }
}

int main()
{
    const int M[N][N] = {
        //0  1  2  3  4
        { 0, 1, 0, 0, 0 },   // 0: 0 -> 1
        { 0, 0, 1, 0, 0 },   // 1: 1 -> 2
        { 0, 1, 0, 1, 0 },   // 2: 2 -> 1, 2 -> 3
        { 0, 0, 0, 0, 0 },   // 3: brak krawędzi wychodzących
        { 1, 1, 0, 1, 0 }    // 4: 4 -> 0, 4 -> 1, 4 -> 3
    };

    wypiszMacierz(M, N);
    cout << endl;
    sasiedzi(M, N);
    cout << endl;
    stopnie(M, N);

    return 0;
}