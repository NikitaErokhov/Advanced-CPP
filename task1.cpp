#include <string>
#include <mutex>
#include <fstream>
#include <memory>
#include <stdexcept>

class JSONWriter
{
private:
    // Имя файла, который открываем
    std::string filename;
    // Поток для записи
    std::shared_ptr<std::ofstream> filestream;
    // Мьютекс для синхронизации работы разных экземпляров
    std::shared_ptr<std::mutex> mtx;

    // Булева переменная для форматирования
    std::shared_ptr<bool> is_first_pair;
public:
    // Конструктор
    explicit JSONWriter(const std::string &filename)
        : filename(filename),
          filestream(std::make_shared<std::ofstream>()),
          mtx(std::make_shared<std::mutex>()),
          is_first_pair(std::make_shared<bool>(true))
    {
        // Инициализируем работу с файлом

        // Открываем файл
        filestream->open(filename, std::ios::trunc);
        if (!(filestream->is_open()))
        {
            throw std::runtime_error("[init_file() ERROR] Cannot open file for writing");
        }

        // Начало файла
        *filestream << "{" << std::endl;
        // Прим. std::endl = \n + flush() 
    }

    // Конструктор копирования
    JSONWriter(const JSONWriter &other)
        : filename(other.filename),
          filestream(other.filestream),
          mtx(other.mtx),
          is_first_pair(other.is_first_pair) {}

    // Конструктор перемещения
    // noexcept увидел в примерах на методы с перемещением
    // нужен в частности для оптимизированной работы с контейнерами
    // без него вектор, например, при аллоцировании памяти будет использовать копирование
    JSONWriter(JSONWriter &&other) noexcept
        : filename(std::move(other.filename)),
          filestream(std::move(other.filestream)),
          mtx(std::move(other.mtx)),
          is_first_pair(std::move(other.is_first_pair)) {}

    // Оператор присваивания копированием
    // Вызывается в случае jw1 = jw2
    JSONWriter &operator=(const JSONWriter &other)
    {
        // Без самоприсвоения
        if (this != &other)
        {
            filename = other.filename;
            mtx = other.mtx;
            is_first_pair = other.is_first_pair;
            filestream = other.filestream;
        }
        return *this;
    }

    // Оператор присваивания перемещением
    // Вызывается в случае jw1 = std::move(jw2)
    JSONWriter &operator=(JSONWriter &&other) noexcept
    {
        if (this != &other)
        {
            filename = std::move(other.filename);
            mtx = std::move(other.mtx);
            is_first_pair = std::move(other.is_first_pair);
            filestream = std::move(other.filestream);
        }
        return *this;
    }

    // Деструктор
    ~JSONWriter()
    {
        // Проверяем, что последний экземпляр
        if (filestream && filestream.use_count() == 1)
        {
            *filestream << "\n}\n";
            filestream->close();
        }
    }
    
    //Метод для записи в файл
    void Add(const std::string &key, const std::string &value)
    {
        // Захватываем мьютекс
        std::lock_guard<std::mutex> lock(*mtx);

        // Перед первой парой "key": "value" не должно быть запятой
        // Запятую и перенос строки ставим только если нужно разделить две пары
        if (!(*is_first_pair))
        {
            *filestream << ",\n";
        }
        else
        {
            *is_first_pair = false;
        }
        // Запись пары
        *filestream << "  \"" << key << "\": \"" << value << "\"";
        // Сброс буфера
        filestream->flush();

    }
};