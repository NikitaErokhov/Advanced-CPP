#include <string>
#include <iostream>


// Bridge - это структурный паттерн проектирования, который разделяет 
// один или несколько классов на две отдельные иерархии -
// абстракцию и реализацию, позволяя изменять их независимо друг от друга

// Пример с refactoring.guru


// Интерфейс для всех классов реализации
class Implementation
{
public:
    virtual ~Implementation() = default;
    virtual std::string OperationImplementation() const = 0;
};

// Конкретная реализация 1
class ConcreteImplementationA : public Implementation
{
public:
    std::string OperationImplementation() const override
    {
        return "ConcreteImplementationA: Here's the result on the paltform A.\n";
    }
};

// Конкретная реализация 2
class ConcreteImplementationB : public Implementation
{
    std::string OperationImplementation() const override
    {
        return "ConcreteImplementationB: Here's the result on the platform B.\n";
    }
};

class Abstraction
{
protected:
    Implementation* implementation_;
public:
    Abstraction(Implementation *implementation) : implementation_(implementation) {}
    virtual ~Abstraction() {};
    virtual std::string Operation() const{
        return "Abstraction: Base operation with:\n" + this->implementation_->OperationImplementation();
    }
};

class ExtendedAbstraction : public Abstraction
{
public:
    ExtendedAbstraction(Implementation* implementation) : Abstraction(implementation) {}
    std::string Operation() const override
    {
        return "ExtendedAbstraction: Extended operation with:\n" + this->implementation_->OperationImplementation();
    }
};

void ClientCode(const Abstraction& abstraction)
{
    std::cout << abstraction.Operation();
}


int main()
{
    Implementation* implemetation = new ConcreteImplementationA();
    Abstraction* abstraction = new Abstraction(implemetation);
    ClientCode(*abstraction);
    std::cout << std::endl;
    delete implemetation;
    delete abstraction;

    implemetation = new ConcreteImplementationB();
    abstraction = new ExtendedAbstraction(implemetation);
    ClientCode(*abstraction);
    delete implemetation;
    delete abstraction;
    
    return 0;
}


