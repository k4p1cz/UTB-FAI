#include <iostream>
#include <fstream>

using namespace std;

class GrafickyObjekt{
public:
    virtual ~GrafickyObjekt() {}
    virtual double objem() const = 0;
    virtual double povrch() const = 0;
    virtual void zobraz(ofstream &soubor) const = 0;
};

class Kvadr: public GrafickyObjekt{
private:
    double a, b, c;

public:
    Kvadr(double a, double b, double c) : a(a), b(b), c(c) {}

    double objem() const{
        return a * b * c;
    }

    double povrch() const{
        return 2 * (a * b + a * c + b * c);
    }

    void zobraz(ofstream &soubor) const {
        cout << "Kvadr: a=" << a << ", b=" << b << ", c=" << c
             << ", objem=" << objem()
             << ", povrch=" << povrch() << '\n';

        soubor << "Kvadr: a=" << a << ", b=" << b << ", c=" << c
               << ", objem=" << objem()
               << ", povrch=" << povrch() << '\n';
    }
};

class Valec: public GrafickyObjekt{
private:
    double r, v;

public:
    Valec(double r, double v) : r(r), v(v) {}

    double objem() const {
        return 3.14 * r * r * v;
    }

    double povrch() const {
        return 2 * 3.14 * r * (r + v);
    }

    void zobraz(ofstream &soubor) const {
        cout << "Valec: polomer=" << r << ", vyska=" << v
             << ", objem=" << objem()
             << ", povrch=" << povrch() << '\n';

        soubor << "Valec: polomer=" << r << ", vyska=" << v
               << ", objem=" << objem()
               << ", povrch=" << povrch() << '\n';
    }
};

class Spravce{
private:
    static const int MAX = 100;
    GrafickyObjekt* objekty[MAX];
    int pocet;
    ofstream &soubor;

public:
    Spravce(ofstream &soubor) : pocet(0), soubor(soubor) {
        for (int i = 0; i < MAX; i++) {
            objekty[i] = NULL;
        }
    }

    ~Spravce(){
        rusitVsechny();
    }

    void pridatKvadr(){
        if (pocet >= MAX) {
            cout << "Pole je plne.\n";
            soubor << "Pole je plne.\n";
            return;
        }

        double a, b, c;
        cout << "Zadejte strany kvadru (a b c): ";
        soubor << "Zadejte strany kvadru (a b c): ";
        cin >> a >> b >> c;

        objekty[pocet] = new Kvadr(a, b, c);
        pocet++;

        cout << "Kvadr byl pridany.\n";
        soubor << a << " " << b << " " << c << '\n';
        soubor << "Kvadr byl pridany.\n";
    }

    void pridatValec(){
        if (pocet >= MAX) {
            cout << "Pole je plne.\n";
            soubor << "Pole je plne.\n";
            return;
        }

        double r, v;
        cout << "Zadejte polomer a vysku: ";
        soubor << "Zadejte polomer a vysku: ";
        cin >> r >> v;

        objekty[pocet] = new Valec(r, v);
        pocet++;

        cout << "Valec byl pridany.\n";
        soubor << r << " " << v << '\n';
        soubor << "Valec byl pridany.\n";
    }

    void zobrazitVse() const{
        if (pocet == 0) {
            cout << "Neni vlozeno zadne teleso.\n";
            soubor << "Neni vlozeno zadne teleso.\n";
            return;
        }

        for (int i = 0; i < pocet; i++) {
            objekty[i]->zobraz(soubor);
        }
    }

    void zobrazitSoucet() const{
        double soucetObjemu = 0;
        double soucetPovrchu = 0;

        for (int i = 0; i < pocet; i++) {
            soucetObjemu += objekty[i]->objem();
            soucetPovrchu += objekty[i]->povrch();
        }

        cout << "Soucet objemu: " << soucetObjemu << '\n';
        cout << "Soucet povrchu: " << soucetPovrchu << '\n';

        soubor << "Soucet objemu: " << soucetObjemu << '\n';
        soubor << "Soucet povrchu: " << soucetPovrchu << '\n';
    }

    void rusitVsechny(){
        for (int i = 0; i < pocet; i++) {
            delete objekty[i];
            objekty[i] = NULL;
        }
        pocet = 0;

        cout << "Vsechny telesa byla smazana.\n";
        soubor << "Vsechny telesa byla smazana.\n";
    }
};

void menu(ofstream &soubor){
    cout << "\n1 - Pridat kvadr\n"
         << "2 - Pridat valec\n"
         << "3 - Zobrazit telesa\n"
         << "4 - Zobrazit soucty objemu a povrchu\n"
         << "5 - Smazat telesa\n"
         << "0 - Konec\n"
         << "Volba: ";

    soubor << "\n1 - Pridat kvadr\n"
           << "2 - Pridat valec\n"
           << "3 - Zobrazit telesa\n"
           << "4 - Zobrazit soucty objemu a povrchu\n"
           << "5 - Smazat telesa\n"
           << "0 - Konec\n"
           << "Volba: ";
}

int main(){
    ofstream soubor("operace.txt");

    if(!soubor){
        cout << "Soubor se nepodarilo otevrit.\n";
        return 0;
    }

    Spravce spravce(soubor);
    int volba;

    do{
        menu(soubor);
        cin >> volba;

        soubor << volba << '\n';

        if(cin.fail()){
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Neplatna volba.\n";
            soubor << "Neplatna volba.\n";
            continue;
        }

        switch (volba){
        case 1:
            spravce.pridatKvadr();
            break;
        case 2:
            spravce.pridatValec();
            break;
        case 3:
            spravce.zobrazitVse();
            break;
        case 4:
            spravce.zobrazitSoucet();
            break;
        case 5:
            spravce.rusitVsechny();
            break;
        case 0:
            cout << "Konec programu.\n";
            soubor << "Konec programu.\n";
            break;
        default:
            cout << "Neplatna volba.\n";
            soubor << "Neplatna volba.\n";
        }
    }while(volba != 0);

    soubor.close();
    return 0;
}