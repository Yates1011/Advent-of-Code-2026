#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>

std::string example = R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3)";

using Graph = std::unordered_map<int, std::vector<int>>;

Graph load_graph(const std::string& filename)
{
    Graph graph;

    std::ifstream file(filename);
    std::string line;

    while (std::getline(file, line))
    {
        auto dash = line.find('-');

        int node = std::stoi(line.substr(0, dash));

        std::cout << "node: " << node << "\n";

        std::stringstream ss(line.substr(dash + 1));

       // std::cout << "ss: " << std::getline(ss, neighbour_str, ',');

        std::string neighbour_str;

        while (std::getline(ss, neighbour_str, ','))
        {
            std::cout << "neighbour_str: " << neighbour_str << "\n";
            int neighbour = std::stoi(neighbour_str);

            graph[node].push_back(neighbour);
            graph[neighbour].push_back(node); // undirected
        }
    }

    return graph;
}


int main()
{
    Graph exampleGraph = load_graph("example.txt");

    for (const auto& [node, neighbours] : exampleGraph)
    {
        std::cout << node << ": " << neighbours.size() << '\n';
    }

    return 0;
}