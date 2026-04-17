#ifndef LIBRARY_DB_H
#define LIBRARY_DB_H

#include "Date.h"
#include "Book.h"
#include <unordered_map>
#include <vector>
#include <map>


// ==========================
// Library Management Class
// ==========================

class Library_DB {
private:

	struct LoanHistory {
		const string isbn;
		const string startDate;
		const string endDate;
		LoanHistory(const string& isbn, const string& startDate, const string& endDate);
	};
	struct ActiveLoan {
		const string isbn;
		const string startDate;
		const string dueDate;
		ActiveLoan(const string& isbn, const string& startDate, const string& dueDate);
	};
	struct Reservation {
		const unsigned orderNumber;
		const string isbn;
		Reservation(unsigned orderNumber, const string& isbn);
	};

	//General
	unordered_map<string, Book*> m_Books; //all the books in system, key:isbn
	unordered_map<string, Librarian*> m_Librarians; //all the librarians in system, key:id
	unordered_map<string, Loaner*> m_Loaners; //all the loaners in system, key:id

	unordered_multimap<string, pair<string, ActiveLoan*>> m_activeLoans;//all the active loans in system, key=due date  value = id ,ActiveLoan
	unordered_map<string, map<unsigned, pair<string, Reservation*>>> m_reservation; //all the reservations in system,
																					//key: isbn , value = (key = order number ,value = id, reservation)
	unordered_multimap<string, pair<string, string>> m_reservedForPickup;//all the books that are reserved(saved) for pickup, key: isbn, value = id,pickup date
	unordered_map<string, Book*> m_availableBooksForLoaners;//all the books that available for loaners in system, key:isbn

	//For every loaner
	unordered_map<string, vector<ActiveLoan*>> m_loanerActiveLoans;  //key=id ,value = ActiveLoan
	unordered_map<string, vector<LoanHistory*>> m_LoanHistory;		 //key = id ,value = LoanHistory
	unordered_map<string, vector<Reservation*>> m_loanerReservations;//key=id ,value = Reservation

	//For every book
	unordered_map<string, vector<string>> m_category_Books; //key: category name , value = isbn ,needed for printing
	unordered_map<string, vector<string>> m_book_Categories; //key: isbn , value = categories ,needed for printing

	unordered_map<string, vector<string>> m_author_Books; //key: author name, value = isbn
	unordered_map<string, vector<string>> m_book_authors; //key: isbn , value = authors

	static unsigned orderNumber;
	static void updateOrderNumber();

	//load data from files 
	void loadBooksFromFile();
	void loadReservationsBooksFromFile();
	void loadLibrariansFromFile();
	void loadLoanersFromFile();
	void loadReservedForPickup();
	void loadLoanerFiles();
	void loadStaticVariablesFromFile();
	
	//save data to files
	void saveBooksToFile();
	void saveLibrariansToFile();
	void saveLoanersToFile();
	void saveReservedForPickup();
	void saveLoanerFiles();
	void saveReservationsBooksToFile();
	void saveStaticVariablesToFile();

	//free memory of data base
	void cleanupDatabase();

	//order management
	void OverdueBookReturns();
	void updateBookQueue(const string& isbn, unsigned size = 1);
	void CheckExpiredReservations();
	void handleLoanerReservedPickup(Loaner* loaner);
	

	template <typename T>
	static void deletePointerMap(unordered_map<string, T*>& container) {
		typename unordered_map<string, T*>::iterator It = container.begin();
		for (; It != container.end(); It++) {
			delete It->second;
		}
	}
	template <typename T>
	static void deletePointerVector(unordered_map<string, vector<T*>>& container) {
		typename unordered_map<string, vector<T*>>::iterator It = container.begin();
		for (; It != container.end(); It++) {
			if (!It->second.empty()) {
				typename vector<T*>::iterator vecIt;
				for (vecIt = It->second.begin(); vecIt != It->second.end(); vecIt++) {
					delete* vecIt;
				}
			}
		}
	}
	
public:
	Library_DB();
	~Library_DB();
	
	//login
	int Signin(const string& ID, const string& Password);

	void incrementLikes(const string& input);

	void RmLoanerfromReservedforPickup(const string& loanerID);
	void RmLoanerfromReservations(const string& loanerID);
	void RmLoanerfromActiveLoans(const string& loanerID);
	void RmLoanerfromLoanHistory(const string& loanerID);

	void RmBookfromReservedforPickup(const string& isbn);
	void RmBookfromAvailableBooks(const string& isbn);
	void RmBookfromReservations(const string& isbn);
	void RmBookfromActiveLoans(const string& isbn);
	void RmBookfromCategories(const string& isbn);
	void RmBookfromAuthors(const string& isbn);

	void addActiveLoan(const string& loanerID, const string& isbn);
	void RmActiveLoan(const ActiveLoan* activeloan, const string& loanerID);//only remove from m_activeloans
	void addLoanHistory(const ActiveLoan* activeloan, const string& loanerID);
	void addReservation(const string& loanerID, const string& isbn); // Add a reservation for a book
	bool checkMaxLoans(const string& loanerID, unsigned& size_loans) const; //michsa
	

	//for book
	void updateAuthorCategoryByNewBook(const string& isbn, const string& newCategories, const string& newAuthors ,char delimeter);
	void replaceAllAuthorsforbook(const string& isbn, const string& newValue);
	void addNewAuthorforbook(const string& isbn, const string& newValue);
	void RmAuthorforbook(const string& isbn, const string& newValue);
	void replaceAllCategoriesforbook(const string& isbn, const string& newValue);
	void addNewCategoryforbook(const string& isbn, const string& newValue);
	void RmCategoryforbook(const string& isbn, const string& newValue);

	void cancelReservationByISBN(const string& loanerID, const string& isbn); // Cancel a reservation
	void cancelReservationByName(const string& loanerID, const string& bookName); // Cancel a reservation

	
	//print functions
	void printBookByISBN(const string& isbn) const;
	void printReservations(const string& loanerId) const;
	void printActiveLoans(const string& loanerID) const; // Print all active loans of a specific loaner
	void printLoanHistory(const string& loanerID) const; // Print loan history of a specific loaner
	void printBooksByCategory(const string& categoryName, int& count) const;
	void printMoreBooksByCategory(const string& categoryName, int& count) const;

	
	//Loan management
	void requestBookLoanByISBN(const string& loanerID, const string& isbn); // Request to loan a book
	void requestBookLoanByName(const string& loanerID, const string& bookName);
	void returnBookByISBN(const string& loanerID, const string& isbn); // Return a loaned book
	void returnBookByName(const string& loanerID, const string& bookName);


	//Book management
	void addBook(Book* book); // Add a new book to the system
	void updateBookDetails(const string& isbn, const string& field, const string& newValue); // Update book details
	void removeBook(const string& isbn); // Remove a book from the system

	//Loaner management
	void addLoaner(Loaner* loaner); // Add a new loaner to the system
	void removeLoaner(const string& loanerID); // Remove a loaner from the system

	//Librarian management
	void addLibrarian(Librarian* librarian); // Add a new librarian to the system
	
	//Category management
	void addCategory(const string& category); // Add a new book category
	void removeCategory(const string& category); // Remove a book category

	//Search functions for everyone
	void searchBooks(const string& searchText) const; 
	void searchCategories(const string& searchText) const;
	void searchAuthors(const string& searchText) const;
	
	//only for librarian
	void searchReservedforPickup(const string& searchText) const;
	void searchLibrarians(const string& searchText) const;
	void searchLoaners(const string& searchText) const;
	
	//for loaner - librarian use this functions also
	void searchResevation(const string& loanerID, const string& searchText) const;
	void searchActiveloan(const string& loanerID, const string& searchText) const;
	void searchLoanhistory(const string& loanerID, const string& searchText) const;


	void searchForLoaner(const string& loanerID,const string& searchText) const;
	void searchForLibrarian(const string& searchText) const;

	//help functions- find object
	Librarian* findLibrarianById(const string& id);
	Loaner* findLoanersById(const string& id);
	Book* findBookByISBN(const string& isbn);
	Book* findBookByName(const string& bookName);
	Book* findBookAvailable(const string& isbn); // Check if a book is available for loan
	const Book* findBookByISBN(const string& isbn) const;

	// 3 non-trivial functions 
	void hardestBookToGet() const; //for client
	void top3Books() const; //for client
	void bestLibrarian() const; //for librarian
};

//help function
bool isSubstring(const string& mainStr, const string& subStr);
void split_to_vector(const string& str, char delimiter, vector<string>& words);
void trim(string& s);
#endif // LIBRARY_DB_H
