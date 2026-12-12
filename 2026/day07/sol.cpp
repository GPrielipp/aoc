#include <iostream>
#include <fstream>
#include <format>
#include <unordered_map>
#include <vector>
#include <string>
#include <regex>
#include <unordered_set>
#include <functional>
#include <stdexcept>
#include <typeinfo>

class Node;

class Point
{
private:
    int x, y;

public:
    Point(int x_, int y_)
    : x(x_), y(y_) {}
    ~Point() {}

    friend Point operator+(Point lhs, const Point& rhs) 
    {
        return Point(lhs.x + rhs.x, lhs.y + rhs.y);
    }

    Point operator/(const int scalar)
    {
        return Point(x / scalar, y / scalar);
    }

    static Point midpoint(const Point& A, const Point& B)
    {
        return (A + B) / 2;
    }

    friend std::ostream& operator<< (std::ostream& os, const Point& point)
    {
        os << point.x << "," << point.y;
        return os;
    }
};

// get rid of Node / Graph dual dependency
using NodeLookup = std::function<const Node*(const std::string&)>;

class Node
{
private:
    std::string name;

public:
    Node(std::string name_)
    : name(name_) {}
    virtual ~Node() {}

    virtual Point getPos(const NodeLookup& lookup) const { return Point(-1, -1); }
    virtual void addEdge(const Node* node) { throw std::runtime_error(std::format("Unable to add edge of '{}' to '{}'", typeid(node).name(), typeid(this).name())); }    

    const std::string& getName()
    {
        return name;
    }

    bool operator==(const Node& other) const { return name == other.name; }
};

class ConcreteNode : public Node
{
private:
    Point location;

public:
    ConcreteNode(std::string name, int x, int y)
    : Node(name), location(Point(x, y))
    {}

    Point getPos(const NodeLookup& lookup) const { return location; }
};

class OffsetNode : public Node
{
private:
    Point offset;
    std::string offsetNode;

public:
    OffsetNode(std::string name, int xoff, int yoff, std::string offsetFromNode)
    : Node(name), offset(Point(xoff, yoff)), offsetNode(offsetFromNode)
    {}

    Point getPos(const NodeLookup& lookup) const { return offset + lookup(offsetNode)->getPos(lookup); }
};

class MidpointNode : public Node
{
private:
    std::string A;
    std::string B;

public:
    MidpointNode(std::string name, std::string _A, std::string _B)
    : Node(name), A(_A), B(_B) {}

    Point getPos(const NodeLookup& lookup) const 
    {
        return Point::midpoint(lookup(A)->getPos(lookup), lookup(B)->getPos(lookup));
    }
};

class IndirectNode : public Node
{
private:
    std::vector<const Node*> edges;

public:
    IndirectNode(std::string name)
    : Node(name), edges(std::vector<const Node*>())
    {}

    Point getPos(const NodeLookup& lookup) const
    {
        for(const Node* node : edges)
        {
            try {
                return node->getPos(lookup);
            } catch (std::exception e){

            }
        }
    }

    void addEdge(const Node* node)
    {
        edges.push_back(node);
    }
};

class Graph 
{
private:
    // std::unordered_map<Node, std::vector<Node>> edges;
    std::unordered_map<std::string, Node*> nodes;

public:
    Graph() 
    : nodes(std::unordered_map<std::string, Node*>())
    {}

    ~Graph()
    {
        for(const std::pair<const std::string, Node*>& el : nodes)
        {
            delete el.second;
        }
    }
    
    static Graph* parse(std::ifstream& ifile)
    {
        Graph* graph = new Graph();

        std::vector<std::regex> rules  = {
            std::regex(R"(([A-Z]+) is at ([0-9]+),([0-9]+))"), // concrete
            std::regex(R"(([A-Z]+) is ([+-][0-9]+),([+-][0-9]+) from ([A-Z]+))"), // offset
            std::regex(R"(([A-Z]+) is between ([A-Z]+) and ([A-Z]+))"), // midpoint
        };

        std::string line;
        int nodeType;
        std::smatch matches;
        int duplicates = 0; // on left side
        while(std::getline(ifile, line))
        {
            nodeType = 0;
            // only going to match one of the cases
            for(; nodeType < 3; nodeType++)
            {
                if(std::regex_search(line, matches, rules.at(nodeType))) break;
            }

            // need to figure out how to handle these
            if(graph->contains(matches[1].str())) duplicates++;

            switch(nodeType)
            {
                case 0:
                    // concrete type
                    graph->addNode( new ConcreteNode(matches[1].str(), std::stoi(matches[2].str()), std::stoi(matches[3].str())) );
                    break;
                case 1:
                    // offset type
                    graph->addNode( new OffsetNode(matches[1].str(), std::stoi(matches[2].str()), std::stoi(matches[3].str()), matches[4].str()) );
                    break;
                case 2:
                    // midpoint type
                    graph->addNode( new MidpointNode(matches[1].str(), matches[2].str(), matches[3].str()) );
                    break;
                default:
                    //error
                    std::cerr << "An error occurred!!" << std::endl;
                    break;
            }
        }

        std::cout << "Duplicates (left side): " << duplicates << std::endl;

        return graph;
    }

    bool contains(const std::string& nodeName)
    {
        return nodes.contains(nodeName);
    }

    void addNode(Node* node)
    {
        nodes.emplace(node->getName(), node);
    }

    const Node* getNode(const std::string& nodeName)
    {
        return nodes.at(nodeName);
    }

};

class Input {
private:
    // problem specific data
    Graph* graph;

public:
    Input(char* filepath) 
    {
        std::ifstream ifile(filepath);
        
        graph = Graph::parse(ifile);

        ifile.close();
    }

    ~Input() 
    {
        // clean up problem specific data
        delete graph;
    }

    // add methods as needed
    Point p1() 
    {
       const Node* SHOVEL = graph->getNode("SHOVEL");
       return SHOVEL->getPos([&](const std::string name) { return graph->getNode(name); });
    }

    Point p2()
    {
        const Node* X = graph->getNode("X");
        return X->getPos([&](const std::string name) { return graph->getNode(name); });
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