#include <iostream>

using namespace std;

class Position{
private:
	double x;
	double y;

public:
	Position(double initialX, double initialY) : x(initialX), y(initialY) {}

	double getX() const{
		return x;
	}

	double getY() const{
		return y;
	}

	void setCoordinates(double newX, double newY){
		x = newX;
		y = newY;
	}
};

class Point : public Position{
private:
	bool visible;

public:
	Point(double initialX, double initialY) : Position(initialX, initialY), visible(true) {}

	virtual void display() const{
		if(visible){
			cout << "Bod je viditelny: (" << getX() << ", " << getY() << ")\n";
		}
	}

	bool isVisible() const{
		return visible;
	}

	void show(){
		visible = true;
	}

	void hide(){
		visible = false;
	}
};

class Circle : public Point{
private:
	double radius;

public:
	Circle(double initialX, double initialY, double initialRadius): Point(initialX, initialY), radius(initialRadius) {}

	void display() const override{
		if(isVisible()){
			cout << "Kruh je viditelny: stred (" << getX() << ", " << getY() << "), polomer " << radius << "\n";
		}
	}

	void setRadius(double newRadius){
		radius = newRadius;
	}

	void increaseRadius(double amount){
		radius += amount;
	}

	void decreaseRadius(double amount){
		radius -= amount;
	}
};

int main(){
	double pointX;
	double pointY;
	double circleX;
	double circleY;
	double circleRadius;

	cout << "Zadejte souradnici x bodu: ";
	cin >> pointX;
	cout << "Zadejte souradnici y bodu: ";
	cin >> pointY;
	cout << "Zadejte souradnici x stredu kruhu: ";
	cin >> circleX;
	cout << "Zadejte souradnici y stredu kruhu: ";
	cin >> circleY;
	cout << "Zadejte polomer kruhu: ";
	cin >> circleRadius;

	Point point(pointX, pointY);
	Circle circle(circleX, circleY, circleRadius);
	int choice = 0;

	do{
		cout << "\n--- Sprava bodu a kruhu ---\n";
		point.isVisible() ? cout << "1. Skryt bod\n" : cout << "1. Zobrazit bod\n";
		circle.isVisible() ? cout << "2. Skryt kruh\n" : cout << "2. Zobrazit kruh\n";
		cout << "3. Zobrazit oba objekty\n"
		 << "4. Zmenit souradnice bodu\n"
		 << "5. Zmenit souradnice stredu kruhu\n"
		 << "6. Zmenit polomer kruhu\n"
		 << "7. Zvetsit polomer kruhu\n"
		 << "8. Zmensit polomer kruhu\n"
		 << "0. Konec\n"
		 << "Vyberte akci: ";
		cin >> choice;

		double newX;
		double newY;
		double amount;
		switch (choice){
		case 1:
            if(point.isVisible()) {
                point.hide();
            } else {
                point.show();
            }
			point.display();
			break;
		case 2:
            if(circle.isVisible()) {
                circle.hide();
            } else {
                circle.show();
            }
			circle.display();
			break;
		case 3:
			point.display();
			circle.display();
			break;
		case 4:
			cout << "Zadejte novou souradnici x bodu: ";
			cin >> newX;
			cout << "Zadejte novou souradnici y bodu: ";
			cin >> newY;
			point.setCoordinates(newX, newY);
			point.display();
			break;
		case 5:
			cout << "Zadejte novou souradnici x stredu kruhu: ";
			cin >> newX;
			cout << "Zadejte novou souradnici y stredu kruhu: ";
			cin >> newY;
			circle.setCoordinates(newX, newY);
			circle.display();
			break;
		case 6:
			cout << "Zadejte novy polomer kruhu: ";
			cin >> amount;
			circle.setRadius(amount);
			circle.display();
			break;
		case 7:
			cout << "O kolik zvetsit polomer: ";
			cin >> amount;
			circle.increaseRadius(amount);
			circle.display();
			break;
		case 8:
			cout << "O kolik zmensit polomer: ";
			cin >> amount;
			circle.decreaseRadius(amount);
			circle.display();
			break;
		case 0:
			cout << "Program ukoncen.\n";
			break;
		}
	}while(choice != 0);

	return 0;
}
