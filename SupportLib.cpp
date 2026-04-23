#include <iostream>
#include "SupportLib.h"

void Print(std::string s, Color color, bool endLine)
{
    std::cout << "\033[" << static_cast<int>(color) << "m" << s << "\033[0m";

    //Check if endline
    if (endLine)
        std::cout << std::endl;
}

std::string Input(std::string inp, Color color)
{
    Print(inp, color, false);
    //get input
    std::string result;
    std::cin >> result;
    //endline
    std::cout << std::endl;
    return result;
}