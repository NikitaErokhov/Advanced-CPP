#include <string>
#include <iostream>
#include <unordered_map>
#include <memory>
// Приспособленец (Flyweight, Легковес) - это структурный паттерн проектирования
// который позволяет вместить большее количество в отведённую память.
// Легковес экономит память, разделяя общее состояние объектов между собой,
// вместо хранения одинаковых данных в каждом объекте

// Пример с сайта refactoring.guru

struct SharedState
{
    std::string brand_;
    std::string model_;
    std::string color_;

    SharedState(const std::string &brand, const std::string &model, const std::string &color)
    : brand_(brand), model_(model), color_(color) {}

    friend std::ostream &operator<<(std::ostream &os, const SharedState &ss)
    {
        return os << "[" << ss.brand_ << ", " << ss.model_ << ", " << ss.color_ << "]";
    }
};

struct UniqueState
{
    std::string owner_;
    std::string plates_;

    UniqueState(const std::string &owner, const std::string& plates)
    : owner_(owner), plates_(plates) {}

    friend std::ostream &operator<<(std::ostream &os, const UniqueState &us)
    {
        return os << "[" << us.owner_ << ", " << us.plates_ << "]";
    }
};

class Flyweight
{
private:
    std::shared_ptr<SharedState> shared_state_;
public:
    Flyweight(std::shared_ptr<SharedState> shared_state)
        : shared_state_(std::move(shared_state)) {}

    std::shared_ptr<SharedState> GetSharedState() const 
    { 
        return shared_state_; 
    }

    void Operation(const UniqueState &unique_state) const
    {
        std::cout << "Flyweight: Displaying shared (" << *shared_state_ 
                  << ") and unique (" << unique_state << ") state.\n";
    }
};

class FlyweightFactory
{
private:
    std::unordered_map<std::string, Flyweight> flyweights_;
    
    std::string GetKey(const SharedState &ss) const
    {
        return ss.brand_ + "_" + ss.model_ + "_" + ss.color_;
    }
public:
    FlyweightFactory(std::initializer_list<SharedState> share_states)
    {
        for (const SharedState &ss : share_states)
        {
            flyweights_.emplace(GetKey(ss), Flyweight(std::make_shared<SharedState>(ss)));
        }
    }

    const Flyweight& GetFlyweight(const SharedState &shared_state)
    {
        std::string key = GetKey(shared_state);
        if (flyweights_.find(key) == flyweights_.end())
        {
            std::cout << "FlyweightFactory: Can't find a flyweight, creating new one.\n";
            flyweights_.emplace(key, Flyweight(std::make_shared<SharedState>(shared_state)));
        }
        else
        {
            std::cout << "FlyweightFactory: Reusing existing flyweight.\n";
        }
        return flyweights_.at(key);
    }

    void ListFlyweights() const
    {
        std::cout << "\nFlyweightFactory: I have " << flyweights_.size() << " flyweights:\n";
        for (const auto& pair : flyweights_)
            std::cout << pair.first << "\n";
    }
};


void AddCarToPoliceDatabase(
    FlyweightFactory &ff, const std::string &plates, const std::string &owner,
    const std::string &brand, const std::string &model, const std::string &color
)
{
    std::cout << "\nClient: Adding a car to database.\n";
    const Flyweight &flyweight = ff.GetFlyweight({brand, model, color});
    flyweight.Operation({owner, plates});
}


int main()
{
    FlyweightFactory *factory = new FlyweightFactory({
        {"Chevrolet", "Camaro2018", "pink"}, 
        {"Mercedes Benz", "C300", "black"}, 
        {"Mercedes Benz", "C500", "red"}, 
        {"BMW", "M5", "red"}, 
        {"BMW", "X6", "white"}});

    AddCarToPoliceDatabase(*factory,
                            "CL234IP",
                            "James Doe",
                            "BMW",
                            "M5",
                            "red");

    AddCarToPoliceDatabase(*factory,
                            "CL234IP",
                            "James Doe",
                            "BMW",
                            "X1",
                            "red");

    factory->ListFlyweights();
    delete factory;
    return 0;
}