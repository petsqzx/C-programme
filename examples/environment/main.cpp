#include "func.hpp"
#include "dynamic.hpp"
#include <iostream>
int main() {
    std::cout << "Hello World from t1 Main!\n" << Func() << '\n'
              << NewFunc() << '\n' << FuncLib() << '\n'
              << "main start\n" << DynamicFunc() << "\nmain end\n";
    return SutAdd(1, 1) == 2 ? 0 : 1;
}
