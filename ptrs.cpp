#include <iostream>
#include <stdexcept>
#include <memory>
#include <type_traits>

template <typename T>
class UniquePtr
{
    private:
    T* data;

    public:
    UniquePtr() : data(nullptr) {}
    UniquePtr(T* data) : data(data) {}
    UniquePtr(const UniquePtr& other) = delete; 
    UniquePtr(UniquePtr&& other) : data(std::move(other.data)) {other.data = nullptr;}
    UniquePtr& operator=(const UniquePtr& other) = delete;
    UniquePtr& operator=(UniquePtr&& other)
    {
        if (this == &other) return *this;
        this->data = other.data;
        other.data = nullptr;
        return *this;
    } 
    T& operator*() const
    { 
        if (!this->data) throw std::runtime_error("Data is void!");
        return *this->data;
    }
    T* operator->() const
    {
        if (!this->data) throw std::runtime_error("Data is void!");
        return this->data;
    }
    T* Get() const noexcept
    {
        return this->data;
    }
    T* Release() noexcept
    {
        T* ptr = this->data;
        this->data = nullptr;
        return ptr;
    }
    void Reset() 
    {
        delete this->data;
    }
    ~UniquePtr() 
    {
        delete this->data;
    }
};

template <typename T, typename... Args>
UniquePtr<T> MakeUnique(Args&&... args)  
{
    T* ptr = new T(std::forward<Args>(args)...);
    UniquePtr<T> pointer = ptr;
    return pointer;
}

template <typename T>
class SharedPtr
{
    private:
    T* data;
    std::size_t* referenceCount;

    public:
    SharedPtr() : data(nullptr), referenceCount(nullptr) {}
    SharedPtr(T* data) : data(data), referenceCount(new std::size_t(1)) {}
    // SharedPtr(T* data) : data(data) 
    // {
    //     this->referenceCount = new std::size_t(1);
    // }

    SharedPtr(const SharedPtr& other) : data(other.data), referenceCount(other.referenceCount)
    {
        if (this->referenceCount) (*this->referenceCount)++;
    }

    // template <typename U>
    // requires std::is_convertible<U*, T*> SharedPtr(const SharedPtr<U>& other) : data(other.data), referenceCount(other.referenceCount) 
    // {
    //     if (this->referenceCount) (*this->referenceCount)++;
    // }

    SharedPtr(SharedPtr&& other) : data(std::move(other.data)), referenceCount(std::move(other.data)) {other.data = nullptr; other.referenceCount = nullptr;}
    SharedPtr& operator=(const SharedPtr& other)
    {
        this->data = other.data;
        this->referenceCount = other.referenceCount;
        if (this->referenceCount) (*this->referenceCount)++;
        return *this;
    }
    SharedPtr& operator=(SharedPtr&& other)
    {
        this->data = other.data;
        this->referenceCount = other.referenceCount;
        other.data = nullptr; 
        other.referenceCount = nullptr;
        return *this;
    }
    T& operator*() const 
    {
        if (!this->data) throw std::runtime_error("Data is void!");
        return *data;
    }
    T* operator->() const noexcept
    {
        return this->data;
    }
    T* Get() const noexcept
    {
        return this->data;
    }
    std::size_t UseCount() const 
    {
        return *this->referenceCount;
    }
    ~SharedPtr() 
    {
        (*this->referenceCount)--;
        if (this->data && this->referenceCount && (*this->referenceCount) == 0) 
        {
            delete this->data; 
            delete this->referenceCount; 
        }
    }
};

template <typename T, typename... Args>
SharedPtr<T> MakeShared(Args&&... args)
{
    T* ptr = new T(std::forward<Args>(args)...);
    SharedPtr<T> pointer = ptr;
    return pointer;
}