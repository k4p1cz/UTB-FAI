#include <iostream>
#include <string>

using namespace std;

class Autobus{
private:
    int cisloSpoje;
    string zastavky[10];
    int pocetZastavek;

public:
    Autobus(int cislo, string seznamZastavek[], int pocet) : cisloSpoje(cislo), pocetZastavek(pocet){
        for (int i = 0; i < pocetZastavek; i++) {
            zastavky[i] = seznamZastavek[i];
        }
    }

    int vratCisloSpoje() const{
        return cisloSpoje;
    }

    void vypis() const{
        cout << "Spoj " << cisloSpoje << ": ";

        for (int i = 0; i < pocetZastavek; i++) {
            cout << zastavky[i];
            if (i < pocetZastavek - 1) {
                cout << " -> ";
            }
        }
        cout << endl;
    }

    bool jedePres(string mesto) const{
        for (int i = 0; i < pocetZastavek; i++) {
            if (zastavky[i] == mesto) {
                return true;
            }
        }
        return false;
    }
};

void menu(){
    cout << "\nMENU\n";
    cout << "1 - Vypis vsechny spoje\n";
    cout << "2 - Vyhledat autobus podle mesta\n";
    cout << "0 - Konec\n";
    cout << "Volba: ";
}

int main(){
    string spoj1[] = {"Olomouc", "Litovel", "Usti nad Orlici", "Praha"};
    string spoj2[] = {"Zlin", "Olomouc", "Sumperk", "Bruntal"};
    string spoj3[] = {"Brno", "Olomouc", "Prostejov", "Vyskov"};
    string spoj4[] = {"Praha", "Pardubice", "Hradec Kralove", "Olomouc", "Prerov", "Ostrava", "Trinec"};

    Autobus autobusy[] = {
        Autobus(101, spoj1, 4),
        Autobus(205, spoj2, 4),
        Autobus(330, spoj3, 4),
        Autobus(440, spoj4, 7)
    };

    int pocetAutobusu = sizeof(autobusy) / sizeof(autobusy[0]);
    int volba;

    do{
        menu();
        cin >> volba;

        switch (volba){
        case 1:
            cout << "\nSeznam spoju:\n";
            for (int i = 0; i < pocetAutobusu; i++) {
                autobusy[i].vypis();
            }
            break;

        case 2:{
            string mesto;
            cout << "Zadejte mesto: ";
            cin.ignore();
            getline(cin, mesto);

            bool nalezeno = false;
            cout << "Nalezeny spoje:\n";

            for (int i = 0; i < pocetAutobusu; i++) {
                if (autobusy[i].jedePres(mesto)) {
                    autobusy[i].vypis();
                    nalezeno = true;
                }
            }

            if (!nalezeno) {
                cout << "Zadne mesto nebylo nalezeno.\n";
            }
            break;
        }
        case 0:
            cout << "Konec programu.\n";
            break;
        default:
            cout << "Neplatna volba.\n";
        }

    }while(volba != 0);

    return 0;
}