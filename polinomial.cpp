#include <iostream>
#include <vector>
#include <cmath>

template <typename T>
class Polinomial
{ 
    private:
    std::vector<T> coeffs;

    public:
    Polinomial() : coeffs() {}
    Polinomial(const std::vector<T>& coeffs) : coeffs(coeffs) {}
    bool operator==(const Polinomial<T>& other) {return this->coeffs == other.coeffs;}
    bool operator!=(const Polinomial<T>& other) {return this->coeffs != other.coeffs;}
    Polinomial operator+(Polinomial<T> other) 
    {
        Polinomial res;
        T* p1 = this->coeffs.data(); 
        T* p2 = other.coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++) 
            for (int j = 0 ; j < other.coeffs.size(); j++)
                if (i == j) res.coeffs.push_back(p1[i] + p2[j]);
        return res;
    }
    Polinomial operator+(T value) 
    {
        Polinomial res;
        T* p1 = this->coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++)
            i < this->coeffs.size()-1 ? res.coeffs.push_back(p1[i]) : res.coeffs.push_back(p1[i] + value);
        return res;
    }
    Polinomial operator-(const Polinomial<T>& other) const
    {
        Polinomial res;
        T* p1 = this->coeffs.data(); T* p2 = other.coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++) 
            for (int j = 0 ; j < other.coeffs.size(); j++)
                if (i == j) res.coeffs.push_back(p1[i] - p2[j]);
        return res;
    }
    Polinomial operator-(T value) 
    {
        Polinomial res;
        T* p1 = this->coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++)
            i < this->coeffs.size()-1 ? res.coeffs.push_back(p1[i]) : res.coeffs.push_back(p1[i] - value);
        return res;
    }
    Polinomial operator*(Polinomial<T> other) 
    {
        Polinomial res;
        T* p1 = this->coeffs.data(); T* p2 = other.coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++) 
            for (int j = 0 ; j < other.coeffs.size(); j++)
                if (i == j) res.coeffs.push_back(p1[i] * p2[j]);
        return res;
    }
    Polinomial operator*(T value) 
    {
        Polinomial res;
        T* p1 = this->coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++)
            i < this->coeffs.size()-1 ? res.coeffs.push_back(p1[i]) : res.coeffs.push_back(p1[i] * value);
        return res;
    }
    Polinomial& operator+=(Polinomial<T> other)
    {
        T* p1 = this->coeffs.data();
        T* p2 = other.coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++)
            for (int j = 0; j < other.coeffs.size(); j++)
                if (i == j) p1[i] += p2[j];
        return *this;
    }
    Polinomial& operator+=(T value)
    {
        T* ptr = this->coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++) if (i == this->coeffs.size()-1) ptr[i] += value;
        return *this;
    }
    Polinomial& operator-=(Polinomial<T> other)
    {
        T* p1 = this->coeffs.data();
        T* p2 = other.coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++)
            for (int j = 0; j < other.coeffs.size(); j++)
                if (i == j) p1[i] -= p2[j];
        return *this;
    }
    Polinomial& operator-=(T value)
    {
        T* ptr = this->coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++) if (i == this->coeffs.size()-1) ptr[i] -= value;
        return *this;
    }
    Polinomial& operator*=(Polinomial<T> other)
    {
        T* p1 = this->coeffs.data();
        T* p2 = other.coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++)
            for (int j = 0; j < other.coeffs.size(); j++)
                if (i == j) p1[i] *= p2[j];
        return *this;
    }
    Polinomial& operator*=(T value)
    {
        T* ptr = this->coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++) if (i == this->coeffs.size()-1) ptr[i] *= value;
        return *this;
    }
    T& operator[](T value)
    {
        T* ptr = this->coeffs.data();
        return ptr[value];
    }
    T operator()(T x) 
    {
        T sum {}; T* ptr = this->coeffs.data();
        for (int i = 0; i < this->coeffs.size(); i++) sum += ptr[i] * static_cast<T>(std::pow(x, this->coeffs.size()-1-i));
        return sum;
    }
    std::size_t Degree() const {return this->coeffs.size() != 0 ? this->coeffs.size()-1 : -1;}
    std::ostream& operator<<(std::ostream& out) 
    {
        std::size_t deg = this->Degree();
        for (auto it = this->coeffs.begin(); it != this->coeffs.end(); ++it) 
        {
            if (it != this->coeffs.end()-1)
            {
                if (*it == 0) std::cout << "";
                else if (*it == 1) std::cout << "x^" << deg << " + ";
                else 
                {
                    if (deg == 1) std::cout << *it << "x" << " + ";
                    else std::cout << *it << "x^" << deg << " + ";
                }
            }
            else 
            {
                std::cout << *it << std::endl;
            }
            deg--;
        }
    }
};

int main()
{
    Polinomial<int> p1({1, 0, 3, 4, 2, 6});
    p1 << std::cout;
    return 0;
}