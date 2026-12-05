#include <cstdint>
#include <string>  
#include <iostream>
#include <vector>
#include <fstream>


enum class Colour : uint8_t { R, O, Y, G, B, V, Count };

constexpr int kCycle = static_cast<int>(Colour::Count); // 6


std::string example = "roygbv";

constexpr int distance(Colour from, Colour to)
{
    int steps = static_cast<int>(to) - static_cast<int>(from);

    if (steps <= 0)
    {
        steps += kCycle;
    }   

    return steps;
}
 
int letter2number(char letter)
{
    int value = 0;

    switch (letter)
    {
        case 'r':
            value = static_cast<int>(Colour::R);
            break;
        case 'o':
            value = static_cast<int>(Colour::O);
            break;
        case 'y':
            value = static_cast<int>(Colour::Y);
            break;
        case 'g':
            value = static_cast<int>(Colour::G);
            break;
        case 'b':
            value = static_cast<int>(Colour::B);
            break;
        case 'v':
            value = static_cast<int>(Colour::V);
            break;
        default:
            std::cerr << "unexpected character: " << letter << '\n';
            break;
    }

    return value;
}

/* int main()
{
    //char firstLetter = example[0];

    char starting_pos = 'r'; 

    int currentLetter = 0;
    int nextLetter = 0;

    for (int i = 0; i < example.size(); ++i)
    {
        // std::cout << letter << '\n';
        char currentLetter = example[i];
        char nextLetter = example[i+1];

        //std::cout << i << letter2number(currentLetter) << '\n';
        //std::cout << i << letter2number(nextLetter) << '\n';

        std::cout << distance( static_cast<Colour>((currentLetter)), static_cast<Colour>((nextLetter)) );

    }
} */

std::vector<std::string> readFile(std::string filename)
{
    std::string line;

    std::ifstream myfile(filename);

    std::vector<std::string> myVector; 

    if (myfile.is_open())
    {
        while ( getline (myfile,line) )
        {
            myVector.push_back(line);
        }
        myfile.close();
    }

    return myVector;
}

int main()
{
    std::vector waypoints = readFile("waypoints.txt");
    // std::cout << waypoints[0];
    Colour position = Colour::R;   // robot starts on red
    int total = 0;

    for (char letter : waypoints[0])
    {
        Colour target = static_cast<Colour>(letter2number(letter));
        total += distance(position, target);
        position = target;
    }

    std::cout << total << '\n';    // 11 for "roygbv" // 3337 for waypoints.txt
}