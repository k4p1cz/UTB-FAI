#include <iostream>
#include <cmath>

using namespace std;

class Point {
private:
	double x, y;    
public:
	Point(double x = 0, double y = 0): x(x), y(y){}
	~Point(){}
    void set(double newX, double newY) {
        x = newX;
        y = newY;
    }
    friend double distanceTo(const Point& a, const Point& b);
};

double distanceTo(const Point& a, const Point& b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

class Triangle {
private:
	Point first, second, third;
public:
	Triangle(Point first, Point second, Point third): first(first), second(second), third(third){}
	~Triangle(){}

	bool isValid() const{
		double sideA = distanceTo(first, second);
		double sideB = distanceTo(second, third);
		double sideC = distanceTo(third, first);
		
        if(sideA + sideB <= sideC) return false;
        if(sideA + sideC <= sideB) return false;
        if(sideB + sideC <= sideA) return false;
        return true;
	}

	double getPerimeter() const{
		return distanceTo(first, second) + distanceTo(second, third) + distanceTo(third, first);
	}
    friend double getArea(const Triangle& triangle);

};
double getArea(const Triangle& triangle){
    double sideA = distanceTo(triangle.first, triangle.second);
    double sideB = distanceTo(triangle.second, triangle.third);
    double sideC = distanceTo(triangle.third, triangle.first);

    double s = (sideA + sideB + sideC) / 2;

    return sqrt(s * (s - sideA) * (s - sideB) * (s - sideC));
}

int main(){
	Point first, second, third;
	double firstX, firstY, secondX, secondY, thirdX, thirdY;

	cout << "Zadejte souradnice prvniho bodu (x y): ";
	cin >> firstX >> firstY;
	first.set(firstX, firstY);
	cout << "Zadejte souradnice druheho bodu (x y): ";
	cin >> secondX >> secondY;
	second.set(secondX, secondY);
	cout << "Zadejte souradnice tretiho bodu (x y): ";
	cin >> thirdX >> thirdY;
	third.set(thirdX, thirdY);

	Triangle triangle(first, second, third);

	if (!triangle.isValid()) {
		cout << "Zadane body netvori trojuhelnik.\n";
		return 0;
	}

	cout << "Obvod: " << triangle.getPerimeter() << '\n';
	cout << "Obsah: " << getArea(triangle) << '\n';

    // testovano na 0 0, 3 0, 0 4

	return 0;
}
