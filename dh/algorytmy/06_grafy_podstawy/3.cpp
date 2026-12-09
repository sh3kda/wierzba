#include <iostream>
#include <clocale>

using namespace std;

// element listy jednokierunkowej
struct slistEl
{
    slistEl* next;   // wskaźnik na następny element listy
    int data;        // numer wierzchołka (sąsiada)
};

// wypisuje krawędzie zapisane w tablicy K (m krawędzi)
void wypiszKrawedzie(const int K[][2], int m)
{
    for (int i = 0; i < m; i++)
        cout << K[i][0] << " " << K[i][1] << endl;
}

// tworzy graf o n wierzchołkach z m krawędzi zapisanych w tablicy K
slistEl** utworzGraf(int n, const int K[][2], int m)
{
    slistEl** A = new slistEl * [n];

    for (int i = 0; i < n; i++)
        A[i] = NULL;

    for (int i = 0; i < m; i++) {
        int vs = K[i][0];
        int ve = K[i][1];

        slistEl* p = new slistEl;
        p->data = ve;
        p->next = A[vs];
        A[vs] = p;
    }

    return A;
}

// zwalnia pamięć: najpierw wszystkie elementy list, potem tablicę A
void usunGraf(slistEl** A, int n)
{
    for (int i = 0; i < n; i++) {
        slistEl* p = A[i];
        while (p != NULL) {
            slistEl* nastepny = p->next;
            delete p;
            p = nastepny;
        }
    }
    delete[] A;
}

// Wypisz sąsiadów każdego wierzchołka
void sasiedzi(slistEl** A, int n)
{
    slistEl* p;

    for (int i = 0; i < n; i++) {
        cout << "sąsiedzi " << i << ":";

        p = A[i];
        while (p != NULL) {
            cout << " " << p->data;
            p = p->next;
        }

        cout << endl;
    }
}

// Wypisz stopień wychodzący każdego wierzchołka
void wychodzacy(slistEl** A, int n)
{
    slistEl* p;
    int licznik = 0;

    for (int i = 0; i < n; i++) {
        licznik = 0;
        cout << "stopień wychodzący: " << i << " : ";

        p = A[i];
        while (p != NULL) {
            licznik++;
            p = p->next;
        }
        cout << licznik << endl;
    }
}

// Wypisz stopień wchodzący każdego wierzchołka
void wchodzacy(slistEl** A, int n)
{
    slistEl* p;
    int licznik = 0;

    for (int j = 0; j < n; j++) {
        licznik = 0;
        cout << "stopień wchodzący: " << j << " : ";

        for (int i = 0; i < n; i++) {
            p = A[i];
            while (p != NULL) {
                if (p->data == j) {
                    licznik++;
                }
                p = p->next;
            }
        }
        cout << licznik << endl;
    }
}

int main()
{
    setlocale(LC_CTYPE, "Polish");

    const int n = 5;   // liczba wierzchołków
    const int m = 7;   // liczba krawędzi

    const int K[m][2] = { {0,1},{1,2},{2,1},{2,3},{4,0},{4,1},{4,3} };

    cout << "Graf o " << n << " wierzchołkach i "
         << m << " krawędziach." << endl;
    cout << "Krawędzie mają postać:" << endl;
    wypiszKrawedzie(K, m);

    slistEl** A = utworzGraf(n, K, m);

    cout << endl;
    sasiedzi(A, n);
    cout << endl;
    wychodzacy(A, n);
    cout << endl;
    wchodzacy(A, n);

    usunGraf(A, n);
    return 0;
}