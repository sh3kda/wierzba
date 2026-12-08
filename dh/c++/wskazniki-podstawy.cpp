#include <iostream>
using namespace std;

int main() {
    int liczba = 0;

    cout << " - - - - - WSKAZNIKI - PODSTAWY - - - - - " << endl << endl;
    cout << "Podaj liczbe: ";
    cin >> liczba;

    int* wskaznik = &liczba;

    cout << endl;
    cout << "Zwykla zmienna: " << liczba << endl;
    cout << "Adres zmiennej: " << wskaznik << endl;
    cout << "Wartosc przez wskaznik: " << *wskaznik << endl;

    *wskaznik = liczba + 10;

    cout << "Po zmianie przez wskaznik: " << liczba << endl;
    cout << "Czyli wskaznik wskazuje na ta sama zmienna." << endl;

    return 0;
}
