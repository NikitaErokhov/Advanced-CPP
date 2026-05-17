#include <vector>
#include <string>
#include <iostream>
// Builder (Строитель) - порождающий паттерн проектирования, который позволяет создавать
// сложные объекты пошагаво. Строитель даёт возможность использоавть один и тот же код 
// строительства для получения разных представлений объектов

// Паттерн строитлель предлагает вынести конструирование объекта за пределы его собственного класса,
// поручив это дело отдельным объектам, которые и наз-ся "строителями"

// Пример с сайта refactoringu.ru

class Product1
{
public:
    std::vector<std::string> parts_;

    void ListParts() const
    {
        std::cout << "Product parts: ";
        for (size_t i = 0 ; i < parts_.size() ; ++i)
        {
            if ( parts_[i] == parts_.back() )
            {
                std::cout << parts_[i];
            } else
            {
                std::cout << parts_[i] << ", ";
            }
        }
        std::cout << "\n\n";
    }
};

// Интерфейс строителя
class Builder
{
public:
    virtual ~Builder(){};
    virtual void ProducePartA() const = 0;
    virtual void ProducePartB() const = 0;
    virtual void ProducePartC() const = 0;
};

class ConcreteBuilder1 : public Builder
{
private:
    Product1* product;

public:
    ConcreteBuilder1()
    {
        this->Reset();
    }
    ~ConcreteBuilder1()
    {
        delete product;
    }

    void Reset()
    {
        this->product = new Product1();
    }

    void ProducePartA() const override
    {
        this->product->parts_.push_back("PartA1");
    }

    void ProducePartB() const override
    {
        this->product->parts_.push_back("PartB1");
    }

    void ProducePartC() const override
    {
        this->product->parts_.push_back("PartC1");
    }

    Product1* GetProduct()
    {
        Product1* result = this->product;
        this->Reset();
        return result;
    }
};

class Director
{
private:
    Builder* builder_;
public:
    void SetBuilder(Builder* builder)
    {
        this->builder_ = builder;
    }

    void BuildMinimalViableProduct()
    {
        this->builder_->ProducePartA();
    }
    void BuildFullFeaturedProduct()
    {
        this->builder_->ProducePartA();
        this->builder_->ProducePartB();
        this->builder_->ProducePartC();
    }
};

int main()
{   
    Director director;
    ConcreteBuilder1* builder = new ConcreteBuilder1();
    director.SetBuilder(builder);
    std::cout << "Standard basic product:" << std::endl;
    director.BuildMinimalViableProduct();

    Product1 *p = builder->GetProduct();
    p->ListParts();
    delete p;

    std::cout << "Standard full featured product :" << std::endl;
    director.BuildFullFeaturedProduct();

    p = builder->GetProduct();
    p->ListParts();
    delete p;

    // Без директора
    std::cout << "Custom product: " << std::endl;
    builder->ProducePartA();
    builder->ProducePartC();
    p = builder->GetProduct();
    p->ListParts();
    delete p;
    return 0;
}
