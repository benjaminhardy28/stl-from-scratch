#include "mystl/unique_ptr.hpp"


int main(){
    // constructors

    mystl::unique_ptr<int> uPtr;
    assert(uPtr == nullptr);
    mystl::unique_ptr<int> uPtr1 (new int(5));
    assert(*uPtr1 == 5);
    mystl::unique_ptr<int> uPtr2(mystl::move(uPtr1));
    assert(*uPtr2 == 5 && uPtr1 == nullptr);

    // assignments
    mystl::unique_ptr<int> uPtr3;
    uPtr3 = mystl::move(uPtr2);
    assert(uPtr2 == nullptr && *uPtr3 == 5);
}
