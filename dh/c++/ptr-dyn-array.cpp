#include <iostream>
using namespace std;

int main() {
    int rozmiar = 0;

    cout << " - - - - - DYNAMICZNA TABLICA - - - - - " << endl << endl;
    cout << "Podaj ile liczb chcesz wpisac: ";
    cin >> rozmiar;

    while (rozmiar <= 0) {
        cout << "Podaj liczbe wieksza od zera: ";
        cin >> rozmiar;
    }

    int* liczby = new int[rozmiar];

    for (int i = 0; i < rozmiar; i++) {
        cout << "Liczba " << i + 1 << ": ";
        cin >> liczby[i];
    }

    int suma = 0;
    cout << endl << "Twoje liczby: ";
    for (int i = 0; i < rozmiar; i++) {
        cout << liczby[i] << " ";
        suma += *(liczby + i);
    }

    cout << endl;
    cout << "Suma: " << suma << endl;
    cout << "Pierwsza liczba przez wskaznik: " << *liczby << endl;

    delete[] liczby;

    cout << "Pamiec tablicy zostala zwolniona." << endl;

    return 0;
}
