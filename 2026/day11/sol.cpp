#include <iostream>
#include <fstream>
#include <format>
#include <regex>
#include <exception>

class Input {
private:
    // problem specific data
    long acc;

public:
    Input(char* filepath) 
    : acc(2026)
    {
        std::ifstream ifile(filepath);
        
        std::regex progPattern = std::regex(R"(acc = (acc|-?[0-9]+) ([+-]) (acc|-?[0-9]+)( if acc (>|<) ([+-]?[0-9]+))?)");
        std::smatch matches;

        std::string line;
        long rvalue;
        long condNum;
        long left, right;

        long (*math)(const std::string&, long, long) = 
            [](const std::string& op, long acc, long number) -> long 
            {
                if(op == "+")
                {
                    return acc + number;
                }
                else if (op == "-")
                {
                    return acc - number;
                }
                else
                {
                    throw std::runtime_error("Unexpected operator in math");
                }
            };

        bool (*conditional)(const std::string&, long, long) =
            [](const std::string& op, long acc, long number) -> bool
            {
                if(op == ">")
                {
                    return acc > number;
                }
                else if (op == "<")
                {
                    return acc < number;
                }
                else
                {
                    throw std::runtime_error("Unexpected operator in conditional");
                }
            };

        while(std::getline(ifile, line))
        {
            // should always match
            std::regex_match(line, matches, progPattern);
            // std::cout << std::endl << "read: '" << line << "'" << std::endl;
            // std::cout << "matches.size() = " << matches.size() << std::endl;

            // acc = (acc | number) [+-] (acc | number)
            if (matches[1].str() == "acc")
            {
                left = acc;
                right = std::stol(matches[3].str());
            }
            else 
            {
                left = std::stol(matches[1].str());
                right = acc;
            }

            rvalue = math(matches[2].str(), left, right);
            // std::cout << "rvalue(" << rvalue << ") = " << left << " " << matches[2].str() << " " << right << std::endl; 

            if(matches[4].matched)
            {
                // conditional:
                // acc = (acc | number) [+-] (acc | number) if acc [><] number
                condNum = std::stol(matches[6].str());
                bool condition = conditional(matches[5].str(), acc, condNum);
                rvalue = condition ? rvalue : acc;
                // std::cout << "condition: " << (condition ? "true":"false") << std::endl;
            }
            
            // assign:
            acc = rvalue;
            // std::cout << "acc: " << acc << std::endl;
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
       return acc;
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