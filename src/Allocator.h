#pragma once

#include <memory>
#include <new>
#include <cstddef>
#include <utility>
#include <limits>

template<typename T>
class Allocator
{
public:
    using value_type = T;

    Allocator() = default;

    T* allocate(size_t n)
    {
        if (n > std::numeric_limits<std::size_t>::max() / sizeof(T))
        {
            throw std::bad_array_new_length{};
        }

        return static_cast<T*>(::operator new(n * sizeof(T)));
    }

    void deallocate(T* ptr, size_t n)
    {
        ::operator delete(ptr);
    }

    void destroy(T* ptr)
    {
        ptr->~T();
    }

    template<typename U, typename... Args>
    void construct(U* ptr, Args&&... args)
    {
        new (ptr) U(std::forward<Args>(args)...);
    }
};