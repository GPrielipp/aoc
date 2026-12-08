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
    int p1() 
    {
       return 1;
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