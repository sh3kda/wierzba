#include <iostream>
using namespace std;

bool rozszerzTablice(int*& tablica, int& rozmiar, int& ilosc) {
    int nowyRozmiar = rozmiar * 2;
    int* nowaTablica = new(nothrow) int[nowyRozmiar];

    if (nowaTablica == nullptr) {
        return false;
    }

    for (int i = 0; i < ilosc; i++) {
        nowaTablica[i] = tablica[i];
    }

    delete[] tablica;
    tablica = nowaTablica;
    rozmiar = nowyRozmiar;
    return true;
}

int main() {
    int rozmiar = 2;
    int ilosc = 0;
    int* tablica = new int[rozmiar];
    int opcja = 0;

    do {
        cout << endl << " - - - - - ROSNACA TABLICA - - - - - " << endl;
        cout << "1 Dodaj liczbe" << endl;
        cout << "2 Wyswietl tablice" << endl;
        cout << "3 Wyjdz" << endl;
        cout << "Wybor: ";
        cin >> opcja;

        if (opcja == 1) {
            int liczba;
            cout << "Podaj liczbe: ";
            cin >> liczba;

            if (ilosc == rozmiar) {
                if (!rozszerzTablice(tablica, rozmiar, ilosc)) {
                    cout << "Nie udalo sie przydzielic pamieci." << endl;
                    break;
                }
                cout << "Tablica zostala rozszerzona do " << rozmiar << " elementow." << endl;
            }

            tablica[ilosc] = liczba;
            ilosc++;
        } else if (opcja == 2) {
            if (ilosc == 0) {
                cout << "Tablica jest pusta." << endl;
            } else {
                for (int i = 0; i < ilosc; i++) {
                    cout << i + 1 << ". " << *(tablica + i) << endl;
                }
            }
            cout << "Zajete: " << ilosc << "/" << rozmiar << endl;
        }
    } while (opcja != 3);

    delete[] tablica;
    cout << "Na razie! :D" << endl;

    return 0;
}
