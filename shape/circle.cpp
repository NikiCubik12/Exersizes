#include <iostream>
#include "circle.hpp"

Circle::Circle() : radius(0), center_x(0), center_y(0) {}
Circle::Circle(int radius, int center_x, int center_y) : radius(radius), center_x(center_x), center_y(center_y) {}
Circle::Circle(const Circle& other) : radius(other.radius), center_x(other.center_x), center_y(other.center_y) {}
Circle::~Circle() {}

double Circle::area() {return 3.14 * this->radius * this->radius;}
double Circle::perimeter() {return 2 * 3.14 * this->radius;}
void Circle::draw() 
{
    std::cout << "Info about circle" << std::endl;
    std::cout << "Center X: " << this->center_x << std::endl;
    std::cout << "Center Y: " << this->center_y << std::endl;
    std::cout << "Radius: " << this->radius << std::endl;
    std::cout << "Area: " << this->area() << std::endl;
    std::cout << "Perimeter: " << this->perimeter() << std::endl;
}
void Circle::move(int x_user, int y_user)
{
    this->center_x = x_user; this->center_y = y_user;
    std::cout << "Circle has moved by X: " << this->center_x << std::endl;
    std::cout << "Circle has moved by Y: " << this->center_y << std::endl;
}