#ifndef FUNCTIONAL_TPP
#define FUNCTIONAL_TPP

template <class T>
Option<T>::Option(const T& value) : HasValue(true) 
{
    new (&v.val) T(value);
}

template <class T>
Option<T>::Option(const Option& other) : HasValue(other.HasValue) 
{
    new (&v.val) T(other.v.val);
}

template <class T>
Option<T>::~Option() 
{ 
    if (HasValue) v.val.~T(); 
    HasValue = false; 
}

template <class T>
Option<T>& Option<T>::operator=(Option other) 
{
    if (this != &other) 
    {
        v.val.~T();
        HasValue = other.HasValue;
        if (HasValue) new (&v.val) T(other.v.val);
    }
    return *this;
}

template <class T>
bool Option<T>::IsSome()  
{
    return HasValue; 
}

template <class T>
bool Option<T>::IsNone()  
{ 
    return !HasValue; 
}

template <class T>
T Option<T>::GetValue()  
{
    if (!HasValue) 
        throw std::runtime_error("Ошибка: Option не содержит значения");
    return v.val;
}

template <class T>
T Option<T>::GetValueOrDefault(T defaultValue)  
{
    return HasValue ? v.val : defaultValue;
}

template <class T>
template <class R>
Option<R> Option<T>::Map(R (*func)(T))  
{
    if (!HasValue || !func) return Option<R>();
    return Option<R>(func(v.val));
}

template <class T>
Option<T> Option<T>::Where(bool (*predicate)(T))  {
    if (!HasValue || !predicate) return Option<T>();
    return predicate(v.val) ? *this : Option<T>();
}

template <class T>
T Option<T>::OrElse(T defaultValue)  {
    return HasValue ? v.val : defaultValue;
}

#endif