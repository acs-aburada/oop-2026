#include <iostream>
#include <string>

enum class Brand { GENERIC, OMRON, BEURER };

class Thermostat
{
    std::string location = "Unknown";
    Brand brand = Brand::GENERIC;
    float heatingPrice = 0.0F;
    double* temperatures = nullptr;
    int entriesTemp = 0;
    static unsigned int objectCount;

public:
    static const float MIN_TEMPERATURE;
    static const float MAX_TEMPERATURE;

    Thermostat()
    {
        objectCount++;
    }

    Thermostat(const std::string& location, Brand brand,
        float heatingPrice, const double* temperatures, int entriesTemp)
    {
        this->location = location;
        this->brand = brand;
        this->heatingPrice = heatingPrice;
        setTemperatures(temperatures, entriesTemp);
        objectCount++;
    }

    Thermostat(const Thermostat& obj) : location(obj.location), brand(obj.brand),
        heatingPrice(obj.heatingPrice)
    {
        std::cout << std::endl << "Copy constructor" << std::endl;
        setTemperatures(obj.temperatures, obj.entriesTemp);
        objectCount++;
    }

    void setTemperatures(const double* temperatures, int entriesTemp)
    {
        if (entriesTemp < 0)
        {
            throw "Number of entries cannot be negative.";
        }
        if (entriesTemp > 0 && temperatures == nullptr)
        {
            throw "Temperature array cannot be nullptr.";
        }
        for (int i = 0; i < entriesTemp; i++)
        {
            if (temperatures[i] < MIN_TEMPERATURE
                || temperatures[i] > MAX_TEMPERATURE)
            {
                throw "Temperature is outside the allowed range.";
            }
        }

        double* newTemperatures = nullptr;
        if (entriesTemp > 0)
        {
            newTemperatures = new double[entriesTemp];
            for (int i = 0; i < entriesTemp; i++)
            {
                newTemperatures[i] = temperatures[i];
            }
        }
        delete[] this->temperatures;
        this->temperatures = newTemperatures;
        this->entriesTemp = entriesTemp;
    }

    double* getTemperatures() const
    {
        if (this->entriesTemp > 0) {
            double* result = new double[this->entriesTemp];
            for(unsigned int i = 0; i < this->entriesTemp; i++)
            {
                result[i] = this->temperatures[i];
            }
            return result;
        } else {
            return nullptr;
        }
    }

    int getEntriesTemp() const
    {
        return entriesTemp;
    }

    static unsigned int getObjectCount()
    {
        return objectCount;
    }

    friend std::ostream& operator<<(std::ostream& out, const Thermostat& thermostat);
    friend std::istream& operator>>(std::istream& in, Thermostat& thermostat);

    void print() const
    {
        std::cout << *this << std::endl;
    }

    Thermostat& operator=(const Thermostat& other)
    {
        if (this != &other)
        {
            this->location = other.location;
            this->heatingPrice = other.heatingPrice;
            this->brand = other.brand;
            setTemperatures(other.temperatures, other.entriesTemp);
        }
        return *this;
    }

    Thermostat operator+(double value)
    {
        Thermostat result = *this;
        result += value;
        return result;
    }

    Thermostat& operator+=(double value)
    {
        for (int i = 0; i < entriesTemp; i++)
        {
            double adjusted = temperatures[i] + value;
            if (adjusted < MIN_TEMPERATURE || adjusted > MAX_TEMPERATURE)
            {
                throw "Temperature is outside the allowed range.";
            }
        }
        for (int i = 0; i < entriesTemp; i++)
        {
            temperatures[i] += value;
        }
        return *this;
    }

    ~Thermostat()
    {
        delete[] temperatures;
        temperatures = nullptr;
        objectCount--;
    }
};

const float Thermostat::MIN_TEMPERATURE = -50.0F;
const float Thermostat::MAX_TEMPERATURE = 60.0F;
unsigned int Thermostat::objectCount = 0;

std::ostream& operator<<(std::ostream& out, const Thermostat& thermostat)
{
    std::string brandName;
    switch (thermostat.brand)
    {
    case Brand::GENERIC:
        brandName = "GENERIC";
        break;
    case Brand::OMRON:
        brandName = "OMRON";
        break;
    case Brand::BEURER:
        brandName = "BEURER";
        break;
    default:
        brandName = "UNKNOWN";
    }

    out << thermostat.location << " | brand: " << brandName
        << " | heating price: " << thermostat.heatingPrice
        << " | Readings (" << thermostat.entriesTemp << "):";
    for (int i = 0; i < thermostat.entriesTemp; i++)
    {
        out << ' ' << thermostat.temperatures[i];
    }
    return out;
}

std::istream& operator>>(std::istream& in, Thermostat& thermostat)
{
    Thermostat temporary;
    int brandNumber = 0;

    std::cout << "Location (one word):" << std::endl;
    in >> temporary.location;
    if (!in)
    {
        throw "Could not read the location.";
    }

    std::cout << "Brand ("
        << (int)Brand::GENERIC << "=GENERIC, "
        << (int)Brand::OMRON << "=OMRON, "
        << (int)Brand::BEURER << "=BEURER):" << std::endl;
    in >> brandNumber;
    if (!in)
    {
        throw "Invalid brand number.";
    }
    Brand selectedBrand = (Brand)brandNumber;
    switch (selectedBrand)
    {
    case Brand::GENERIC:
    case Brand::OMRON:
    case Brand::BEURER:
        temporary.brand = selectedBrand;
        break;
    default:
        throw "Invalid brand number.";
    }

    std::cout << "Heating price (0 or greater):" << std::endl;
    in >> temporary.heatingPrice;
    if (!in || temporary.heatingPrice < 0)
    {
        throw "Heating price must be a non-negative number.";
    }

    std::cout << "Number of temperature readings (0 or greater):" << std::endl;
    in >> temporary.entriesTemp;
    if (!in || temporary.entriesTemp < 0)
    {
        throw "Reading count must be a non-negative integer.";
    }

    if (temporary.entriesTemp > 0)
    {
        temporary.temperatures = new double[temporary.entriesTemp];
    }
    for (int i = 0; i < temporary.entriesTemp; i++)
    {
        std::cout << "Temperature " << i + 1 << " ("
            << Thermostat::MIN_TEMPERATURE << " to "
            << Thermostat::MAX_TEMPERATURE << "):" << std::endl;
        in >> temporary.temperatures[i];
        if (!in)
        {
            throw "Could not read a temperature.";
        }
        if (temporary.temperatures[i] < Thermostat::MIN_TEMPERATURE
            || temporary.temperatures[i] > Thermostat::MAX_TEMPERATURE)
        {
            throw "Temperature is outside the allowed range.";
        }
    }

    thermostat = temporary;
    return in;
}

int main()
{
    try
    {
        double readings[] = {20.5, 21.0, 19.8, 22.1};
        Thermostat thermostat1("Living Room", Brand::OMRON, 0.25F, readings, 4);
        std::cout << "Before input: " << thermostat1 << std::endl;

        std::cin >> thermostat1;
        std::cout << "After input: " << thermostat1 << std::endl;
        std::cout << "Objects: " << Thermostat::getObjectCount() << std::endl;
    }
    catch (const char* message)
    {
        std::cerr << message << std::endl;
        return 1;
    }
}
