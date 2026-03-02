#include <iostream>
#include <thread>
#include "task1.cpp"

int main()
{
    //Простой пример
    JSONWriter jw("my_file.json");
    std::thread th1(&JSONWriter::Add, &jw, "First", "1");
    std::thread th2(&JSONWriter::Add, &jw, "Second", "2");
    th1.join();
    th2.join();

    JSONWriter new_jw(std::move(jw));
    new_jw.Add("Third", "3");
    // Segmentation fault
    // jw.Add("Fourth", "4");
    return 0;
}