#include "mystl/vector.hpp"

// counts live objects to prove the destructor destroys each element
struct Counted {
    static int alive;
    Counted() { ++alive; }
    Counted(const Counted&) { ++alive; }
    ~Counted() { --alive; }
};

int Counted::alive = 0;


int main(){

    mystl::vector<int> vec1;
    assert(vec1.size() == 0 && vec1.capacity() == 0);

    mystl::vector<int> vec2(5);
    assert(vec2.size() == 5 && vec2.capacity() == 5);

    mystl::vector<int> vec3(5, 1);
    assert(vec3.size() == 5 && vec3.capacity() == 5);
    for(size_t i=0; i<vec3.size(); i++){
        assert(vec3[i] == 1);
    }

    mystl::vector<int> vec4 = {1,2,3,4,5,6};
    assert(vec4.size() == 6);
    for(size_t i=0; i<vec4.size(); i++){
        assert(vec4[i] = i+1);
    }

    mystl::vector<int> vec5(vec4);
    assert(vec5.size() == vec4.size());
    for(size_t i=0; i<vec5.size(); i++){
        assert(vec5[i] == vec4[i]);
    }

    mystl::vector<int> vec6(mystl::move(vec5));
    assert(vec6.size() == 6 && vec6.capacity() == 6);
    for(size_t i=0; i<vec6.size(); i++){
        assert(vec6[i] = i+1);
    }
    assert(vec5.size() == 0 && vec5.capacity() == 0);

    // test iterators
    int p = 0;
    for(mystl::vector<int>::iterator it = vec6.begin(); it != vec6.end(); it++) { // or for(int& val : vec6){
        assert(*it == ++p);
    } 

    // insert
    mystl::vector<int> vecInt;
    vecInt.insert(vecInt.begin(), 1);
    assert(vecInt[0] == 1 && vecInt.size() == 1);
    vecInt.insert(vecInt.end(), 2);
    vecInt.insert(vecInt.begin(), 0);
    assert(vecInt.capacity() == 4 && vecInt.size() == 3);
    assert(vecInt[0] == 0 && vecInt[1] == 1 && vecInt[2] == 2);

    // erase
    vecInt.erase(vecInt.begin());
    assert(vecInt.capacity() == 4 && vecInt.size() == 2);
    assert(vecInt[0] == 1 && vecInt[1] == 2);

    // push_back
    vecInt.push_back(10);
    assert(vecInt.back() == 10);
    vecInt.pop_back();
    assert(vecInt.back() != 10);


    // destructor: checking RAII
    { // start of scope
        mystl::vector<Counted> vec7(5, Counted{});
        assert(Counted::alive == 5);
    } // end of scope
    assert(Counted::alive == 0);
}
