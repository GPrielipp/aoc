#include <iostream>
#include <fstream>
#include <format>
#include <vector>

class Input {
private:
    // problem specific data
    std::vector<std::vector<bool>> forest; // it is ROWSxCOLS
    unsigned int ROWS, COLS;

    bool isBox(int col, int row, int gap)
    {
        // countBoxes will guarantee x & y + gap are in bounds
        return forest.at(row    ).at(col    ) &&
               forest.at(row    ).at(col+gap) &&
               forest.at(row+gap).at(col    ) &&
               forest.at(row+gap).at(col+gap); 
    }

    int countBoxes(int gap)
    {
        int count = 0;
        for(unsigned int row = 0; row < ROWS - gap-1; row++)
        {
            for(unsigned int col = 0; col < COLS - gap-1; col++)
            {
                count += isBox(col, row, gap);
            }
        }
        return count;
    }

public:
    Input(char* filepath) 
    : forest{}
    {
        std::ifstream ifile(filepath);
        
        std::string line;
        int row = 0;
        while(!ifile.eof())
        {
            // read data
            ifile >> line;
            if(COLS == 0) COLS=line.length();
            std::vector<bool> trees;
            for(unsigned int col = 0; col < line.length(); col++)
            {
                trees.push_back(line.at(col) == '#');
            }
            forest.push_back(trees);
            row++;
        }
        ROWS = row;

        ifile.close();
    }

    ~Input() 
    {
        // clean up problem specific data
    }

    // add methods as needed
    int p1() 
    {
       int count = 0;
        for(unsigned int gap = 1; gap < COLS; gap++) 
       {
            count += countBoxes(gap);
       }
       return count;
    }

    int p2()
    {
        return 2;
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