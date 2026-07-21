#ifndef PLACEMENT_TPP
#define PLACEMENT_TPP

template <typename T>
FixedVector<T>::FixedVector(std::size_t capacity) : capacity(capacity), size(0) 
{
    this->items = static_cast<T*>(::operator new(capacity * sizeof(T)));
}

template <typename T>
FixedVector<T>::~FixedVector() 
{
    for (std::size_t i = 0; i < this->size; i++) this->items[i].~T();
    ::operator delete(items);
}

template <typename T>
void FixedVector<T>::PushBack(const T& value)
{
    if (size > capacity) throw std::runtime_error("Invalid size!"); 
    new(&items[this->size]) T(value);
    this->size++;
}

template <typename T>
void FixedVector<T>::PopBack()
{ 
    if (this->size == 0) throw std::runtime_error("Object is empty!");
    items[this->size].~T();
    this->size--;
}


template <typename T>
T& FixedVector<T>::operator[](std::size_t index)
{
    if (index >= this->size) throw std::runtime_error("Invalid index!");
    return this->items[index];
}

template <typename T>
const T& FixedVector<T>::operator[](std::size_t index) const
{
    if (index >= this->size) throw std::runtime_error("Invalid index!");
    return this->items[index];
}

template <typename T>
std::size_t FixedVector<T>::Size() const
{
    return this->size;
}

template <typename T>
std::size_t FixedVector<T>::Capacity() const
{
    return this->capacity;
}

#endif