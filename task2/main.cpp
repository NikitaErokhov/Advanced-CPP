#include <type_traits>
#include <iostream>

namespace TypeListNS {
    template <class ...Types>
    struct TypeList;

    // Вспомогательная структура
    template <class List, size_t Index>
    struct GetTypeFromListByIndex;

    template <class Head, class ...Others>
    struct TypeList<Head, Others...>
    {
        // Размер списка
        // Оператор sizeof(...(args))
        // когда есть variatic template:
        // template <class ... T>
        // Есть пакет с переменным количеством аргументов
        // sizeof...(T) вернет кол-во аргументов
        constexpr static size_t Size = 1 + sizeof...(Others);

        // Второй вариант
        // Рекурсивно нагенерируется много структур на этапе компиляции
        // constexpr static size_t Size = 1 + TypeList<Others...>::Size;

        // Элемент по индексу
        // Используем внешнюю шаблонную структуру
        template <size_t Index>
        struct TypeByIndex {
            using Type = typename GetTypeFromListByIndex<TypeList, Index>::Type;
        };

        // Проверка наличия
        // Проверяем, не в голове интересующий наш тип
        // Если нет, то "начинаем" искать рекурсивно в хвосте
        template <class Type>
        constexpr static bool Contains = std::is_same_v<Head, Type> || TypeList<Others...>::template Contains<Type>; 
        
        // Индекс элемента в списке
        // Проверяем, не в голове интересующий наш тип
        // Если да - возвращаем индекс 0
        // Если нет - тип может сидеть в хвосте - идем рекурсивно в хвост, у которого голова с индексом +1
        template <class Type>
        constexpr static size_t GetIndexOf = std::is_same_v<Head, Type> ? 0 : 1 + TypeList<Others...>::template GetIndexOf<Type>;

        // Добавление в начало и конец
        template <class Type>
        using PushBack = TypeList<Head, Others..., Type>;
        template <class Type>
        using PushFront = TypeList<Type, Head, Others...>;
    };

    // Получения типа через GetTypeByIndex
    template <class Head, class... Others, size_t Index>
    struct GetTypeFromListByIndex<TypeList<Head, Others...>, Index> {
        // Проверка на валидность индекса 
        static_assert((0 <= Index) && (Index < TypeList<Head, Others...>::Size), "TypeList index out of range");
        // Рекурсивно поднимаемся на верх
        using Type = typename GetTypeFromListByIndex<TypeList<Others...>, Index - 1>::Type;
    };
    // База рекурсии
    // Когда получим 0, значит, нам нужна голова того списка, который остался
    template <class Head, class... Others>
    struct GetTypeFromListByIndex<TypeList<Head, Others...>, 0> {
        using Type = Head;
    };

    template <>
    struct TypeList<>
    {
        constexpr static size_t Size = 0;

        // Элемент по индексу
        template <size_t Index>
        struct TypeByIndex
        {   // Проверка на валидность индекса (всегда не валиден)
            static_assert((0 <= Index) && (Index < Size), "TypeList index out of range");
        };

        // Проверка наличия
        template <class Type>
        constexpr static bool Contains = false; 
        
        // Индекс элемента в списке
        template <class Type>
        constexpr static size_t GetIndexOf = static_cast<size_t>(-1);
        // constexpr static size_t GetIndexOf = ((size_t)-1); 
        // Такое невалидное значение для size_t ¯\_(ツ)_/¯
        // Переполнение в обратную сторону

        // Добавление в начало и конец
        template <class Type>
        using PushBack = TypeList<Type>;
        template <class Type>
        using PushFront = TypeList<Type>;
    };

}


template <class ...Types>
using TypeList = TypeListNS::TypeList<Types...>;


int main()
{
    using TL1 = TypeList<float, bool, int>;
    static_assert(TL1::Size == 3);
    std::cout << "TL1 size = " << TL1::Size << std::endl;

    static_assert(std::is_same_v<typename TL1::TypeByIndex<0>::Type, float>);
    static_assert(std::is_same_v<typename TL1::TypeByIndex<1>::Type, bool>);
    static_assert(std::is_same_v<typename TL1::TypeByIndex<2>::Type, int>);

    static_assert(TL1::Contains<float> == true);
    static_assert(TL1::Contains<double> == false);

    static_assert(TL1::GetIndexOf<float> == 0);
    static_assert(TL1::GetIndexOf<bool> == 1);
    static_assert(TL1::GetIndexOf<int> == 2);

    using TL2 = TL1::PushBack<double>;
    static_assert(TL2::Size == 4);
    std::cout << "TL2 size = " << TL2::Size << std::endl;
    static_assert(std::is_same_v<typename TL2::TypeByIndex<3>::Type, double>);

    using TL3 = TL1::PushFront<char>::PushBack<const char>;
    static_assert(TL3::Size == 5);
    std::cout << "TL3 size = " << TL3::Size << std::endl;
    static_assert(std::is_same_v<typename TL3::TypeByIndex<0>::Type, char>);
    static_assert(std::is_same_v<typename TL3::TypeByIndex<4>::Type, const char>);

    std::cout << "Finilize..." << std::endl;
    return 0;
}