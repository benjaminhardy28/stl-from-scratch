#include <cstddef>
#include <cassert>
#include <initializer_list>
#include <iterator>
#include "allocator.hpp"
#include "utility.hpp"

namespace mystl {

template <typename T, typename Allocator = mystl::allocator<T>>
class vector {
public:
    using iterator = T*;
    using reference = T&;

    // ----- CONSTRUCTORS -----

    // default
    vector() : data_(nullptr), size_(0), capacity_(0) {
    }

    // default with size, zero-initialize 
    vector(std::size_t n) : size_(n), capacity_(n) {
        data_ = alloc_.allocate(capacity_);
        for (std::size_t i = 0; i < size_; ++i) {
            alloc_.construct(data_ + i);
        }
    }
 
    // default value
    vector(std::size_t n, T value) : size_(n), capacity_(n) {
        data_ = alloc_.allocate(capacity_);
        for (std::size_t i = 0; i < size_; ++i) {
            alloc_.construct(data_ + i, value);
        }
    }

    // initializer list {}
    vector(std::initializer_list<T> list) : size_(list.size()), capacity_(list.size()) {
        data_ = alloc_.allocate(capacity_);
        std::size_t i = 0;
        for (const T& item : list) {
            alloc_.construct(data_ + i, item);
            ++i;
        }
    }

    // range
    template <typename Iter>
        requires std::input_iterator<Iter>
     vector(Iter b, Iter e) {
    }
    
    // copy constructor
    vector(const vector<T, Allocator>& vec): size_(vec.size()), capacity_(vec.size()) {
        data_ = alloc_.allocate(vec.size());
        for (std::size_t i = 0; i < vec.size(); ++i) {
            alloc_.construct(data_ + i, vec[i]);
        }
    }

    // move construtor
    vector(vector<T, Allocator>&& vec) {
        if(this != &vec){
            size_ = vec.size_;
            capacity_ = vec.capacity_;
            data_ = vec.data_;
            vec.size_ = 0;
            vec.capacity_ = 0;
            vec.data_ = nullptr;
        }
    }


    // destructor
    ~vector(){
        for (std::size_t i = 0; i < size_; ++i) {
            alloc_.destroy(data_ + i);
        }
        alloc_.deallocate(data_, capacity_);
    }

    // ----- ASSIGMENTS -----
    
    // assignment copy
    vector<T>& operator=(const vector<T>& other){
        if(this != &other){
            for (std::size_t i = 0; i < size_; ++i) {
                alloc_.destroy(data_ + i);
            }
            alloc_.deallocate(data_, capacity_);
            data_ = alloc_.allocate(other.capacity_);

            for(size_t i=0; i<other.size_; i++){
                alloc_.construct(data_ + i, other[i]);
            }

            size_ = other.size_;
            capacity_ = other.capacity_;
        }
        return *this;
    }

    // assignment move
    vector<T>& operator=(vector<T>&& other) {
        if(this != &other){
            for (std::size_t i = 0; i < size_; ++i) {
                alloc_.destroy(data_ + i);
            }
            alloc_.deallocate(data_, capacity_);
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }


    // ----- MODIFIERS -----
   
    iterator insert(iterator pos, const T& value) { // passing value as const reference to avoid modifying and copying
        size_t new_index = pos - data_;
      
        if(size_ == capacity_) { // need to double array size
            size_t new_capacity;
            if(capacity_ == 0) new_capacity = 1;
            else new_capacity = capacity_ * 2;

            T* new_data = alloc_.allocate(new_capacity);

            for(size_t i=0; i<new_index; i++){
                alloc_.construct(new_data + i, mystl::move(data_[i]));
            }
            alloc_.construct(new_data + new_index, value);
            for(size_t i=new_index; i<size_; i++){
                alloc_.construct(new_data + i + 1, mystl::move(data_[i]));
            }

            for(size_t i=0; i<size_; i++){
                alloc_.destroy(data_ + i);
            }
            alloc_.deallocate(data_, capacity_);
            data_ = new_data;
            capacity_ = new_capacity;
        } else if (new_index == size_) {
            alloc_.construct(data_ + new_index, value);
        } else {
            alloc_.construct(data_ + size_, mystl::move(data_[size_-1]));
            for(int i=size_-1; i>new_index; i--){
                data_[i] = data_[i-1];
            }
            data_[new_index] = value; 
        }
        size_++;
        return data_ + new_index;
    }

    iterator erase(iterator pos) {
        size_t index = pos - data_;
        for(size_t i=index; i<size_-1; i++){
            data_[i] = data_[i+1];
        }
        alloc_.destroy(&data_[size_-1]);
        size_--;
        return &data_[index];
    }

    void push_back(const T& value) {
        insert(end(), value);
    }

    void pop_back() {
        erase(end());
    }

    reference back(){
        return data_[size_-1];
    }

    // ----- HELPERS -----

    T& operator[](size_t index){
        return data_[index];
    }

    T& operator[](size_t index) const {
        return data_[index];
    }

    iterator begin() noexcept {
        return data_;
    }

    iterator end() noexcept {
        return data_ + size_;
    }

    size_t size() const{
        return size_;
    }

    size_t capacity() const{
        return capacity_;
    }

    bool empty() const{
        return size_ == 0;
    }

private:
    T* data_;
    std::size_t size_;
    std::size_t capacity_;
    Allocator alloc_;

};

}
