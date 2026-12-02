#include <iostream>
#include "set.h"
int main()
{
    set<int> b;
    b.insert(50);
    b.insert(20);
    b.insert(60);
    b.insert(10);
    b.insert(40);
    b.insert(90);
    b.insert(5);
    b.insert(15);
    b.insert(30);
    b.insert(35);
    b.insert(80);
    b.insert(70);
    b.insert(85);

    
    std::cout << b.size() << std::endl;


    auto i=b.erase(b.begin());
    std::cout << *i << std::endl;
    
}
