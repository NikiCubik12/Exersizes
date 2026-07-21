#ifndef FUNCTIONAL_HPP
#define FUNCTIONAL_HPP

template <class T>
class Option 
{
    private:
    // T* value;
    // alignas(T) unsigned char value[sizeof(T)]; 
    union value {char a; T val;};
    value v;
    bool HasValue;
    
    public:
    Option() = default;
    Option(const T& value);
    Option(const Option& other);
    ~Option();
    Option& operator=(Option other);
    
    bool IsSome();
    bool IsNone();
    T GetValue();
    T GetValueOrDefault(T defaultValue) ;
    
    template <class R>
    Option<R> Map(R (*func)(T)) ;
    
    Option<T> Where(bool (*predicate)(T)) ;
    T OrElse(T defaultValue) ;
};

#include "Functional.tpp"

#endif