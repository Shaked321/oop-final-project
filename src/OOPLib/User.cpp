
#include "LibraryDB.h"
#include "User.h"
#include <sstream>



//User Class

User::User(const string& id, const string& name, const string& password) //C-tor
	:m_id(id), m_name(name), m_password(password)
{
}

//Getters
const string& User::getId() const
{
	return m_id;
}
const string& User::getName() const
{
	return m_name;
}
const string& User::getPassword() const
{
	return m_password;
}

// Setters
void User::setName(const string& newName)
{
	m_name = newName;
}
void User::setPassword(const string& newPassword)
{
	m_password = newPassword;
}


//Print methods
void User::printBookDetails(Library_DB& DB, const string& isbn) const
{
	DB.printBookByISBN(isbn);
}

void User::printBooksByCategory(Library_DB& DB, const string& categoryName, int& count) const
{
	DB.printBooksByCategory(categoryName, count);
}

void User::printMoreBooks(Library_DB& DB, const string& categoryName, int& count) const
{
	DB.printMoreBooksByCategory(categoryName, count);
}


//update personal details of user
void User::updateUserInfo(const string& userId, const string& field, const string& newValue) {
	if (this->m_id == userId)
	{
		if (field == "name")
		{
			m_name = newValue;
		}
		else if (field == "password")
		{
			m_password = newValue;
		}
	}
	
}




// Loaner  Class


Loaner::Loaner(const string& id, const string& name, const string& password) //C-tor
	:User(id, name, password)
{}
Loaner::~Loaner() {}		//D-tor


// Loan func
void Loaner::loanBookByISBN(Library_DB& DB, const string& userId, const string& isbn)
{
	DB.requestBookLoanByISBN(userId, isbn);
}

void Loaner::loanBookByName(Library_DB& DB, const string& userId, const string& bookName)
{
	DB.requestBookLoanByName(userId, bookName);
}

// Search
void Loaner::search(Library_DB& DB, const string& searchText) const {
	DB.searchForLoaner(m_id, searchText);
}

//Return book
void Loaner::returnBookByISBN(Library_DB& DB, const string& userId, const string& isbn)
{
	DB.returnBookByISBN(userId, isbn);
}
void Loaner::returnBookByName(Library_DB& DB, const string& userId, const string& bookName)
{
	DB.returnBookByName(userId, bookName);
}

//Cancel reservation
void Loaner::cancelReservationByISBN(Library_DB& DB, const string& userId, const string& isbn)
{
	DB.cancelReservationByISBN(userId, isbn);
}
void Loaner::cancelReservationByName(Library_DB& DB, const string& userId, const string& bookName)
{
	DB.cancelReservationByName(userId, bookName);
}


//Print methods
void Loaner::printActiveLoans(Library_DB& DB, const string& userId) const
{
	DB.printActiveLoans(userId);
}
void Loaner::printReservations(Library_DB& DB, const string& userId) const
{
	DB.printReservations(userId);
}
void Loaner::printLoanHistory(Library_DB& DB, const string& userId) const
{
	DB.printLoanHistory(userId);
}



//Librarian Class

unsigned Librarian::MaxBooksPerLoaner = 3;

Librarian::Librarian(const string& id, const string& name, const string& password, unsigned numOfClients) //-Ctor
	:User(id, name, password),m_numOfClients(numOfClients)
{}

Librarian::~Librarian() {}					 //D-tor

//Getters
unsigned Librarian::getnumOfClients(){
	return m_numOfClients;
}

unsigned Librarian::getMaxLoans() {
    return MaxBooksPerLoaner;
}

//Setters
void Librarian::setMaxLoans(unsigned newMaxLoans)
{
	try {
		if (newMaxLoans > 0) {
			MaxBooksPerLoaner = newMaxLoans;
		}
		else {
			throw "Max books per loaner must be greater than zero.";
		}
	}
	catch (const string& str) {
		cout << str << endl;
	}
}

//Book management
void Librarian::addBook(Library_DB& DB, Book* book)
{
	DB.addBook(book);
}

void Librarian::updateBook(Library_DB& DB, const string& isbn, const string& field, const string& newValue)
{
    DB.updateBookDetails(isbn, field, newValue);
}

void Librarian::removeBook(Library_DB& DB, const string& isbn)
{
    DB.removeBook(isbn);
}

//Client management
void Librarian::addClient(Library_DB& DB, Loaner* loaner)
{
    m_numOfClients++;
    DB.addLoaner(loaner);
}
void Librarian::removeClient(Library_DB& DB, const string& loanerId)
{
    DB.removeLoaner(loanerId);
}

//Category management 
void Librarian::addCategory(Library_DB& DB, const string& category)
{
	DB.addCategory(category);
}
void Librarian::removeCategory(Library_DB& DB, const string& category)
{
	DB.removeCategory(category);
}


// Search
void Librarian::search(Library_DB& DB, const string& searchText) const {
	DB.searchForLibrarian(searchText);
}
