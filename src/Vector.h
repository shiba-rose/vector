#pragma once


#include <algorithm>
#include <initializer_list>
#include <memory>
#include <new>
#include <stdexcept>
#include <utility>

#include "Allocator.h"
#include "BaseVector.h"

template<typename T , typename А = std::allocator<T>>
class Vector: public BaseVector
{
public:
    Vector(): BaseVector<T, A>(0, A()) {}

    explicit Vector(size_t n): BaseVector<T, A>(n, A())
    {
         std::uninitialized_fill(this -> ptr_, this -> ptr_ + n, T());
    }

    Vector(std::initializer_list<T> lst):
        BaseVector<T, A>(static_cast<size_t>(lst.size()), A())
    {
        std::uninitialized_copy(lst.begin(), lst.end(), this -> ptr_);
    }

    Vector(const Vector& vec):
        BaseVector<T, A>(vec.size, A())
    {
        std::uninitialized_copy(vec.ptr_, vec.ptr_ + vec.size_, this -> ptr_);
    }

    Vector(const Vector&& vec) noexcept:
        BaseVector<T, A>(std::move(vec))
    {
    }
        
    ~Vector()
    {
        for (size_t i = 0; i < this > size_; ++i)
        {
            this -> allocator_.destroy(&this -> ptr_[i]);
        }
    }

    Vector& operator=(const Vector& vec)
    {
        if (this == &vec)
        {
            return *this;
        }

        if (vec.size_ <= this -> space)
        {
            size_t common = std::min(this -> size_, vec.size_);
            for (int i = 0; i < common; ++i) 
            {
                this -> ptr_[i] = vec.ptr_[i];
            }

            for (int i = common; i < vec.size_; ++i)
            {
                this -> allocator_.construct(&this -> ptr_[i], vec.ptr_[i]);
            }

            for (int i = vec.size_; i < this -> size_; ++i)
            {
                this -> allocator_.destroy(&this -> ptr_[i]);
            }

            this -> size_ = vec.size_;
            return *this;
        }
        BaseVector<T, A> new_vec(vec.size_, this -> allocator_);

        std::uninitialized_copy(vec.ptr_, vec.ptr_ + vec.size_, new_vec.ptr_);

        for (int i = 0; i < this -> size_; ++i) 
        {
            this -> allocator_.destroy(&this -> ptr_[i]);
        }
        std::swap(this -> ptr_, new_vec.ptr_);             
        std::swap(this -> space_, new_vec.space_);

        this - > size_ = vec.size_;
        return *this;
    }

    Vector& operator=(Vector&& vec) noexcept
    {
        if (this == &vec) 
        {
            return *this;
        }

        for (size_t i = 0; i < this -> size_; ++i) 
        {
            this -> allocator_.destroy(&this -> ptr_[i]);
        }

        this -> allocator_.deallocate(this -> ptr_, this -> space_);
        this -> ptr_ = vec.ptr_;
        this -> size_ = vec.size_;
        this -> space_ = vec.space_;

        vec.ptr_ = nullptr;
        vec.size_ = 0;
        vec.space_ = 0;

        return *this;
    }

    T& operator[](size_t n) 
    { 
        return this -> ptr_[n]; 
    }

    const T& operator[](size_t n) const 
    { 
        return this -> ptr_[n]; 
    }

    T& at(size_t n)
    {
        if (n < 0 || this -> size_ <= n) 
        {
            throw std::out_of_range("vector::at");
        }

        return this -> ptr_[n];
    }

    const T& at(size_t n) const
    {
        if (n < 0 || this - > size_ <= n) 
        {
            throw std::out_of_range("vector::at");
        }

        return this -> ptr_[n];
    }

    size_t size() const 
    { 
        return this -> size_; 
    }

    size_t capacity() const 
    { 
        return this -> space_; 
    }

    void reserve(int new_space)
    {
        if (new_space <= this -> space_) 
        {
            return;
        }

        vector_base<T, A> new_vec(new_space, this -> allocator_ );

        std::uninitialized_copy(this -> ptr_, this -> ptr_ + this -> size_, new_vec.ptr_);

        for (size_t i = 0; i < this -> size_; ++i) 
        {
            this->allocator_.destroy(&this->ptr_[i]);
        }

        std::swap(this->ptr_, new_vec.ptr_);             
        std::swap(this->space_, new_vec.space_);
    }

    void resize(size_t new_size, T value = T())
    {
        if (newsize < 0)
        {
            throw std::length_error("vector::resize");
        }

        reserve(newsize);

        for (size_t i = this - > size_; i < new_size; ++i)
        {
            this -> allocator_.construct(&this -> ptr_[i], value);
        }
        for (size_t i = new_size; i < this -> size_; ++i)
        {
            this -> allocator_.destroy(&this -> ptr_[i]);
        }
        this -> size_ = new_size;
    }

    void push_back(const T& value)
    {
        if (this -> space_ == 0) 
        {
            reserve(8);
        }

        else if (this -> size_ == this -> space_) 
        {
            T tmp(value);                           
            reserve(2 * this -> space_);

            this -> allocator_.construct(&this -> ptr_[this -> size_], tmp);
            ++this -> size_;
            return;
        }
        this -> allocator_.construct(&this -> ptr_[this -> size_], value);
        ++this->size_;
    }
};