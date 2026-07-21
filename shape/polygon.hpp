#ifndef POLYGON_HPP
#define POLYGON_HPP
#include "shape.hpp"

class Polygon : public Shape
{
    private:
    int* points;
    int count;

    public:
    Polygon();
    Polygon(int* points);
    Polygon(const Polygon& other);
    ~Polygon();

    double area() override;
    double perimeter() override;
    void draw() override;
    void move() override;
};


#endif