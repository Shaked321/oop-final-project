#ifndef BOOK_H
#define BOOK_H
#include "Date.h"
#include "User.h"
#include <iostream>
#include <string>

using namespace std;

class Library_DB;



// Book Class

class Book {
private:
    const string m_isbn;
    string m_bookName;
    string m_publisher;
    unsigned m_availableCopies;
    unsigned m_maxLoanDurationDays;
    unsigned m_likes;

public:
    Book(const string& isbn = "", const string& bookName = "", const string& publisher = "",
        unsigned availableCopies = 0, unsigned maxLoanDurationDays = 0, unsigned likes = 0);   //C-tor
    
    Book(const Book& other);    //CC
    ~Book();                    //D-tor
    
    //Getters
    const string& getISBN() const;
    const string& getBookName() const;
    const string& getPublisher() const;
    const unsigned getAvailableCopies() const;
    const unsigned getMaxLoanDuration() const;
    const unsigned getLikes() const;

    //Setters
    void setPublisher(const string& publisher);
    void setAvailableCopies(unsigned copies);
    void setMaxLoanDuration(unsigned days);
    void setBookName(const string& bookName);
    void incrementAvailableCopies();
    void decrmentAvailableCopies();
    void incrementLikes();
   
    //Print
    void printDetails(const Library_DB& DB) const;
	

};

#endif