#ifndef EMPLOYEES_HPP
#define EMPLOYEES_HPP
#include <string>

struct Hourly {int hours; int rate;};
struct Salary {int month_salary;};
struct Piecework {int count; int price;};

union TypePayment {Hourly h; Salary s; Piecework p;};

class Employees
{
    private:
    std::string FIO[3] {};
    TypePayment type;
    int DataPayment;
     
    public:
    Employees();
    Employees(std::string fio[3], const TypePayment& type, int data);
    Employees(const Employees& other);
    ~Employees();
    
    int Calculate();
    void Print();
    
    void PrintListOfEmployees(Employees* employees, int size);
    Employees& MaxPayment(Employees* employees, int size);
    void SortEmployees(Employees* employees, int size);
};

#endif

