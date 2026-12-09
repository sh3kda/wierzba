#include <iostream>
using namespace std;

void zwiekszPrzezReferencje(int& liczba) {
    liczba *= 2;
}

void zwiekszPrzezWskaznik(int* liczba) {
    if (liczba != nullptr) {
        *liczba += 5;
    }
}

void wypiszAdresy(const int& liczba, const int* wskaznik) {
    cout << "Adres referencji: " << &liczba << endl;
    cout << "Adres wskaznika:  " << wskaznik << endl;
}

int main() {
    int liczba = 0;

    cout << " - - - - - REFERENCJE I WSKAZNIKI - - - - - " << endl << endl;
    cout << "Podaj liczbe: ";
    cin >> liczba;

    int* wskaznik = &liczba;
    wypiszAdresy(liczba, wskaznik);

    zwiekszPrzezReferencje(liczba);
    cout << "Po podwojeniu przez referencje: " << liczba << endl;

    zwiekszPrzezWskaznik(wskaznik);
    cout << "Po dodaniu przez wskaznik: " << liczba << endl;

    int& referencja = liczba;
    referencja++;
    cout << "Po zmianie referencji: " << *wskaznik << endl;

    cout << endl << "Referencja to alternatywna nazwa tej samej zmiennej." << endl;

    return 0;
}
