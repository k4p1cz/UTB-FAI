#include <iostream>

using namespace std;

class Pears;

class Apples {
private:
	int purchased, sold;

public:
	Apples(int purchased, int sold): purchased(purchased), sold(sold){}
	~Apples(){}

	friend void print(const Apples& apples, const Pears& pears);
};

class Pears {
private:
	int purchased, sold;

public:
	Pears(int purchased, int sold): purchased(purchased), sold(sold){}
	~Pears(){}

	friend void print(const Apples& apples, const Pears& pears);
};

void print(const Apples& apples, const Pears& pears){
	int appleStock = apples.purchased - apples.sold;
	int pearStock = pears.purchased - pears.sold;

	cout << "Jablek ve skladu: " << appleStock << '\n';
	cout << "Hrusek ve skladu: " << pearStock << '\n';
	cout << "Celkem ovoce ve skladu: " << appleStock + pearStock << '\n';
}

int main(){
	int applesPurchased, applesSold, pearsPurchased, pearsSold;

	cout << "Zadejte pocet koupenych a prodanych jablek: ";
	cin >> applesPurchased >> applesSold;
	cout << "Zadejte pocet koupenych a prodanych hrusek: ";
	cin >> pearsPurchased >> pearsSold;

	Apples apples(applesPurchased, applesSold);
	Pears pears(pearsPurchased, pearsSold);

	print(apples, pears);

	return 0;
}
