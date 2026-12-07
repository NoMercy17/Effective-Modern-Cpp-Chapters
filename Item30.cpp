#include <iostream>
#include <vector>
#include <cstdint>


template<typename T>
void fwd(T&& param){
    f(std::forward<T>(param));
}

//variadic function
template<typename... Ts>
void fwd(Ts&&... param){
    f(std::forward<T>(param...));
}


// Braced initializers
// void f(const std::vector<int>& v); - version 1
// void f(std::size_t val); // - version 2
void f(int pf(int)); // equal with void f(int (*pf)(int) )  - version 3


template<typename T>
T workOnVal(T param) {}


// Declaration-only integral static const data members!
class Widget{
public:
    static const std::size_t MinVals = 28;

};



int processVal(int value);
int processVal(int value, int priority);



struct IPv4Header{
    // no function can bind a reference to a bitfield, nor can accept pointers to bitfields
    // pointers to bitfields don't exist
    std::uint32_t version:4, // 4 bits -> value 0 ... 15 
                  IHL:4, 
                  DSCP:6,
                  ECN:2,
                  totalLenght:16;
};
// the only parameters to which a bitfield can be passed are: by-value! and reference-to-const!
        // the by-value obviously receives a copy of the value in bitfield, and in the reference-to-const case 
        // requires the reference to actually bind to a copy of the bitfield's value, stored in an object of some sort...(int..,etc)



int main(){
// Calling f directly with a param and calling fwd with that parameter is somehow different

// for Braced initializers calling f and fwd like this is not the same: 
// f({1,2,3}); // implicitly converted to std::vector<int>
//fwd({1,2,3}); // doesn't compile, compiler unable to deduce, passing a braced initializer to a func template param not declared to be that

// WORKAROUND
auto il = {1,2,3};
fwd(il);



// Passing 0 or NULL as NULLPTR
// the type deduction goes wrong, deducing an integral type




// Declaration-only integral static const data members
std::vector<int> widgetData;
widgetData.reserve(Widget::MinVals); // compilers workaround the missing definition by puttin the value 28 into all places where MinVals is mentioned

// f(Widget::MinVals); // fine, as f(28)
fwd(Widget::MinVals); // compiles but it shouldn't link



// Overloaded function names and template names

f(processVal); // fine, even tho f demands a pointer to a func as argument but processVal isn't, compilers know which processVal they need
// the one matching f's parameter type
// fwd(processVal); // error! which processVal

// fwd(workOnVal); // which workOnVal instantiation?

// Workaroung the get a perfect-forwarding func like fwd to accept an overloaded func name or template name is: 

using ProcessFuncType = int (*) (int);

ProcessFuncType processValPtr = processVal;

fwd(processValPtr); // now fine!
// or
fwd(static_cast<ProcessFuncType>(workOnVal)); // also fine


// Bitfields

// using void f(std::size_t sz); func 
IPv4Header hdr;
// f(hdr.totalLenght); // fine

// fwd(hdr.totalLenght); // error, can't deduce from bitfield, condemned
// "A non-const reference shall not be bount to a bit-field"

// Given that when passing a bitfield we work with copies, we take advantage of that fact when perfect-forwarding
auto length = static_cast<std::uint16_t>(hdr.totalLenght);
fwd(length); // works



return 0;
}
