#include <iostream>
#include <string>

using namespace std;

// composition - HAS-A or HAS-MANY relationship

// enum only -> casts to int implicitly
//              0      1      2
enum Genre { ROMANCE, SF, THRILLER };
//enum class Genre { ROMANCE, SF, THRILLER }; // for this you are forced to use a switch structure

class Book {
    const string isbn;
    string title = "unknown";
    int pages = 0;
    Genre genre = Genre::ROMANCE;

public:
    Book() : isbn("000") { }

    Book(const string& isbn, const string& title, int pages, Genre genre)
        : isbn(isbn), title(title), genre(genre) {
        if (pages <= 0) {
            throw "A book must have pages.";
        }
    }

    Book(const Book& other) : isbn(other.isbn) {
        this->title = other.title;
        this->genre = other.genre;
        this->pages = other.pages;
    }

    Book& operator=(const Book& other) {
        if (this != &other) {
            this->title = other.title;
            this->genre = other.genre;
            this->pages = other.pages;
        }
        return *this;
    }

    ~Book() {}

    friend ostream& operator<<(ostream& out, const Book& book);

    // by definition: op<< has two params in this order: ostream, Object
    // if it's implemented in the class: op<< now has 3 params: Object (implied, this), ostream, Object
};

ostream& operator<<(ostream& out, const Book& book) {
    out << "isbn: " << book.isbn << endl;
    out << "title: " << book.title << endl;
    out << "no pages: " << book.pages << endl;
    switch (book.genre) {
    case Genre::ROMANCE:
        out << "ROMANCE" << endl;
        break;
    case Genre::SF:
        out << "SF" << endl;
        break;
    case Genre::THRILLER:
        out << "THRILLER" << endl;
        break;
    default:
        out << "unknown genre" << endl;
    }

    return out;
}

class Library
{
    std::string name; // composition, 1-1
    Book** books = nullptr;
    int noBooks = 0;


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

    void setBooks(Book* source[], int noBooks) {
        if (noBooks < 0 || source == nullptr) {
            throw "Provide a valid source of books";
        }
        for (unsigned int i = 0; i < noBooks; i++) {
            if (source[i] == nullptr) {
                throw "Books should be non-null";
            }
        }

        Book** newBooks;
        newBooks = new Book * [noBooks];
        this->noBooks = noBooks;
        for (unsigned int i = 0; i < noBooks; i++) {
            newBooks[i] = new Book(*source[i]); // the const field is the same after creation
        }

        // make sure all dynamic memory is unassigned to not produce memory leaks
        for (unsigned int i = 0; i < noBooks; i++) {
            delete this->books[i];
        }
        delete[] this->books;

        this->books = newBooks;
    }

    ~Library() {
        for (unsigned int i = 0; i < noBooks; i++) {
            delete this->books[i];
        }
        delete[] this->books;
    }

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

    //Book* books;
    //int noBooks = 3;

    //books = new Book[noBooks]; // we create 3 objects of type Book using default ctor
    //// -> 3 objs with isbn "000"

    //Book** books2;
    //books2 = new Book * [noBooks]; // creates 3 pointers to type book that have not been allocated yet

    return 0;
}
