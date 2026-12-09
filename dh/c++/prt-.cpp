#include <iostream>
#include <iomanip>
using namespace std;

int** utworzMacierz(int wiersze, int kolumny) {
    int** macierz = new int*[wiersze];
    for (int i = 0; i < wiersze; i++) {
        macierz[i] = new int[kolumny];
    }
    return macierz;
}

void wypelnijMacierz(int** macierz, int wiersze, int kolumny) {
    for (int i = 0; i < wiersze; i++) {
        for (int j = 0; j < kolumny; j++) {
            cout << "Element [" << i << "][" << j << "]: ";
            cin >> macierz[i][j];
        }
    }
}

void wyswietlMacierz(int** macierz, int wiersze, int kolumny) {
    for (int i = 0; i < wiersze; i++) {
        for (int j = 0; j < kolumny; j++) {
            cout << setw(5) << *(*(macierz + i) + j);
        }
        cout << endl;
    }
}

void usunMacierz(int** macierz, int wiersze) {
    for (int i = 0; i < wiersze; i++) {
        delete[] macierz[i];
    }
    delete[] macierz;
}

int main() {
    int wiersze = 0;
    int kolumny = 0;

    cout << " - - - - - MACIERZ DYNAMICZNA - - - - - " << endl << endl;
    cout << "Podaj liczbe wierszy: ";
    cin >> wiersze;
    cout << "Podaj liczbe kolumn: ";
    cin >> kolumny;

    if (wiersze <= 0 || kolumny <= 0) {
        cout << "Wymiary musza byc wieksze od zera." << endl;
        return 0;
    }

    int** macierz = utworzMacierz(wiersze, kolumny);
    wypelnijMacierz(macierz, wiersze, kolumny);

    cout << endl << "Wpisana macierz:" << endl;
    wyswietlMacierz(macierz, wiersze, kolumny);

    cout << endl << "Transpozycja:" << endl;
    for (int j = 0; j < kolumny; j++) {
        for (int i = 0; i < wiersze; i++) {
            cout << setw(5) << macierz[i][j];
        }
        cout << endl;
    }

    usunMacierz(macierz, wiersze);

    return 0;
}
