#include <iostream>
#include <memory>
#include <vector>
#include "header.h"

int main() 
{
    SetAbstraction<int> set1(std::make_unique<SetVectorImplementation<int>>());

    for (int i = 1; i <= 100000; ++i) 
    {
        set1.Add(i);
    }
    std::cout << "Size set1: " << set1.Size() << std::endl;

    for (int i = 100001; i <= 150000; ++i) 
    {
        set1.Add(i);
    }
    std::cout << "New size set1: " << set1.Size() << std::endl;

    SetAbstraction<int> set2(std::make_unique<SetSTDImplementation<int>>());
    set2.Add(20);
    set2.Add(12651);
    set2.Add(1000000);
    std::cout << "Size set2: " << set2.Size() << std::endl;

    auto union_result = set1.Union(set2);
    std::cout << "Size (set1 U set2): " << union_result->Size() << std::endl;

    
    auto intersection_result = set1.Intersection(set2);
    std::cout << "Size (set1 {intersection} set2): " << intersection_result->Size() << std::endl;

    if (union_result->Contains(1000000)) 
    {
        std::cout << "1000000 is in union." << std::endl;
    }
    if (intersection_result->Contains(19)) 
    {
        std::cout << "19 is in intersection." << std::endl;
    } else 
    {
        std::cout << "19 isn`t in intersection." << std::endl;
    }

    return 0;
}