


namespace mystl{

template <typename T>
class unique_ptr{
public:
    // constructors

    unique_ptr();

    unique_ptr(T* p);

    unique_ptr(const unique_ptr& p) = delete;

    unique_ptr(unique_ptr&& p) noexcept;

    // assignment
    
    unique_ptr& operator=(const unique_ptr& p) = delete;

    unique_ptr& operator=(unique_ptr&& p) noexcept;

    // destructor
    
    ~unique_ptr();
private:
    T* _ptr;


}


}
