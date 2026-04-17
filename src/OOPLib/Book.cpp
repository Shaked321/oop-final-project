#include "Book.h"
#include "LibraryDB.h"

class Library_DB;

// C-tor

Book::Book(const string& isbn, const string& bookName, const string& publisher,
	unsigned availableCopies, unsigned maxLoanDurationDays, unsigned likes)
	: m_isbn(isbn), m_bookName(bookName),
	m_publisher(publisher), m_availableCopies(availableCopies), 
		m_maxLoanDurationDays(maxLoanDurationDays),m_likes(likes) 
	{}

// CC
Book::Book(const Book& other)
	: m_isbn(other.m_isbn), m_bookName(other.m_bookName), 
	m_publisher(other.m_publisher),m_availableCopies(other.m_availableCopies), 
	m_maxLoanDurationDays(other.m_maxLoanDurationDays),m_likes(other.m_likes)
{}

// D-tor
Book::~Book() {}


// Getters
const string& Book::getISBN() const
{
	return m_isbn;
}

const string& Book::getBookName() const
{
	return m_bookName;
}

const string& Book::getPublisher() const
{
	return m_publisher;
}

const unsigned Book::getAvailableCopies() const
{
	return m_availableCopies;
}

const unsigned Book::getMaxLoanDuration() const
{
	return m_maxLoanDurationDays;
}

const unsigned Book::getLikes() const
{
	return m_likes;
}

// Setters
void Book::setAvailableCopies(unsigned copies)
{
	m_availableCopies = copies;
}

void Book::setMaxLoanDuration(unsigned days)
{
	m_maxLoanDurationDays = days;
}

void Book::setBookName(const string& bookName)
{
	m_bookName = bookName;
}

void Book::setPublisher(const string& publisher)
{
	m_publisher = publisher;
}

void Book::incrementAvailableCopies(){
	m_availableCopies++;
}

void Book::decrmentAvailableCopies() {
	m_availableCopies--;
}

void Book::incrementLikes()
{
	m_likes++;
}


//Print
void Book::printDetails(const Library_DB& DB) const
{
    DB.printBookByISBN(m_isbn);
}









