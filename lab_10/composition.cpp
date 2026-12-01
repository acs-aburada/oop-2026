#include <iostream>
#include <string>

class Car
{
    std::string model;
    int year;
    float* serviceCosts = nullptr;
    int serviceCount = 0;

public:
    Car(const std::string& model, int year,
        const float* serviceCosts = nullptr, int serviceCount = 0)
        : model(model), year(year)
    {
        if (year <= 0)
        {
            throw "Car year must be positive.";
        }
        setServiceCosts(serviceCosts, serviceCount);
    }

    Car(const Car& other)
        : model(other.model), year(other.year)
    {
        setServiceCosts(other.serviceCosts, other.serviceCount);
    }

    Car& operator=(const Car& other)
    {
        if (this != &other)
        {
            model = other.model;
            year = other.year;
            setServiceCosts(other.serviceCosts, other.serviceCount);
        }
        return *this;
    }

    ~Car()
    {
        delete[] serviceCosts;
        std::cout << "~Car: " << model << std::endl;
    }

    const float* getServiceCosts() const
    {
        return serviceCosts;
    }

    int getServiceCount() const
    {
        return serviceCount;
    }

    void setServiceCosts(const float* costs, int count)
    {
        if (count < 0 || (count > 0 && costs == nullptr))
        {
            throw "Provide a non-negative service count and its costs.";
        }
        for (int i = 0; i < count; i++)
        {
            if (costs[i] < 0)
            {
                throw "Service costs cannot be negative.";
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
        delete[] serviceCosts;
        serviceCosts = replacement;
        serviceCount = count;
    }

    friend std::ostream& operator<<(std::ostream& out, const Car& car);
};

std::ostream& operator<<(std::ostream& out, const Car& car)
{
    out << car.model << " | year: " << car.year;
    out << " | service costs (" << car.serviceCount << "):";
    for (int i = 0; i < car.serviceCount; i++)
    {
        out << ' ' << car.serviceCosts[i];
    }
    return out;
}

int main()
{
    try
    {
        float costs[] = {120.0F, 250.0F};
        Car car1("Hatchback", 2020, costs, 2);
        std::cout << car1 << std::endl;
    }
    catch (const char* message)
    {
        std::cerr << message << std::endl;
        return 1;
    }
}
