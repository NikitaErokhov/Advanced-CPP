#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include "header.h"

int main() 
{
    Director director;

    std::vector<ControlPoint> route1 = 
    {
        {"Start",   {25, 25},   ControlPointType::NECESSARY, 0.0},
        {"Mountain",{26, 26.5}, ControlPointType::OPTIONAL,  3.5},
        {"River",   {27, 28},   ControlPointType::OPTIONAL,  0.5},
        {"Finish",  {28, 30},   ControlPointType::NECESSARY, 0.0}
    };

    std::cout << "Route 1 :" << std::endl;
    std::cout << "=======================================================" << std::endl;
    
    auto text_builder = std::make_shared<TextBuilder>();
    director.SetBuilder(text_builder);
    director.BuildProduct(route1);
    std::cout << "Total info :" << std::endl;
    std::cout << text_builder->GetProduct() << std::endl;

    std::cout << "=======================================================" << std::endl;
    
    auto fine_builder = std::make_shared<TotalFineBuilder>();
    director.SetBuilder(fine_builder);
    director.BuildProduct(route1);
    std::cout << "Total fine : " << fine_builder->GetProduct() << " hours" << std::endl;

    std::cout << "=======================================================" << std::endl;
    
    std::vector<ControlPoint> route2 = 
    {
        {"Start",   {67, 67},   ControlPointType::NECESSARY, 0.0},
        {"Forest",  {68, 68.5}, ControlPointType::NECESSARY, 0.0},
        {"Lake",    {70, 70},   ControlPointType::OPTIONAL,  2.0},
        {"Finish",  {72, 72},   ControlPointType::NECESSARY, 0.0}
    };

    std::cout << "\nRoute 2 :" << std::endl;
    std::cout << "=======================================================" << std::endl;
    
    director.SetBuilder(text_builder);
    director.BuildProduct(route2);
    std::cout << "Total info :" << std::endl;
    std::cout << text_builder->GetProduct() << std::endl;

    std::cout << "=======================================================" << std::endl;
    
    director.SetBuilder(fine_builder);
    director.BuildProduct(route2);
    std::cout << "Total fine : " << fine_builder->GetProduct() << " hours" << std::endl;

    std::cout << "=======================================================" << std::endl;

    return 0;
}