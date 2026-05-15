#include <iostream>
#include <cassert>
#include <typeinfo>
#include <cxxabi.h>
#include <memory>

template <class T>
class LessThanComparable
{
public:
    // Реализуем через "<" всё остальное
    bool operator>(const T& rhs) const
    {
        return rhs < static_cast<const T&>(*this);
    }
    bool operator>=(const T& rhs) const
    {
        return !(static_cast<const T&>(*this) < rhs);
    }
    bool operator<=(const T& rhs) const
    {
        return !(rhs < static_cast<const T&>(*this));
    }

    
    bool operator!=(const T& rhs) const
    {
        return (static_cast<const T&>(*this) < rhs) || (static_cast<const T&>(*this) > rhs);
    }
    bool operator==(const T& rhs) const
    {
        return !(this->operator!=(rhs));
    }
};

// Начали на семинаре
template <class T>
class Counter
{
protected:
    inline static size_t count = 0;

public:
    static size_t GetCount()
    {
        return count;
    } 
    Counter()
    {
        count++;
    }
    Counter(const Counter& other)
    {
        count++;
    }
    // Если после перемещения объект удаляется, деструктор учтёт это
    Counter(Counter&& other)
    {
        count++;
    }
    ~Counter()
    {
        count--;
        // Имя будет искаженное (mangled) ¯\_(ツ)_/¯
        std::cout << "class " << typeid(T).name() << " count : " << count << std::endl;
    }
};

// Пример
class Number : public LessThanComparable<Number>, public Counter<Number> {
public:
    Number(int value) : m_value{value} {}

    int value() const { return m_value; }

    bool operator<(Number const& other) const {
        return m_value < other.m_value;
    }
    
    ~Number()
    {
        std::cout << "[~]Number: "<< m_value << std::endl;
    }

private:
    int m_value;
};

int main() {
    Number one{1};
    Number two{2};
    Number three{3};
    Number four{4};

    std::cout << "Start checking LessThanComparable" << std::endl;
    assert(one >= one);
    std::cout << " assert(one >= one) passed" << std::endl;
    assert(three <= four);
    std::cout << " assert(three <= four) passed" << std::endl;
    assert(two == two);
    std::cout << " assert(two == two) passed" << std::endl;
    assert(two != four);
    std::cout << " assert(two != four) passed" << std::endl;
    assert(three > two);
    std::cout << " assert(three > two) passed" << std::endl;
    assert(one < two);
    std::cout << " assert(one < two) passed" << std::endl;

    std::cout << "Start checking Counter" << std::endl;
        std::cout << "class Number count : " << Counter<Number>::GetCount() << std::endl;
    std::cout << "Finalize programm..."<< std::endl;
    return 0;
}