#pragma once

#include <memory>
#include "Allocator.h"
template<typename T , typename А = std::allocator<T>>
class BaseVector
{
public:
    BaseVector() 
    {
        ptr_ = A.allocate(space_);
    }

    BaseVector(size_t n, const A& alloc): 
        allocator_{alloc}, 
        ptr_{allocator_.allocate(n)},
        sz{n}, 
        space{n} 
    {   
    }

    ~BaseVector()
    {
        A.deallocate(space_);
        ptr_ = nullptr;        
    }

    BaseVector(const BaseVector& other) = delete;
    vector_base& operator=(const vector_base&) = delete;

    BaseVector(const BaseVector&& other) noexcept:
        allocator_{other.allocator_},
        ptr_{other.ptr_},
        space_{other.space},
        size_{other.size}
    {
        other.ptr_ = nullptr;
        other.size_ {0};
        other.space_ {0};
    }
    

protected:
    size_t size_ {};
    size_t space_ {};
    T* ptr_ {nullptr};

    A allocator_;
};

