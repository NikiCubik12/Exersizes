#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP
#include "shape.hpp"

class Rectangle : public Shape
{
    private:
    int length;
    int width;

    public:
    Rectangle();
    Rectangle(int length, int width);
    Rectangle(const Rectangle& other);
    ~Rectangle();

    double area() override;
    double perimeter() override;
    void draw() override;
    void move() override;
};


#endif