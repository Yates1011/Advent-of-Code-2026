#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <span>


int main ()     
{
    std::string line;
    std::ifstream myfile ("IDs.txt");

    std::vector<std::string> ids; 

    if (myfile.is_open())
    {
        while ( getline (myfile,line) )
        {
            ids.push_back(line);
        }
        myfile.close();
    }

    std::unordered_map<std::string, int> freq;

    for ( const auto& id : ids )
    {
        freq[id]++;
    }

    std::vector<std::pair<std::string, int>> vec(freq.begin(), freq.end());

    std::sort(vec.begin(), vec.end(), [](const auto& a, const auto& b) {
        return a.second > b.second; 
    });

    auto sub = std::span(vec).subspan(0, 3);

    auto result = 1; 

    for (const auto& pair : sub) 
    {
        std::cout << pair.first << ": " << pair.second << '\n';
    }

    for (const auto& p : sub) 
    {
        result *= std::stoi(p.first);
    }

    auto least_common_sub = std::span(vec).subspan(vec.size() - 3, 3);

    auto result2 = 1; 

    for (const auto& pair : least_common_sub) 
    {
        std::cout << pair.first << ": " << pair.second << '\n';
    }

    for (const auto& p : least_common_sub) 
    {
        result2 *= std::stoi(p.first);
    }


    std::cout << result; // most common 30132480 
    std::cout << "\n";
    std::cout << result2; // 13971330

    
    

    return 0;
}
