#include <cmath>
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

	void display() const{
		if(visible){
			cout << "Bod je viditelny: (" << getX() << ", " << getY() << ")\n";
		}
	}

    bool isVisible() const{
        return visible;
    }

	void show(){
		visible = true;
		cout << "Bod byl zobrazen.\n";
	}

	void hide(){
		visible = false;
		cout << "Bod byl skryt.\n";
	}

	void translate(double offsetX, double offsetY){
		setCoordinates(getX() + offsetX, getY() + offsetY);
	}

	void rotate(double angleDegrees){
		constexpr double pi = 3.14159;
		const double angleRadians = angleDegrees * pi / 180.0;
		const double oldX = getX();
		const double oldY = getY();
		const double newX = oldX * cos(angleRadians) - oldY * sin(angleRadians);
		const double newY = oldX * sin(angleRadians) + oldY * cos(angleRadians);
		setCoordinates(newX, newY);
	}

	void shear(double shearX, double shearY){
		const double oldX = getX();
		const double oldY = getY();
		setCoordinates(oldX + shearX * oldY, oldY + shearY * oldX);
	}

	void reflect(int axis){
		if(axis == 1){
			setCoordinates(getX(), -getY());
		}else if (axis == 2){
			setCoordinates(-getX(), getY());
		}else{
			setCoordinates(-getX(), -getY());
		}
	}
};

int main(){
	double initialX;
	double initialY;

	cout << "Zadejte pocatecni souradnici x: ";
	cin >> initialX;
	cout << "Zadejte pocatecni souradnici y: ";
	cin >> initialY;

	Point point(initialX, initialY);
	int choice = 0;

	do{
		cout << "\n--- Transformace bodu ---\n"
				  << "1. Zobrazit souradnice\n";
        point.isVisible() ? cout << "2. Skryt bod\n" : cout << "2. Zobrazit bod\n";
		cout << "3. Posunout bod\n"
				  << "4. Otocit bod kolem pocatku\n"
				  << "5. Zkosit bod\n"
				  << "6. Zrcadlit bod\n"
				  << "0. Konec\n"
				  << "Vyberte akci: ";

		cin >> choice;

		double firstValue;
		double secondValue;
		switch (choice){
		case 1:
			point.display();
			break;
		case 2:
            if(point.isVisible()){
                point.hide();
            }else{
                point.show();
            }
			break;
		case 3:
			cout << "Zadejte posun dx: ";
			cin >> firstValue;
			cout << "Zadejte posun dy: ";
			cin >> secondValue;
			point.translate(firstValue, secondValue);
			point.display();
			break;
		case 4:
			cout << "Zadejte uhel otoceni ve stupnich: ";
			cin >> firstValue;
			point.rotate(firstValue);
			point.display();
			break;
		case 5:
			cout << "Zadejte koeficient zkosení x: ";
			cin >> firstValue;
			cout << "Zadejte koeficient zkosení y: ";
			cin >> secondValue;
			point.shear(firstValue, secondValue);
			point.display();
			break;
		case 6: {
			int axis;
			cout << "Zrcadlit podle: 1. osy x, 2. osy y, 3. pocatku\nVyberte: ";
			cin >> axis;
			point.reflect(axis);
			point.display();
			break;
		}
		case 0:
			cout << "Program ukoncen.\n";
			break;
		}
	}while (choice != 0);

	return 0;
}
