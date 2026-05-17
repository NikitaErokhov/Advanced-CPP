#include <memory>

// Паттерн Singletone (Одиночка) - порождающий паттерн, используемый для гарантии,
// что для определенного класса будет создан только 1 экземпляр
// Singletone предоставляет к нему точку доступа

//Пример

template <class T>
class Singleton
{
private:
    static std::unique_ptr<T> instance;
    Singleton() = default;
    Singleton(const Singleton&) = delete; // нет копирования
    Singleton& operatop=(const Singleton&) = delete; // нет присваивания
    Singleton(Singleton&&) = delete; // нет перемещения
    Singleton& operatop=(Singleton&&) = delete;
public:
    static T& getInstance()
    {
        if (!instance)
            instance = std::make_unique<T>();
        return *instance;
    }
};

template <class T>
std::unique_ptr<T> Singleton<T>::instance;


//Пример Singleton Мейерса

template <class T>
class Singleton
{
private:
    Singleton() = default;
    ~Singleton() = default;
public:

    Singleton(const Singleton&) = delete; // нет копирования
    Singleton& operatop=(const Singleton&) = delete; // нет присваивания
    Singleton(Singleton&&) = delete; // нет перемещения
    Singleton& operatop=(Singleton&&) = delete;

    static T& getInstance()
    {
        // static T instance создаётся только при первом вызове getInstance()
        // удаляется в конце программы как глобальная переменная
        // Сохраняет значение при повторных вызовах, создание пропускается компилятором
        // компилятор делает guard-flag самостоятельно (C++11)
        static T instance;
        return instance;
    }
};
