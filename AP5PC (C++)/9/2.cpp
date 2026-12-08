#include <iostream>
#include <ctime>

using namespace std;

class Matice{
private:
	static const int MAX = 100;
	int hodnoty[MAX][MAX];
	int pocetRadku;
	int pocetSloupcu;

public:
	Matice(int radky, int sloupce, int minimum, int maximum): pocetRadku(radky), pocetSloupcu(sloupce){
		for (int i = 0; i < pocetRadku; i++){
			for (int j = 0; j < pocetSloupcu; j++){
				hodnoty[i][j] = rand() % (maximum - minimum + 1) + minimum;
			}
		}
	}

	Matice operator+(const Matice druha) const{
		Matice vysledek(pocetRadku, pocetSloupcu, 0, 0);
		for (int i = 0; i < pocetRadku; ++i){
			for (int j = 0; j < pocetSloupcu; ++j) {
				vysledek.hodnoty[i][j] = hodnoty[i][j] + druha.hodnoty[i][j];
			}
		}
		return vysledek;
	}

	Matice operator-(const Matice druha) const{
		Matice vysledek(pocetRadku, pocetSloupcu, 0, 0);
		for (int i = 0; i < pocetRadku; ++i){
			for (int j = 0; j < pocetSloupcu; ++j){
				vysledek.hodnoty[i][j] = hodnoty[i][j] - druha.hodnoty[i][j];
			}
		}
		return vysledek;
	}

	Matice operator++(){
		for (int i = 0; i < pocetRadku; ++i) {
			for (int j = 0; j < pocetSloupcu; ++j) {
				++hodnoty[i][j];
			}
		}
		return *this;
	}

	Matice operator--(){
		for (int i = 0; i < pocetRadku; ++i){
			for (int j = 0; j < pocetSloupcu; ++j) {
				--hodnoty[i][j];
			}
		}
		return *this;
	}

	friend ostream& operator<<(ostream& vystup, const Matice matice){
		for (int i = 0; i < matice.pocetRadku; ++i){
			for (int j = 0; j < matice.pocetSloupcu; ++j){
				vystup << matice.hodnoty[i][j] << ' ';
			}
			vystup << '\n';
		}
		return vystup;
	}
};

int main(){
    srand(time(0));
	int radky, sloupce, minimum, maximum;

	cout << "Zadejte pocet radku a sloupcu: ";
	cin >> radky >> sloupce;
	cout << "Zadejte minimum a maximum nahodnych hodnot: ";
	cin >> minimum >> maximum;

	if(radky <= 0 || radky > 100 || sloupce <= 0 || sloupce > 100 || minimum > maximum){
		cout << "Neplatne zadane hodnoty.\n";
		return 0;
	}

	Matice prvni(radky, sloupce, minimum, maximum);
	Matice druha(radky, sloupce, minimum, maximum);
	Matice treti = prvni + druha;

	++prvni;
	--druha;
	Matice ctvrta = prvni - druha;

	cout << "Prvni matice po inkrementaci:\n" << prvni;
	cout << "Druha matice po dekrementaci:\n" << druha;
	cout << "Soucet puvodnich matic:\n" << treti;
	cout << "Rozdil upravenych matic:\n" << ctvrta;

	return 0;
}
