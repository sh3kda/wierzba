#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <clocale>

using namespace std;

const int N = 5;   // liczba wierzchołków (wiersze macierzy)
const int E = 7;   // liczba krawędzi (kolumny macierzy)

// CZĘŚĆ 3: nazwy wierzchołków i krawędzi
string nazwaWierzcholka(int i)
{
    string s;
    s = "v" + to_string(i + 1);
    return s;
}

string nazwaKrawedzi(int j)
{
    string s;
    s = "e" + to_string(j + 1);
    return s;
}

void wypiszWierzcholek(int i)
{
    if (nazwaWierzcholka(i) == "") cout << i;
    else cout << nazwaWierzcholka(i);
}

void wypiszKrawedz(int j)
{
    if (nazwaKrawedzi(j) == "") cout << j;
    else cout << nazwaKrawedzi(j);
}

// CZĘŚĆ 1: wypisz macierz
void wypiszMacierz(const int A[][E])
{
    cout << "    ";
    for (int j = 0; j < E; j++) {
        cout << setw(4);
        wypiszKrawedz(j);
    }
    cout << endl;

    for (int i = 0; i < N; i++) {
        cout << setw(3);
        wypiszWierzcholek(i);
        cout << " ";

        for (int j = 0; j < E; j++) {
            cout << setw(4) << A[i][j];
        }

        cout << endl;
    }
}

// CZĘŚĆ 1: stopnie wierzchołków
void stopnie(const int A[][E])
{
    int wych = 0, wch = 0;

    for (int i = 0; i < N; i++) {
        wych = 0;
        wch = 0;

        for (int j = 0; j < E; j++) {
            if (A[i][j] == 1) wych++;
            if (A[i][j] == -1) wch++;
        }

        cout << "Stopień wychodzący ";
        wypiszWierzcholek(i);
        cout << ": " << wych << endl;

        cout << "Stopień wchodzący  ";
        wypiszWierzcholek(i);
        cout << ": " << wch << endl;
    }
}

// CZĘŚĆ 2: wypisz sąsiadów (wychodzących) każdego wierzchołka
void sasiedzi(const int A[][E])
{
    for (int i = 0; i < N; i++) {
        cout << "sąsiedzi ";
        wypiszWierzcholek(i);
        cout << ":";

        for (int j = 0; j < E; j++) {
            if (A[i][j] == 1) {
                for (int k = 0; k < N; k++) {
                    if (A[k][j] == -1) {
                        cout << " ";
                        wypiszWierzcholek(k);
                    }
                }
            }
        }

        cout << endl;
    }
}

int main()
{
    setlocale(LC_CTYPE, "Polish");

    const int A[N][E] = {
        // e1  e2  e3  e4  e5  e6  e7
        {   1,  0,  0,  0,  0, -1,  0 },   // v1
        {  -1,  1,  0,  0, -1,  0, -1 },   // v2
        {   0, -1,  1,  0,  0,  0,  1 },   // v3
        {   0,  0, -1, -1,  0,  0,  0 },   // v4
        {   0,  0,  0,  1,  1,  1,  0 }    // v5
    };

    wypiszMacierz(A);
    cout << endl;
    sasiedzi(A);
    cout << endl;
    stopnie(A);

    return 0;
}