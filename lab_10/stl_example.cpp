#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

int main()
{
    std::vector<std::string> names = {"Max", "Luna", "Bella", "Ana", "Robert", "Erik"};
    names.push_back("Rex");

    std::cout << "Count: " << names.size() << std::endl;
    std::cout << "First name: " << names.at(0) << std::endl;

    std::sort(names.begin(), names.end());
    std::cout << "Sorted names:" << std::endl;
    for (const std::string& name : names)
    {
        std::cout << name << std::endl;
    }

    auto position = std::find(names.begin(), names.end(), "Luna");
    if (position != names.end())
    {
        std::cout << "Found: " << *position << std::endl;
    }

    position = std::find(names.begin(), names.end(), "Nora");
    if (position == names.end())
    {
        std::cout << "Nora was not found." << std::endl;
    }

    std::vector<int> ages = {3, 1, 5};
    std::sort(ages.begin(), ages.end());
    std::cout << "Sorted ages:";
    for (int age : ages)
    {
        std::cout << ' ' << age;
    }
    std::cout << std::endl;
}
