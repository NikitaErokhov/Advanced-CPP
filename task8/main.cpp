#include "header.h"
#include <iostream>

int main() 
{
    ExpressionFactory factory;

    auto constant_6 = factory.CreateConstant(6);
    auto constant_7 = factory.CreateConstant(7);
    auto var_x = factory.CreateVariable("X");

    std::map<std::string, double> context {{"X", 3.0}};

    auto expression1 = std::make_shared<Addition>(var_x, constant_7);
    std::cout << "Expression1: " << expression1->GetPrintable() << " = " << expression1->Calculate(context) << std::endl;

    auto expression2 = std::make_shared<Division>(constant_6, var_x);
    std::cout << "Expression2: " << expression2->GetPrintable() << " = " << expression2->Calculate(context) << std::endl;
    
    auto expression3 = std::make_shared<Multiplication>(expression1, expression2);
    std::cout << "Expression3: " << expression3->GetPrintable() << " = " << expression3->Calculate(context) << std::endl;

    return 0;
}