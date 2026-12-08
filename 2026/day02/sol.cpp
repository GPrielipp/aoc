#include <iostream>
#include <fstream>
#include <format>
#include <unordered_map>

class Input {
private:
    // problem specific data
    std::ifstream ifile;
    int counts[6];
    int progLen;

    int distance(int id, int seq) 
    {
        return id == seq ? 6 : (id + 6 - seq) % 6; // see part1 for explanations
    }

public:
    Input(char* filepath) 
    : counts{}, progLen(0)
    {
        ifile.open(filepath);
    }

    ~Input() 
    {
        // clean up problem specific data
        ifile.close();
    }

    // add methods as needed
    int p1() 
    {
        // roygbv (repeating infinitely);
        // start at r
        int traveled = 0;
        char instruction;
        int seq = 0; // 'r' ; mod 6 world; ie, where in the seq are we currently at

        std::unordered_map<char, int> distances = {
            {'r', 0},
            {'o', 1},
            {'y', 2},
            {'g', 3},
            {'b', 4},
            {'v', 5},
        };

        while(ifile >> instruction && instruction != '\n') 
        {
            int id = distances.at(instruction);
            // for part 2
            counts[id]++;

            traveled += distance(id, seq);
            seq = id;

            progLen++;
        }

       return traveled;
    }

    int p2()
    {
        int traveled = 0;
        int seq = 0; // r
        int nextSeq = 0;

        std::string roygbv = "roygbv";

        for(int i = 0; i < 6; i++)
        {
            // find next non-zero'd seq with max value
            int maxDist = 0;
            for(int newSeq = 0; newSeq < 6; newSeq++)
            {
                if(newSeq != seq && counts[newSeq] != 0 && distance(newSeq, seq) > maxDist) 
                {
                    maxDist = distance(newSeq, seq);
                    nextSeq = newSeq;
                }
            } 

            traveled += distance(nextSeq, seq) + 6  * (counts[seq]-1);
            counts[seq] = 0;
            seq = nextSeq;
        }

        return traveled;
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