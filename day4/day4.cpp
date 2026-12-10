#include <iostream>
#include <string>
#include <fstream>

int solve_barcode(const std::string& barcode)
{
    int length = barcode.size();

    for (int i = 1; i <= length; i++)
    {
        bool isValid = true;

        // Check each instruction slot (0 to i - 1)
        for (int j = 0; j < i; j++)
        {
            char expected_char = '?';
            int pos = j;

            while (pos < length)
            {
                if (barcode[pos] != '?')
                {
                    if (expected_char == '?')
                    {
                        expected_char = barcode[pos];
                    }
                    else if (barcode[pos] != expected_char)
                    {
                        isValid = false;
                        break;
                    }
                }
                pos += i;
            }

            if (!isValid)
            {
                break;
            }
        }

        if (isValid)
        {
            return i; // Found the minimum number of instructions!
        }
    }

    return length;
}

int main()
{
    std::ifstream myReadFile("barcodes.txt");
    if (!myReadFile) {
        std::cerr << "Error opening barcodes.txt\n";
        return 1;
    }

    std::string full_barcode;
    std::string line;


    while (std::getline(myReadFile, line)) 
    {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        full_barcode += line;
    }


    std::cout << "Part 2 Answer: " << solve_barcode(full_barcode) << "\n";

    return 0;
}
