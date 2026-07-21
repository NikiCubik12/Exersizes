#ifndef PLACEMENT_HPP
#define PLACEMENT_HPP

template <typename T>
class FixedVector
{
    private:
        T* items;
        std::size_t size;
        std::size_t capacity;

    public:
        FixedVector(std::size_t capacity);
        ~FixedVector();

        void PushBack(const T& value);
        void PopBack();

        T& operator[](std::size_t index);
        const T& operator[](std::size_t index) const;

        std::size_t Size() const;
        std::size_t Capacity() const;
};

#include "placement.tpp"

#endif