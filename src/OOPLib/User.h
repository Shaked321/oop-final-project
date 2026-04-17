#ifndef USER_H
#define USER_H


#include "Date.h"
#include <iostream>
#include <string>

using namespace std;

class Book;
class Library_DB;



// Base class for user, abstract class

class User {
protected:
    const string m_id;
    string m_name;
    string m_password;

public:
    User(const string& id, const string& name, const string& password); //C-tor
    virtual ~User() = 0 {}; //pure virtual func

    // Getters
    const string& getId() const;
    const string& getName() const;
    const string& getPassword() const;

    // Setters
    void setName(const string& newName);
    void setPassword(const string& newPassword);

    //Print data
    virtual void printBookDetails(Library_DB& DB, const string& isbn) const;
    virtual void printBooksByCategory(Library_DB& DB, const string& categoryName, int& count) const;
    virtual void printMoreBooks(Library_DB& DB, const string& categoryName, int& count) const;
    virtual void updateUserInfo(const string& userId, const string& field, const string& newValue);
    
    //
    virtual void search(Library_DB& DB, const string& searchText) const = 0; //pure virtual func
   
};


// Loaner class

class Loaner : public User {
    
public:
    Loaner(const string& id, const string& name, const string& password); //C-tor
    ~Loaner(); //D-tor
   
    //loan book
    void loanBookByISBN(Library_DB& DB, const string& userId, const string& isbn);
    void loanBookByName(Library_DB& DB, const string& userId, const string& bookName);
    
    //return book
    void returnBookByISBN(Library_DB& DB, const string& userId, const string& isbn);
    void returnBookByName(Library_DB& DB, const string& userId, const string& bookName);
    
    //cancel reservations
    void cancelReservationByISBN(Library_DB& DB, const string& userId, const string& isbn);
    void cancelReservationByName(Library_DB& DB, const string& userId, const string& bookName);
    
    // print data of loaner
    void printActiveLoans(Library_DB& DB, const string& userId) const;
    void printReservations(Library_DB& DB,const string& userId) const;
    void printLoanHistory(Library_DB& DB, const string& userId) const;
   
    //search data
    void search(Library_DB& DB, const string& searchText) const;
};


//Librarian Class

class Librarian : public User {
private:
	static unsigned MaxBooksPerLoaner; // Shared among all librarians, connected to setMaxLoans function
    unsigned m_numOfClients; //amount of clients librarian added

public:
    Librarian(const string& id, const string& name, const string& password, unsigned m_numOfClients = 0); //C-tor
	~Librarian(); //D-tor

	// Getters 
	unsigned getnumOfClients();
	static unsigned getMaxLoans();

    //Setters
	static void setMaxLoans(unsigned newMaxLoans);

	// Book Management
	void addBook(Library_DB& DB, Book* book);
	void updateBook(Library_DB& DB, const string& isbn, const string& field, const string& newValue);
	void removeBook(Library_DB& DB, const string& isbn);

	// Loaner Management
    void addClient(Library_DB& DB, Loaner* loaner);
    void removeClient(Library_DB& DB, const string& loanerId);

	// Category Management
	void addCategory(Library_DB& DB, const string& category);
	void removeCategory(Library_DB& DB, const string& category);

	// Search
    void search(Library_DB& DB, const string& searchText) const;
};

#endif
