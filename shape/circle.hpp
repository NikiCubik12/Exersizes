#ifndef CIRCLE_HPP
#define CIRCLE_HPP
#include "shape.hpp"

class Circle : public Shape
{
    private:
    int radius;
    int center_x;
    int center_y;

    public:
    Circle();
    Circle(int radius, int center_x, int center_y);
    Circle(const Circle& other);
    ~Circle();

    double area() override;
    double perimeter() override;
    void draw() override;
    void move(int x_user, int y_user) override;
};

#endif