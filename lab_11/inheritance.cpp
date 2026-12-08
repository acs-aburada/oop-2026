#include <iostream>
#include <vector>
#include <string>

using namespace std;


class GameCharacter {
    string name = "";
    int level = 0;
    float health = 0.0F;
public:
    GameCharacter() = default;

    explicit GameCharacter(const string& name) { // use const string, you will run into issues testing in main
        this->name = name;
    }

    string getName() const { return name; }
    int getLevel() const { return level; }
    float getHealth() const { return health; }

    void setName(string name) { this->name = name; }
    void setLevel(int level) { this->level = level; }
    void setHealth(float health) { this->health = health; }

    // virtual methods take advantage of LATE-BINDING -> determining behaviour at RUNTIME
    virtual void walk() const {
        cout << endl << this->name << " - Generic game character is walking";
    }

    // a pure virtual method is a method which has no implementation
    // a class with at LEAST one pure virtual method is an ABSTRACT class
    // abstract classes cannot instantiate objects -> see new compiler errors
    // furthermore, all derivated classes MUST override the pure virtual method
    virtual void takeHit() = 0;

    friend ostream& operator<<(ostream& os, const GameCharacter& gc);

     ~GameCharacter() {
        cout << endl << "GameCharacter destructor\n";
    }
};

ostream& operator<<(ostream& out, const GameCharacter& gc) {
    out << endl;
    out << "name: " << gc.name << endl;
    out << "level: " << gc.level << endl;
    out << "health: " << gc.health << endl;

    return out;
}

// the access specifier for inheritance sets the access level for inherited methods and attributes
// public -> everything as is
// protected -> public becomes protected, protected & private stay the same
// private (what we get by default if we don't specify anything) -> everything private
class Mage : public GameCharacter {
    vector<string> items;
    float mana = 10.0F;

public:
    Mage(const string& name): GameCharacter(name) {

    }

    void addItem(const string& item) {
        this->items.push_back(item); // adds element in array at the end
    }

    void setItems(string* items, int size) {
        if (items != nullptr && size > 0) {
            this->items.clear(); // free memory
            for (int i = 0; i < size; i++) {
                this->items.push_back(items[i]);
            }
        }
        cout << endl << "new size of items: " << this->items.size() << endl;
    }

    void removeItem(int index) {
        if (index < 0 || index >= this->items.size()) {
            throw "Index out of bounds!";
        }
        this->items.erase(this->items.begin() + index);
    }

    void removeLastItem() {
        if (!this->items.empty()) {
            this->items.pop_back();
        }
    }

    // when we use virtual methods, we need to use override to signal the compiler to verify
    void walk() const override {
        cout << endl << (this->getName()) << " - Mage is walking";
    }

    void takeHit() override {
        if (this->getHealth() > 0.0F) {
            this->setHealth(this->getHealth() - 2);
        }
    }

    friend ostream& operator<<(ostream& out, const Mage& mage);

    ~Mage() {
        cout << endl << "Mage destructor\n";
    }
};

ostream& operator<<(ostream& out, const Mage& mage) {
    out << endl;
    out << (GameCharacter&)mage << endl;
    out << "mana: " << mage.mana << endl;
    out << "items: ";
    // two ways to display using vector container
    // for (unsigned int i = 0; i < mage.items.size(); i++) {
    //     out << mage.items[i] << " ";
    // }

    // OR

    for (auto it = mage.items.begin(); it != mage.items.end(); it++) {
        out << *it << endl;
    }
    out << endl;

    return out;
}

class Knight : public GameCharacter {
    bool sword = true;
public:
    Knight(const string& name): GameCharacter(name) { }

    void walk() const override {
        cout << endl << (this->getName()) << " - Knight is walking";
    }

    void takeHit() override {
        this->setHealth(0);
    }

    bool hasSword() const { return sword; }
};

int main() {
    // GameCharacter gc("generic");
    // gc.walk();
    // cout << gc;

    Mage m("Gandalf");
    m.walk();
    cout << m;

    // upcasting - two ways
    GameCharacter& upcastRef = m;
    GameCharacter* upcastPtr = &m;

    upcastRef.walk();
    upcastPtr->walk();

    upcastRef.setHealth(15.0F);
    cout << upcastRef;
    upcastRef.takeHit();
    cout << upcastRef; // see that the op<< has EARLY-BINDING due to not being a virtual method

    Knight k("Lancelot");
    GameCharacter& upcastRef2 = k;
    upcastRef2.setHealth(15.0F);
    cout << upcastRef2;
    upcastRef2.takeHit();
    cout << upcastRef2;

    // downcasting - NOT RECOMMENDED
    // downcasting a valid case
    // Mage -> Char -> Mage
    Mage* m2 = dynamic_cast<Mage*>(&upcastRef);
    // if valid, will be non-null
    if (m2 != nullptr) {
        m2->addItem("wand");
        cout << *m2; // dereference because it is a pointer
    } else {
        cout << endl << "Downcast failed";
    }

    // invalid downcast
    Knight* k2 = dynamic_cast<Knight*>(&upcastRef);
    if (k2 != nullptr) {
        cout << k2->hasSword() << endl;
    } else {
        cout << endl << "Downcast failed";
    }

    GameCharacter *ptr = new Mage("another mage");
    delete ptr;

    cout << endl << "after destructors";

    return 0;
}
