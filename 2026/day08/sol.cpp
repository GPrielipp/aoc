#include <iostream>
#include <fstream>
#include <format>
#include <string>
#include <vector>
#include <algorithm>
#include <math.h>

class Input {
private:
    // problem specific data
    std::string seed;
    uint passStart;
    uint passLen;

    long triangle(const long n)
    {
        return n * (n + 1) / 2;
    }

    uint seedIdx(long index) 
    {
        const int seedlen = seed.length();
        while(index >= 0) 
        {
            const long q = (sqrtl(index * 8 + 1) - 1) / 2;
            const long r = index - triangle(q);
            index = q * 2 - r - seedlen;
        }
        return index + seedlen;
    }

public:
    Input(char* filepath) 
    {
        std::ifstream ifile(filepath);
        
        /**
         * file format:
         * Seed: xxxxxxx
         * Password start: XXXX
         * Password length: XXXX
         */

        char junkBuf[18]; // "Password length: \0" <-- max length
        
        ifile.read(junkBuf, 6); // "Seed: "
        ifile >> seed;

        ifile.read(junkBuf, 16); // "Password start: "
        ifile >> passStart;

        ifile.read(junkBuf, 17); // "Password length: "
        ifile >> passLen;

        ifile.close();
        // junk buf freed when out of scope
    }

    ~Input() 
    {
        // clean up problem specific data
    }

    // add methods as needed
    std::string p1() 
    {
        // // naive solution (gonna take a lot of memory, possible crash)
        // std::vector<char> sequence(seed.begin(), seed.end());
        // unsigned int pos = 0;
        // unsigned int step = 1;

        // while(sequence.size() < passLen + passStart )
        // {
        //     sequence.reserve(sequence.size() + step);
        //     sequence.insert( 
        //         sequence.end(), 
        //         std::make_reverse_iterator(sequence.begin() + pos + step), // the end of the sequence we want to reverse
        //         std::make_reverse_iterator(sequence.begin() + pos) // the start of the sequence we want to reverse
        //     );

        //     pos++;
        //     step++;
        // }

        // // for(auto ch : sequence) std::cout << ch;
        // // std::cout << std::endl;

        // // need to create a permanent owner of the data
        // return std::string(sequence.begin() + passStart - 1, sequence.begin() + passStart - 1 + passLen);

        // solution requires finding which character each index maps back onto in the seed
        std::string password = "";
        const int seedlen = seed.length();
        for(long passIdx = passStart-1; passIdx < passStart - 1 + passLen; passIdx++)
        {
            // calculate the seed index
            password += seed.at( seedIdx(passIdx - seedlen) );
        }
        return password;
    }

    std::string p2()
    {
        long newStart = passStart - 1 + 100000000000000;
        // solution requires finding which character each index maps back onto in the seed
        std::string password = "";
        const int seedlen = seed.length();
        for(long passIdx = newStart; passIdx < newStart + passLen; passIdx++)
        {
            // calculate the seed index
            password += seed.at( seedIdx(passIdx - seedlen) );
        }
        return password;
    }
};

int main(int argc, char* argv[])
{
    if (argc != 2) {
        std::cerr << std::format("usage: {} <input filepath>", argv[0]) << std::endl;
        return 1;
    }

    Input input(argv[1]);
    
    std::cout << "part 1: " << input.p1() << std::endl;
    std::cout << "part 2: " << input.p2() << std::endl;

    return 0;
}