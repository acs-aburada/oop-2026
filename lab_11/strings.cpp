#include <iostream>
#include <string>

int main()
{
    std::string text = "Hello";

    std::cout << "Initial text: " << text << std::endl;
    std::cout << "size(): " << text.size() << std::endl;
    std::cout << "length(): " << text.length() << std::endl;
    std::cout << "empty(): " << (text.empty() ? "yes" : "no") << std::endl;
    std::cout << "at(1): " << text.at(1) << std::endl;

    text.append(" world");
    std::cout << "append(\" world\"): " << text << std::endl;

    text += "!";
    std::cout << "+= \"!\": " << text << std::endl;

    std::cout << "substr(6, 5): " << text.substr(6, 5) << std::endl;
    std::cout << "Text after substr: " << text << std::endl;

    std::string::size_type position = text.find("world");
    if (position != std::string::npos)
    {
        std::cout << "find(\"world\"): " << position << std::endl;
    }

    if (text.find("Cat") == std::string::npos)
    {
        std::cout << "\"Cat\" was not found." << std::endl;
    }

    text.replace(6, 5, "C++");
    std::cout << "replace(6, 5, \"C++\"): " << text << std::endl;

    text.insert(5, ",");
    std::cout << "insert(5, \",\"): " << text << std::endl;

    text.erase(5, 1);
    std::cout << "erase(5, 1): " << text << std::endl;

    text.clear();
    std::cout << "empty() after clear(): " << (text.empty() ? "yes" : "no") << std::endl;

    return 0;
}
