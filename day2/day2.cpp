#include <cstdint>
#include <string>  
#include <iostream>
#include <vector>
#include <fstream>


enum class Colour : uint8_t { R, O, Y, G, B, V, Count };

constexpr int kCycle = static_cast<uint8_t>(Colour::Count); // 6


// std::string example = "roygbv";

// std::string example = "vrvbvg"; //vrvbvg -> rvvvbg = 33 

std::string example = "gvvggogbvogbbrrvgvrbgbbggrvorvoobovggoogorgvbvbrorgbvorogggbvvogogogbobvgrvbrbbgbbgorvvogbbogbgbbrgooobbgrgbvrggvvbovorbrvggrrvgbrogbbvbovbbrbrrggbvbvgorbvobbobbbrbrgvbggvgbobbgrvrbbrrobbgobobgrroooogbgbbgbgbvobogrorovogrbbvgggrgbggbrrrbvgrrgoggrgbrbgrbgrbvgbogorogvobovoggrvrroobbrorgrggogorbroggvrvrrrgbooogbrbbrbvrrgggbboovgrrbggvgrbboboorvggborboobvvgbgbgrbgrrbroobboobvrrgbgggrogborgrrgogoobrrrovgbbvobooggvggrgobogbbrrbbvobovggrgrovrgrrgrvboobvggovbggboorovbovgbbgoobbvbgorovgrrrvbbrovbbgbbgbbgogrbrbgbbgrogobbggbgoboogbbgggbbrbgvvrvbrrgbroorgbbgoorgbbbggbogbgovrgobbbvrgorrrggobooogbgbrbbbrobbovvbgooogbovbvbbroogbrvvbgrorbbovbrggboggrbbogvrrbbggggbrggggggboogrrovogbrbvbvbrrgogrgoobgbbooobrvrrvggovvggborogvbbroggbbbgrbogrrbobggbggrbovrbvbrrgrrrgobrgbgbobororbgbgvbbbvrrrorgobobovbogrobbrbgogvbobgovrgbgggvggrggbroogvvrvggobobrovrogrorvrborrgoggbrggbrggbgrgbbgbbggoggroogrbvbooorrbobvgbbogovgorvvgggvobovrbrgobvrrobbgbrrbrrrobbgrvrgorbbrbvbvobbogrbgbgrooobvbobgbgboggbrgggbbvbggoogrgrovogrggvbrrrrobrovgboorggrrrbvorgborvbgvvroggbrrrr";

constexpr int distance(Colour from, Colour to)
{
    int steps = static_cast<u_int8_t>(to) - static_cast<uint8_t>(from);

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

void test()
{
    int counts[kCycle] = {0};
    std::string letters = "roygbv";
    std::string rearranged = "";
    Colour position = Colour::R;
    int total = 0;

    for (char letter : example)
    {
        counts[letter2number(letter)]++;
    }

    for (size_t i = 0; i < example.size(); ++i)
    {
        int bestColour = 0;
        int bestDistance = 0;

        for (int colour = 0; colour < kCycle; ++colour)
        {
            if (counts[colour] == 0)
            {
                continue;
            }

            int letterDistance = distance(position, static_cast<Colour>(colour));

            if ( letterDistance > bestDistance )
            {
                bestDistance = letterDistance;
                bestColour = colour;
            }
        }

        counts[bestColour]--;
        rearranged += letters[bestColour];
        total += bestDistance;
        position = static_cast<Colour>(bestColour);

    }

    std::cout << rearranged << "\n";
    std::cout << total << "\n";
    std::ofstream myFile("optimal_distance.txt");

    std::cout << "writing file\n";

    myFile << rearranged;

     
    myFile.close();

}

 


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

    test();
    std::string filename = "";
    std::cout << "Enter filename: ";
    std::cin >> filename;
    std::vector waypoints = readFile(filename);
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

/* 
Unfortunately, you've confirmed the Elves' suspicions: this program simply won't take the robot far enough.

The Elves would just give the robot a longer program, but some of the keys on their keyboard are broken, so they can't type the letters they need. The only thing they can do is rearrange the colors in the existing program.

However, they do know a trick for making the robot travel long distances. Whenever the robot is about to move, it should always get the instruction that would cause it to move the furthest. 
So, if the robot is at an orange waypoint, it would be best if the robot's next instruction were o (for distance 6); if there aren't any o instructions left, the next-best instruction would be r (for distance 5), and so on.

So, your job is to rearrange the colors in the robot's program so that each color causes the robot to move as far as possible. For example, suppose the robot had an initial program of rybryb:

The robot starts at a red waypoint.
The first instruction in the rearranged program could be r (distance 6), y (distance 2), or b (distance 4), so the first instruction should be r.
The next instruction could again be r (distance 6), y (distance 2), or b (distance 4), so the next instruction should be r.
Next, there are no more r instructions left to use; the options are y (distance 2) or b (distance 4). So, the next instruction should be b.
Now, the options are b (distance 6) or y (distance 4), so the next instruction should again be b.
Finally, the only instructions left are all y, so the last two instructions will both be y (distance 4, then distance 6).
So, the program rybryb could be rearranged into rrbbyy, giving a total distance of 32.

Here are a few more examples:

The program vrvbvg could be rearranged into rvvvbg, a total distance of 33.
The program groovyyoyo could be rearranged for a total distance of 55.
The program roygbvroygbvroygbv could be rearranged for a total distance of 103.
Use the Elves' trick to rearrange the instructions in the program. Starting at a red waypoint, what distance would the rearranged program cause the robot to travel?
*/