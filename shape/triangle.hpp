#ifndef TRIANGLE_HPP
#define TRIANGLE_HPP
#include "shape.hpp"

class Triangle : public Shape
{
    private:
    int length;
    int width;

    public:
    Triangle();
    Triangle(int length, int width);
    Triangle(const Triangle& other);
    ~Triangle();

    double area() override;
    double perimeter() override;
    void draw() override;
    void move() override;
};

#endif