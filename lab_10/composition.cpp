#include <iostream>
#include <string>

class Library
{
    std::string name;

public:
    Library(const std::string& name) : name(name) {}

    Library(const Library& other) : name(other.name) {}

    Library& operator=(const Library& other)
    {
        if (this != &other)
        {
            name = other.name;
        }
        return *this;
    }

    ~Library() {}

    friend std::ostream& operator<<(std::ostream& out, const Library& library);
};

std::ostream& operator<<(std::ostream& out, const Library& library)
{
    out << "Library: " << library.name;
    return out;
}

int main()
{
    Library library("Campus");
    std::cout << library << std::endl;
    return 0;
}
