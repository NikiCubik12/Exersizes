#include <iostream>
#include "employees.hpp"

Employees::Employees() : FIO{"", "", ""}, DataPayment(0) 
{
    type.h.hours = 0; 
    type.h.rate = 0;
}

Employees::Employees(std::string fio[3], const TypePayment& type, int data) : FIO {fio[0], fio[1], fio[2]}, type(type), DataPayment(data) {}

Employees::Employees(const Employees& other) : FIO{other.FIO[0], other.FIO[1], other.FIO[2]}, type(other.type), DataPayment(other.DataPayment) {}

Employees::~Employees() {}

int Employees::Calculate()
{
    switch (DataPayment)
    {
        case 1:
            return type.h.hours * type.h.rate;
            break;
        case 2:
            return type.s.month_salary;
            break;
        case 3:
            return type.p.count * type.p.price;
            break;
    }
}

void Employees::Print()
{
    std::cout << "ФИО работника: " << FIO[0] << " " << FIO[1] << " " << FIO[2] << std::endl;

    switch (DataPayment)
    {
        case 1:
            std::cout << "Почасовая" << std::endl;
            std::cout << "Часы: " << type.h.hours << " часов" << std::endl;
            std::cout << "Ставка: " << type.h.rate << " руб/ч" << std::endl;
            break;
        case 2:
            std::cout << "Оклад" << std::endl;
            std::cout << "В месяц: " << type.s.month_salary << " рублей" << std::endl;
            break;
        case 3:
            std::cout << "Сдельная" << std::endl;
            std::cout << "Изделий: " << type.p.count << std::endl;
            std::cout << "Цена за штуку: " << type.p.price << std::endl;
            break;
    }
    std::cout << "Зарплата работника: " << this->Calculate() << " рублей" << std::endl;
}

void Employees::PrintListOfEmployees(Employees* employees, int size)
{
    std::cout << "Общий список работников" << std::endl;
    for (int i = 0; i < size; i++) 
        employees[i].Print();
}

Employees& Employees::MaxPayment(Employees* employees, int size)
{
    Employees* max = employees;
    for (int i = 0; i < size; i++)
        if (max->Calculate() < employees[i].Calculate()) max = &employees[i];
    return *max;
}

void Employees::SortEmployees(Employees* employees, int size)
{
    for (int i = 1; i < size; i++) 
    {
        Employees* key = &employees[i];
        int j = i - 1;
        while (j >= 0 && employees[j].Calculate() > key->Calculate()) 
        {
            employees[j + 1] = employees[j];
            j--;
        }
        employees[j + 1] = *key;
    }
    PrintListOfEmployees(employees, size);
}