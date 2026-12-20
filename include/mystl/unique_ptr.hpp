#include "allocator.hpp"
#include "utility.hpp"
#include <cassert>

namespace mystl{

template <typename T>
class unique_ptr{
public:
    // ----- CONSTRUCTORS -----

    constexpr unique_ptr() noexcept {
        ptr_ = nullptr;
    }

    unique_ptr(T* p) noexcept {
        ptr_ = p;
    }

    unique_ptr(const unique_ptr& p) = delete; // cannot use copy constructor

    unique_ptr(unique_ptr&& p) noexcept {
        ptr_ = p.ptr_;
        p.ptr_ = nullptr;
    }

    // destructor
    
    ~unique_ptr(){ // unique_ptr expects objects created by new, so destructor uses delete
        delete ptr_; // note: delete expects a ptr and deletes what is at that address
    }

    // ----- OPERATORS -----
    
    unique_ptr& operator=(const unique_ptr& p) = delete; // cannot use copy assignment operator

    unique_ptr& operator=(unique_ptr&& p) noexcept {
        if (this != &p) { // need to compare against address of passed, p
            delete ptr_;
            ptr_ = p.ptr_;
            p.ptr_ = nullptr;       
        }
        return *this; // return reference to ourself
    }

    bool operator==(const unique_ptr& other) const noexcept{
        return ptr_ == other.ptr_;
    }

    bool operator==(std::nullptr_t) const noexcept { // note: nullptr_t is a type while nullptr itself is a value
        return ptr_ == nullptr;
    }

    T& operator*(){
        return *ptr_;
    }

private:
    T* ptr_;
    

};
}
