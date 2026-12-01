#include <iostream>
#include <string>

class Animal
{
    std::string name;
    int age;
    float weight;
    float* vetCosts = nullptr;
    int visitCount = 0;

public:
    Animal(const std::string& name, int age, float weight,
        const float* vetCosts = nullptr, int visitCount = 0)
        : name(name), age(age), weight(weight)
    {
        if (age < 0 || weight <= 0)
        {
            throw "Age must be non-negative and weight must be positive.";
        }
        setVetCosts(vetCosts, visitCount);
    }

    Animal(const Animal& other)
        : name(other.name), age(other.age), weight(other.weight)
    {
        setVetCosts(other.vetCosts, other.visitCount);
    }

    Animal& operator=(const Animal& other)
    {
        if (this != &other)
        {
            name = other.name;
            age = other.age;
            weight = other.weight;
            setVetCosts(other.vetCosts, other.visitCount);
        }
        return *this;
    }

    virtual ~Animal()
    {
        delete[] vetCosts;
        std::cout << "~Animal: " << name << std::endl;
    }

    const std::string& getName() const
    {
        return name;
    }

    void setName(const std::string& newName)
    {
        name = newName;
    }

    const float* getVetCosts() const
    {
        return vetCosts;
    }

    int getVisitCount() const
    {
        return visitCount;
    }

    void setVetCosts(const float* costs, int count)
    {
        if (count < 0 || (count > 0 && costs == nullptr))
        {
            throw "Provide a non-negative visit count and the costs.";
        }
        for (int i = 0; i < count; i++)
        {
            if (costs[i] < 0)
            {
                throw "Vet costs cannot be negative.";
            }
        }

        float* replacement = nullptr;
        if (count > 0)
        {
            replacement = new float[count];
            for (int i = 0; i < count; i++)
            {
                replacement[i] = costs[i];
            }
        }
        delete[] vetCosts;
        vetCosts = replacement;
        visitCount = count;
    }

    virtual void makeSound() const = 0;

    virtual void display(std::ostream& out) const
    {
        out << "name: " << name << " | age: " << age << " | weight: " << weight;
        out << " | vet costs (" << visitCount << "):";
        for (int i = 0; i < visitCount; i++)
        {
            out << ' ' << vetCosts[i];
        }
    }
};

std::ostream& operator<<(std::ostream& out, const Animal& animal)
{
    animal.display(out);
    return out;
}

int main()
{
    return 0;
}
