#include <iostream>
#include <fstream>
#include <format>

class Input {
private:
    // problem specific data
public:
    Input(char* filepath) 
    {
        std::ifstream ifile(filepath);

        std::string line;
        while(!ifile.eof())
        {
            // read data
            ifile >> line;
        }

        ifile.close();
    }

    ~Input() 
    {
        // clean up problem specific data
    }

    // add methods as needed
};

int part1(const Input& input);
int part2(const Input& input);

int main(int argc, char* argv[])
{
    if (argc != 2) {
        std::cerr << std::format("usage: {} <input filepath>", argv[0]) << std::endl;
        return 1;
    }

    Input input(argv[1]);
    
    std::cout << "part 1: " << part1(input) << std::endl;
    std::cout << "part 2: " << part2(input) << std::endl;

    return 0;
}

int part1(const Input& input) {



    return 1;
}

int part2(const Input& input) {



    return 2;
}