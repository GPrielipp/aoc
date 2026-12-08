#include <iostream>
#include <fstream>
#include <format>
#include <unordered_map>
#include <vector>

class Input {
private:
    // problem specific data
    int M; // max count
    std::vector<std::vector<int>> buckets;

public:
    Input(char* filepath) 
    {
        std::ifstream ifile(filepath);
        std::unordered_map<int, int> counts;
        
        int line;
        while(!ifile.eof())
        {
            // read data
            ifile >> line;
            if(counts.contains(line)) counts[line]++;
            else counts[line] = 1;

            if(counts.at(line) > M) M = counts.at(line);
        }

        ifile.close();

        buckets = std::vector<std::vector<int>>(M + 1);

        // put elements in bucket
        for(const std::pair<const int, int>& el : counts)
        {
            int num = el.first, count = el.second;

            buckets.at(count).push_back(num);
        }
    }

    ~Input() 
    {
        // clean up problem specific data
    }

    // add methods as needed
    int p1() 
    {
        // get elements from the end of the bucket
        int product = 1;
        int count = 0;
        for(int idx = M; count < 3 && idx > 0; idx--)
        {
            std::vector<int> bucket = buckets.at(idx);

            if (bucket.size() > 0 && count + bucket.size() <= 3) 
            {
                for(auto val : bucket) 
                {
                    count++;
                    product *= val;
                }
            }
            else if(bucket.size() != 1) 
            {
                std::cerr << "ERROR BUCKET INCORRECT SIZE (" << bucket.size() << ")" << std::endl;
                std::cerr << idx << ": ";
                for(auto el=bucket.begin(); el != bucket.end(); el++) std::cerr << (el != bucket.begin() ? std::format(", {}", *el) : std::format("{}", *el));
                std::cerr << std::endl;
            }
        }

        return product;
    }

    int p2()
    {
// get elements from the end of the bucket
        int product = 1;
        int count = 0;
        for(int idx = 1; count < 3 && idx < M; idx++)
        {
            std::vector<int> bucket = buckets.at(idx);

            if (bucket.size() > 0 && count + bucket.size() <= 3) 
            {
                for(auto val : bucket) 
                {
                    count++;
                    product *= val;
                }
            }
            else if(bucket.size() != 1) 
            {
                std::cerr << "ERROR BUCKET INCORRECT SIZE (" << bucket.size() << ")" << std::endl;
                std::cerr << idx << ": ";
                for(auto el=bucket.begin(); el != bucket.end(); el++) std::cerr << (el != bucket.begin() ? std::format(", {}", *el) : std::format("{}", *el));
                std::cerr << std::endl;
            }
        }

        return product;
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