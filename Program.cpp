#include <iostream>
#include <vector>
#include <cmath>
#include "Program.h"
#include "SupportLib.h"

int numToGuess = GenRandNum();
std::vector<std::string> hints = FindProperties(numToGuess);

int main()
{
    srand(time(0));
    GameReset();
    //Start the Game loop
    while(true)
    {
        //Getting input and checking validity
        std::string inp = Input("Enter a number: ", Color::Green);
        //system("clear");

        int num;
        try
        {
            num = stoi(inp);
        }
        catch (std::invalid_argument& e)
        {
            if(inp != "q")
            {
                Print("⚠️ Input is not valid. Try again.", Color::Magenta);
                continue;
            }
            else
            {
                Print("Answer is: " + std::to_string(numToGuess));
            }
        }

        //Check Guess
        if(num == numToGuess)
        {
            #ifdef _WIN32
                system("cls");
            #else
                system("clear");
            #endif
            
            Print(std::to_string(num) + " is the correct guess, You won🎉🎉🎉", Color::Blue);
            std::string replay = Input("Want to play again(Y/n): ", Color::Green);
            //Check if want to play again
            if(tolower(replay[0]) == 'y')
                GameReset();
            else
                break;
        }
        else
        {
            Print("❌ Wrong guess", Color::Red);
            if(hints.size() > 0)
            {
                int index = rand() % hints.size();
                //Give Hint
                Print("Hint: ", Color::Yellow, false);
                Print(hints[index]);
                hints.erase(hints.begin() + index);
            }
        }
    }
}

int GenRandNum()
{
    return rand() % 1000  + 1;
}

std::vector<std::string> FindProperties(int num)
{
    std::vector<std::string> hints;
    //Even or Odd
    if (num%2 == 0)
        hints.push_back("even");
    else
        hints.push_back("odd");

    //Prime and divisibility
    float sqroot = sqrt(num);
    bool prime = true;

    for(int i = 0; i < sqroot + 1; i++)
    {
        if(num % (i + 2) == 0)
        {
            if (prime)
                hints.push_back("a composite(non prime)");
            hints.push_back("divisible by " + std::to_string(i + 2));
            prime = false;
        }
    }

    if (prime)
        hints.push_back("a prime");

    //Sum of digits and number of digits
    int sum = 0;
    int digits = num;
    int r;
    int i = 0;

    while(digits > 0)
    {
        r = digits % 10;
        sum += r;
        digits = (digits - r) / 10;
        i++;
    }
    hints.push_back("sum of digits is " + std::to_string(sum));

    hints.push_back("the number of digits is " + std::to_string(i));

    //Range of number
    int first = num - rand() % 100 + 1;
    if(first < 0) first = 0;
    int last = num + rand() % 100 + 1;

    hints.push_back("the number is between " + std::to_string(first) + " and " + std::to_string(last));

    //square root of a number
    if(sqroot - floor(sqroot) == 0)
        hints.push_back("the number HAVE a sqroot");
        
    else
        hints.push_back("the number DOESN'T HAVE a sqroot");

    return hints;
}

void GameReset()
{
    numToGuess = GenRandNum();
    hints = FindProperties(numToGuess);
}