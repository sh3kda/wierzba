#include <iostream>
#include <clocale>
#include <queue>
using namespace std;

const int N = 7; // liczba wierzcholkow

// Graf nieskierowany G z czesci 5 (v1..v7 -> indeksy 0..6)
int G[N][N] = {
    {0, 1, 0, 1, 1, 0, 0},
    {1, 0, 1, 1, 0, 0, 0},
    {0, 1, 0, 1, 0, 0, 1},
    {1, 1, 1, 0, 1, 1, 0},
    {1, 0, 0, 1, 0, 0, 0},
    {0, 0, 0, 1, 0, 0, 0},
    {0, 0, 1, 0, 0, 0, 0}
};

bool odwiedzony[N];

void wyczysc() {
    for (int i = 0; i < N; i++)
        odwiedzony[i] = false;
}

void wypiszMacierz() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            cout << G[i][j] << " ";
        cout << endl;
    }
}

// Zadanie 1: przeszukiwanie w glab (rekurencyjnie)
void dfs(int v) {
    odwiedzony[v] = true;
    cout << v << " ";
    for (int j = 0; j < N; j++) {
        if (G[v][j] == 1 && !odwiedzony[j]) {
            dfs(j);
        }
    }
}

// Zadanie 2: przeszukiwanie wszerz (kolejka) + odleglosci
void bfs(int s) {
    int odl[N];
    for (int i = 0; i < N; i++) {
        odl[i] = -1;
    }

    queue<int> q;
    odwiedzony[s] = true;
    odl[s] = 0;
    q.push(s);

    while (!q.empty()) {
        int v = q.front();
        q.pop();
        cout << v << " ";

        for (int j = 0; j < N; j++) {
            if (G[v][j] == 1 && !odwiedzony[j]) {
                odwiedzony[j] = true;
                odl[j] = odl[v] + 1;
                q.push(j);
            }
        }
    }

    cout << endl;
    for (int i = 0; i < N; i++) {
        cout << "odleglosc " << i << ": " << odl[i] << endl;
    }
}

int main() {
    setlocale(LC_CTYPE, "Polish");
    wypiszMacierz();

    wyczysc();
    cout << "DFS od 0: ";
    dfs(0);
    cout << endl;

    wyczysc();
    cout << "BFS od 0: ";
    bfs(0);
    cout << endl;

    return 0;
}