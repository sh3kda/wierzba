#include <iostream>
#include <string>
using namespace std;

struct Element {
    string tekst;
    Element* nastpny;
};

void dodajNaKoniec(Element*& glowa, const string& tekst) {
    Element* nowy = new Element;
    nowy->tekst = tekst;
    nowy->nastpny = nullptr;

    if (glowa == nullptr) {
        glowa = nowy;
        return;
    }

    Element* biezacy = glowa;
    while (biezacy->nastpny != nullptr) {
        biezacy = biezacy->nastpny;
    }
    biezacy->nastpny = nowy;
}

void wyswietlListe(const Element* glowa) {
    if (glowa == nullptr) {
        cout << "Lista jest pusta." << endl;
        return;
    }

    int numer = 1;
    const Element* biezacy = glowa;
    while (biezacy != nullptr) {
        cout << numer << ". " << biezacy->tekst << endl;
        biezacy = biezacy->nastpny;
        numer++;
    }
}

void usunListe(Element*& glowa) {
    while (glowa != nullptr) {
        Element* doUsuniecia = glowa;
        glowa = glowa->nastpny;
        delete doUsuniecia;
    }
}

int main() {
    Element* glowa = nullptr;
    int opcja = 0;

    do {
        cout << endl << " - - - - - JEDNOKIERUNKOWA LISTA - - - - - " << endl;
        cout << "1 Dodaj element" << endl;
        cout << "2 Wyswietl liste" << endl;
        cout << "3 Wyjdz i usun liste" << endl;
        cout << "Wybor: ";
        cin >> opcja;
        cin.ignore();

        if (opcja == 1) {
            string tekst;
            cout << "Wpisz tekst: ";
            getline(cin, tekst);
            dodajNaKoniec(glowa, tekst);
        } else if (opcja == 2) {
            wyswietlListe(glowa);
        }
    } while (opcja != 3);

    usunListe(glowa);
    cout << "Wszystkie elementy zostaly usuniete z pamieci." << endl;

    return 0;
}
