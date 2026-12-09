#include <iostream>
using namespace std;

int dodaj(int a, int b) {
    return a + b;
}

int odejmij(int a, int b) {
    return a - b;
}

int pomnoz(int a, int b) {
    return a * b;
}

int dziel(int a, int b) {
    if (b == 0) {
        return 0;
    }
    return a / b;
}

int wykonaj(int a, int b, int (*operacja)(int, int)) {
    if (operacja == nullptr) {
        return 0;
    }
    return operacja(a, b);
}

int main() {
    int a = 0;
    int b = 0;
    int opcja = 0;

    cout << " - - - - - WSKAZNIKI DO FUNKCJI - - - - - " << endl << endl;
    cout << "Podaj pierwsza liczbe: ";
    cin >> a;
    cout << "Podaj druga liczbe: ";
    cin >> b;

    cout << endl;
    cout << "1 Dodawanie" << endl;
    cout << "2 Odejmowanie" << endl;
    cout << "3 Mnozenie" << endl;
    cout << "4 Dzielenie calkowite" << endl;
    cout << "Wybor: ";
    cin >> opcja;

    int (*wybrana)(int, int) = nullptr;

    if (opcja == 1) wybrana = dodaj;
    else if (opcja == 2) wybrana = odejmij;
    else if (opcja == 3) wybrana = pomnoz;
    else if (opcja == 4) wybrana = dziel;

    if (wybrana == nullptr) {
        cout << "Nieznana opcja." << endl;
    } else {
        cout << "Wynik: " << wykonaj(a, b, wybrana) << endl;
    }

    return 0;
}
