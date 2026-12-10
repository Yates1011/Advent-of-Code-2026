#include <iostream>
#include <queue>
#include <map>
#include <string>
#include <vector>

/* 

[A]: When pressed, appends A to the displayed value. (If the displayed value was 0, it is replaced with A instead.) So, if the screen currently shows 0, pushing [3] once would change the value to 3, and pushing it a second time would change the value to 33.
[*A]: When pressed, multiplies the displayed value by A. If the screen currently shows 0, pushing [*11] once would leave the value as 0; if the screen currently shows 123, pushing [*11] would change the value to 1353.
[/A]: When pressed, divides the displayed value by A, rounded down. If the screen currently shows 118, pushing [/7] would change the value to 16; pushing [/7] again would change the value to 2.
[A->B]: When pressed, replaces all instances of A in the displayed value with B. If the screen currently shows 101, pushing [1->8] would change the value to 808. If the screen currently shows 0, pushing [0->8] would change the value to 8.

*/

struct State {
    long long val;
    int presses;
    std::string path;
};

long long do_display(long long val)
{

}


long long do_bksp(long long val) 
{
    return val / 10;
}

long long do_oct(long long val) 
{
    if (val == 0) return 0;
    long long res = 0, place = 1;
    while (val > 0) 
    {
        res += (val % 8) * place;
        val /= 8;
        place *= 10;
    }
    return res;
}


int main() {
    std::queue<State> q;
    std::map<long long, std::string> visited; //  sorts key

    // Start at 0 with 0 presses
    q.push({0, 0, "(no buttons pushed)"});
    visited[0] = "(no buttons pushed)";

    int max_presses = 3;

    std::vector<std::string> buttons = {"[9]", "[*9]", "[/2]", "[1->9]", "[oct]", "[bksp]"};

    while (!q.empty()) 
    {
        State curr = q.front();
        q.pop();

        if (curr.presses == max_presses) continue;

        for (const std::string& btn : buttons) 
        {
            long long next_val = apply_button(curr.val, btn);

            // Only record and keep exploring if we haven't seen next_val yet
            if (visited.find(next_val) == visited.end())
            {
                std::string next_path = (curr.presses == 0) ? btn : curr.path + btn;
                visited[next_val] = next_path;
                q.push({next_val, curr.presses + 1, next_path});
            }
        }
    }


    for (const auto& [num, seq] : visited)
    {
        std::cout << num << ": " << seq << "\n";
    }
}
