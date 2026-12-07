#include <iostream>
#include <string>

using namespace std;

// inheritance -> IS-A

// animal vs dog -> dog IS-A animal

class Animal
{
protected:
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
        std::cout << std::endl << "~Animal: " << name << std::endl;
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

    void display() const
    {
        cout << "name: " << name << " | age: " << age << " | weight: " << weight;
        cout << " | vet costs (" << visitCount << "):";
        for (int i = 0; i < visitCount; i++)
        {
            cout << ' ' << vetCosts[i];
        }
        cout << endl;
    }

    virtual void display2() const
    {
        cout << "name: " << name << " | age: " << age << " | weight: " << weight;
        cout << " | vet costs (" << visitCount << "):";
        for (int i = 0; i < visitCount; i++)
        {
            cout << ' ' << vetCosts[i];
        }
        cout << endl;
    }
};

class Dog : public Animal {
    string breed;
    bool trained;

public:
    Dog(const string& name, int age, float weight, const string& breed, bool trained) 
        : Animal(name, age, weight)
    {
        this->breed = breed;
        this->trained = trained;
    }

    // display1 is not a virtual method, overriding is done without the keyword "override"
    void display() const {
        cout << "name: " << name << " | age: " << age << " | weight: " << weight;
        cout << " | vet costs (" << visitCount << "):";
        for (int i = 0; i < visitCount; i++)
        {
            cout << ' ' << vetCosts[i];
        }
        cout << endl << "breed: " << breed;
        cout << " | isTrained: " << trained;
        cout << endl;
    }

    // display2 is a virtual method in base class so we must use keyword override
    void display2() const override {
        cout << "name: " << name << " | age: " << age << " | weight: " << weight;
        cout << " | vet costs (" << visitCount << "):";
        for (int i = 0; i < visitCount; i++)
        {
            cout << ' ' << vetCosts[i];
        }
        cout << endl << "breed: " << breed;
        cout << " | isTrained: " << trained;
        cout << endl;
    }
};

int main()
{
    Animal a("Animal", 2, 2.1);
    a.display();
    a.display2();

    cout << endl << endl;

    Animal* b = &a;
    b->display();
    b->display2();

    cout << endl << endl;

    Dog d("Dog", 3, 10, "husky", true);
    d.display();
    d.display2();

    cout << endl << endl;

    Animal* dp = &d;
    dp->display(); // because it is not a virtual function, it will use the Animal implementation
    dp->display2();

    return 0;
}

// in C++ you can do multiple inheritance
// class D can inherit both B and C

//  BUT:

//                     A - base
//                   /   \
//                  B     C
//                  \     /
//                     D
