#include <iostream>
using namespace std;

class Point2D
{
private:
	int x,y;
	static int pointCount;

public:
	//С параметрами
	Point2D(int Px, int Py) {
		x = Px;
		y = Py;
		pointCount++;
		cout << "Конструктор с параметрами. Точка: (" << x << ";" << y << ")" << endl;
	}
	//Копирования
	Point2D(const Point2D& other) {
		x = other.x;
		y = other.y;
		pointCount++;
		cout << "Конструктор копирования. Точка: (" << other.x << ";" << other.y << ")" << endl;
	}

	static int getPointCount() {
		return pointCount;
	}
};

int Point2D::pointCount = 0;

int main()
{
	setlocale(LC_ALL, "Russian");
	Point2D Point1(56,65);
	Point2D Point2(Point1);
	Point2D Point3 = Point2;

	cout << "Точек: " << Point2D::getPointCount() << endl;
	
}
