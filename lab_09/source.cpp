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

    // Default constructor
    Thermostat()
    {
        objectCount++;
    }

    // Parameterized constructor
    Thermostat(const std::string& location, Brand brand,
        float heatingPrice, const double* temperatures, int entriesTemp)
    {
        this->location = location;
        this->brand = brand;
        this->heatingPrice = heatingPrice;

        setTemperatures(temperatures, entriesTemp);

        objectCount++;
    }

    // Copy constructor
    // gets called by default when we pass by value an object of type Thermostat to a function
    // the default behaviour is to copy (SHALLOW-COPY) all fields of the object to the clone
    Thermostat(const Thermostat& obj) : location(obj.location), brand(obj.brand),
        heatingPrice(obj.heatingPrice) {
        std::cout << std::endl << "Copy constructor" << std::endl;

        setTemperatures(obj.temperatures, obj.entriesTemp); // inside a class member function
        // we can directly access the fields of the object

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
            if (temperatures[i] < MIN_TEMPERATURE ||
                temperatures[i] > MAX_TEMPERATURE)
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

    void print() const
    {
        std::string brandName;

        switch (brand)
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
        // -> after break;
        std::cout << location << " | brand: " << brandName
            << " | heating price: " << heatingPrice
            << " | Readings (" << entriesTemp << "):";

        for (int i = 0; i < entriesTemp; i++)
        {
            std::cout << ' ' << temperatures[i];
        }

        std::cout << std::endl;
    }

    // assignment operator
    Thermostat& operator=(const Thermostat& other) {
        //Thermostat example;
        //return example; // -> the object returned is actually a copy of example
        //// the LOCAL (from function stack) example is DESTROYED at the end of the function

        // First check if we are trying to assign the object to itself
        if (this != &other) {
            this->location = other.location;
            this->heatingPrice = other.heatingPrice;
            this->brand = other.brand;
            setTemperatures(other.temperatures, other.entriesTemp);
            // ! DO NOT INCREMENT THE OBJECT COUNTER, BECAUSE this ALREADY EXISTS
        }

        return *this;
    }

    //Thermostat& badExample(const Thermostat& other) {
    //    Thermostat example;
    //    return example; // -> the object returned is actually a reference to example
    //    // !!! BUT, example gets destroyed at the end of the function -> dangling pointer
    //}

    // operator+ -> returns a new object
    Thermostat operator+(double value) {
        Thermostat result = *this; // called copy ctor to create the baseline of my result
        // one way of implementing the addition logic:
        for (unsigned int i = 0; i < result.entriesTemp; i++) {
            result.temperatures[i] += value; // NOTE: should validate with thresholds
        }
        //// another way of implementing the addition logic:
        //result.heatingPrice += value;
        return result;
    }

    Thermostat& operator+=(double value) {
        // we change "this" object
        for (unsigned int i = 0; i < this->entriesTemp; i++) {
            this->temperatures[i] += value;
        }
        return *this;
    }

    friend Thermostat operator+(double value, Thermostat& t);

    // move constructor
    // moves the ownership of dynamic memory from source to newly created object
    Thermostat(Thermostat&& source) {
        // move ownership of dynamic mem
        this->temperatures = source.temperatures; // looks like shallow copy
        source.temperatures = nullptr; // THIS prevents the previous operation from being a shallow copy
        
        this->entriesTemp = source.entriesTemp;
        source.entriesTemp = 0; // because we no longer have temperature entries
        
        this->heatingPrice = source.heatingPrice;
        source.heatingPrice = 0;

        this->brand = source.brand;
        source.brand = Brand::GENERIC;

        // location is a string -> string is wrapper for char* -> 
        this->location = std::move(source.location); // the move function sets source.location in a movable state (makes it an rvalue)
        //source.location = "";
        source.location.clear(); // same thing as previous line, specific member function of class String

        Thermostat::objectCount++;
    }

    Thermostat& operator=(Thermostat&& source) // param is non-const because source changes; && -> rvalue
    {
        if (this != &source) {
            // move ownership of dynamic mem
            delete[] this->temperatures; // this prevents memory leak
            this->temperatures = source.temperatures; // looks like shallow copy
            source.temperatures = nullptr; // THIS prevents the previous operation from being a shallow copy

            this->entriesTemp = source.entriesTemp;
            source.entriesTemp = 0; // because we no longer have temperature entries

            this->heatingPrice = source.heatingPrice;
            source.heatingPrice = 0;

            this->brand = source.brand;
            source.brand = Brand::GENERIC;

            // location is a string -> string is wrapper for char* -> 
            this->location = std::move(source.location); // the move function sets source.location in a movable state (makes it an rvalue)
            //source.location = "";
            source.location.clear(); // same thing as previous line, specific member function of class String
        }

        return *this;
    }

    explicit operator int() const {
        return this->entriesTemp;
    }

    double operator[] (int index) const {
        // check for valid index
        if (index < 0 || index >= this->entriesTemp) {
            throw "ERROR: Invalid index";
        }
        return this->temperatures[index];
    }

    // pre-increment operator
    // ++obj
    Thermostat& operator++() {
        this->heatingPrice += 1;
        return *this;
    }

    // post-increment operator
    // obj++
    Thermostat operator++(int) {
        Thermostat result = *this;
        //++(*this);
        // equivalent with
        this->heatingPrice += 1;
        return result;
    }

    friend std::ostream& operator<<(std::ostream& out, Thermostat& t);

    ~Thermostat()
    {
        delete[] temperatures;
        temperatures = nullptr;
        objectCount--;
    }
};

const float Thermostat::MIN_TEMPERATURE = -50.0F;
const float Thermostat::MAX_TEMPERATURE = 60.0F;

void aFunction(Thermostat a);

unsigned int Thermostat::objectCount = 0;

Thermostat operator+(double value, Thermostat& t) {
    return t + value; // this is possible because I have implemented operator+(double)
}

std::ostream& operator<<(std::ostream& out, Thermostat& t) {
    std::string brandName;

    switch (t.brand)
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
    // -> after break;
    out << t.location << " | brand: " << brandName
        << " | heating price: " << t.heatingPrice
        << " | Readings (" << t.entriesTemp << "):";

    for (int i = 0; i < t.entriesTemp; i++)
    {
        out << ' ' << t.temperatures[i];
    }

    out << std::endl;

    return out;
}

int main()
{
    double readings[] = { 20.5, 21.0, 19.8, 22.1 };

    Thermostat t1;
    Thermostat t2("Living Room", Brand::OMRON, 0.25F, readings, 4);

    t1.print();
    t2.print();

    std::cout << "Objects: " << Thermostat::getObjectCount() << std::endl;

    Thermostat t3(t2);
    t3.print();
    t2.print();

    Thermostat t4 = t2; // copy initialization -> copy ctor gets called ONLY if declaration and initialization is on the same line
    t4.print();

    Thermostat t5;
    t5 = t2; // operator= - assignment operator
    // t5.operator=(t2) -> this operator actually has two params: this (current obj), t2
    t5.print();

    t2 + 1; // t2.operator+(1); -> it returns an object as a result where the addition logic was applied
    t2.print();

    t2 = t2 + 1;
    t2.print();

    t2 += 1; // t2.operator+=(1)
    t2.print();

    t2 = 1 + t2; // params: this, int (double), Thermostat

    Thermostat t6(std::move(t3)); // t6(t3) -> this does not call the move ctor, but the copy ctor
    t6.print();
    t3.print();

    //Thermostat t7 = std::move(t4); // this is actually move ctor as well
    Thermostat t7;
    t7 = std::move(t4);
    t7.print();
    t4.print();

    int entriesT7 = (int)t7; // this is explicit cast
    std::cout << std::endl << "Entries of t7: " << entriesT7 << std::endl;

    double entry = t7[2];
    std::cout << std::endl << "t7[2] = " << entry << std::endl;

    int a = 2;
    std::cout << a << std::endl ; // operator<<(std::cout, a)

    std::cout << t7 << t2; // operator<<(operator<<(cout, t7), t2)
}
