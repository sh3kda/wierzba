#include <iostream>
using namespace std;

void zamien(int* pierwsza, int* druga) {
    int pomocnicza = *pierwsza;
    *pierwsza = *druga;
    *druga = pomocnicza;
}

int main() {
    int a = 0;
    int b = 0;

    cout << " - - - - - ZAMIANA PRZEZ WSKAZNIKI - - - - - " << endl << endl;
    cout << "Podaj pierwsza liczbe: ";
    cin >> a;
    cout << "Podaj druga liczbe: ";
    cin >> b;

    cout << endl;
    cout << "Przed zamiana: a = " << a << ", b = " << b << endl;

    zamien(&a, &b);

    cout << "Po zamianie:   a = " << a << ", b = " << b << endl;
    cout << "Funkcja zmienila wartosci przez wskazniki." << endl;

    return 0;
}
