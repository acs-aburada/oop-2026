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
}#include <iostream>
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
    Book() : isbn("000") {}

    Book(const string& isbn, const string& title, int pages, Genre genre)
        : isbn(isbn), title(title), genre(genre) {
        if (pages <= 0) {
            throw "A book must have pages.";
        }
        this->pages = pages;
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

    Library(const Library& other) : name(other.name) {
        noBooks = other.noBooks;

        if (noBooks > 0)
        {
            books = new Book * [noBooks];

            for (int i = 0; i < noBooks; i++)
            {
                books[i] = new Book(*other.books[i]);
            }
        }
    }

    Library& operator=(const Library& other)
    {
        if (this != &other)
        {
            for (int i = 0; i < noBooks; i++)
                delete books[i];

            delete[] books;

            name = other.name;
            noBooks = other.noBooks;
            books = nullptr;

            if (noBooks > 0)
            {
                books = new Book * [noBooks];

                for (int i = 0; i < noBooks; i++)
                    books[i] = new Book(*other.books[i]);
            }
        }

        return *this;
    }

    void setBooks(Book* source[], int noBooks) {
        if (noBooks < 0 || (noBooks > 0 && source == nullptr)) {
            throw "Provide a valid source of books";
        }
        for (unsigned int i = 0; i < noBooks; i++) {
            if (source[i] == nullptr) {
                throw "Books should be non-null";
            }
        }

        Book** newBooks;
        newBooks = new Book * [noBooks];
        
        for (unsigned int i = 0; i < noBooks; i++) {
            newBooks[i] = new Book(*source[i]); // the const field is the same after creation
        }

        // make sure all dynamic memory is unassigned to not produce memory leaks
        if (this->books != nullptr) { // only delete Book pointers if the array of pointers exists!!
            for (unsigned int i = 0; i < this->noBooks; i++) {
                delete this->books[i];
            }
        }
        delete[] this->books;

        this->noBooks = noBooks;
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
    for (int i = 0; i < library.noBooks; i++)
    {
        out << std::endl << "  " << i + 1 << ". " << *library.books[i];
    }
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

    Book oldBook("978-0-13-235088-4", "Old catalogue", 50, Genre::ROMANCE);
    Book old2Book("128-0-13-233088-4", "Old catalogue 2", 30, Genre::ROMANCE);
    Book* oldBooks[] = { &oldBook, &old2Book };

    Library l("Library");
    l.setBooks(oldBooks, 2);
    cout << l;

    return 0;
}
