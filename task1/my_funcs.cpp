#include "my_funcs.h"

std::vector<std::string> ParseString(const std::string& str, const char delimiter)
{
    std::vector<std::string> substrs;
    std::stringstream ss(str);
    std::string word;
    while ( std::getline(ss, word, delimiter) ) 
    {
        substrs.push_back(word);
    }
    return substrs;
}