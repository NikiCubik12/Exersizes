#ifndef SHAPE_HPP
#define SHAPE_HPP

class Shape
{
    public:
    virtual ~Shape() = default;
    virtual double area() = 0;
    virtual double perimeter() = 0;
    virtual void draw() = 0;
    virtual void move(int x_user, int y_user) = 0;
};

#endif