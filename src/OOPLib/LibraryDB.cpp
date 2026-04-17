#include "LibraryDB.h"
#include "Date.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <unordered_map>
#include <vector>
#include <map>


using namespace std;

unsigned Library_DB::orderNumber = 0;

//Load Files
void Library_DB::loadBooksFromFile() {
	try {
		ifstream file("Books.csv");
		if (!file.is_open()) {
			throw ios_base::failure("Error opening Books.csv");
		}

		string line;
		getline(file, line); // Skip headers

		while (getline(file, line)) {
			stringstream ss(line);
			string isbn, name, authorsStr, publisher, categoryStr;
			unsigned availableCopies, maxLoanDuration, likes;

			getline(ss, isbn, ',');
			getline(ss, name, ',');
			getline(ss, authorsStr, ',');
			getline(ss, publisher, ',');
			getline(ss, categoryStr, ',');

			if (!(ss >> availableCopies)) {
				throw invalid_argument("Invalid availableCopies format in Books.csv");
			}

			ss.ignore();

			if (!(ss >> maxLoanDuration)) {
				throw invalid_argument("Invalid maxLoanDuration format in Books.csv");
			}

			ss.ignore();

			if (!(ss >> likes)) {
				throw invalid_argument("Invalid likes format in Books.csv");
			}
			// Create a Book object dynamically
			Book* book = new Book(isbn, name, publisher, availableCopies, maxLoanDuration, likes);
			m_Books[isbn] = book; // Store in system
			if (availableCopies > 0) {
				m_availableBooksForLoaners[isbn] = book;
			}
			updateAuthorCategoryByNewBook(isbn, categoryStr, authorsStr, '|');

		}
		file.close();
	}
	catch (const invalid_argument& e) {
		cout << "Format Error: " << e.what() << endl;
	}
	catch (const ios_base::failure& e) {
		cout << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while loading books." << endl;
	}
}
void Library_DB::loadReservationsBooksFromFile() {
	try {
		unordered_map<string, Book*>::iterator it = m_Books.begin();
		while (it != m_Books.end())
		{
			string isbn = it->first;
			string file_name = isbn + "_reservations.csv";
			ifstream file(file_name);
			if (!file.is_open()) {
				throw ios_base::failure("Error opening file: " + file_name);
			}

			string line;
			getline(file, line); // Skip headers

			while (getline(file, line)) {
				stringstream ss(line);
				unsigned ordernumber;
				string idLoaner;


				if (!(ss >> ordernumber)) {
					throw invalid_argument("Invalid orderNumber format in " + file_name);
				}
				ss.ignore();
				getline(ss, idLoaner, ',');

				Reservation* reservation = new Reservation(ordernumber, isbn);
				m_reservation[isbn].insert({ ordernumber,  make_pair(idLoaner, reservation) });
			}
			file.close();
			it++;
		}
	}
	catch (const invalid_argument& e) {
		cout << "Format Error: " << e.what() << endl;
	}
	catch (const ios_base::failure& e) {
		cout << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while loading reservations for books." << endl;
	}
}
void Library_DB::loadLibrariansFromFile() {
	try {
		ifstream file("Librarians.csv");
		if (!file.is_open()) {
			throw ios_base::failure("Error opening Librarians.csv");
		}

		string line;
		getline(file, line); // Skip headers

		while (getline(file, line)) {
			stringstream ss(line);
			string id, name, password;
			unsigned numOfClients;

			getline(ss, id, ',');
			getline(ss, name, ',');
			getline(ss, password, ',');

			/*if (!(ss >> MaxBooksPerLoaner)) {
				throw invalid_argument("Invalid MaxBooksPerLoaner format in Librarians.csv");
			}*/
			//ss.ignore();
			if (!(ss >> numOfClients)) {
				throw invalid_argument("Invalid MaxBooksPerLoaner format in Librarians.csv");
			}
			ss.ignore();
			Librarian* librarian = new Librarian(id, name, password, numOfClients);
			//librarian->setMaxLoans(MaxBooksPerLoaner);
			m_Librarians[id] = librarian;
		}
		file.close();
	}
	catch (const invalid_argument& e) {
		cout << "Format Error: " << e.what() << endl;
	}
	catch (const ios_base::failure& e) {
		cout << "File Error: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while loading librarians." << endl;
	}
}
void Library_DB::loadLoanersFromFile() {
	try {
		ifstream file("Loaners.csv");
		if (!file.is_open()) {
			throw ios_base::failure("Error opening Loaners.csv");
		}

		string line;
		getline(file, line); // Skip headers

		while (getline(file, line)) {
			stringstream ss(line);
			string id, name, password;

			getline(ss, id, ',');
			getline(ss, name, ',');
			getline(ss, password, ',');

			Loaner* loaner = new Loaner(id, name, password);
			m_Loaners[id] = loaner;
			m_loanerActiveLoans[id] = vector<ActiveLoan*>();
			m_loanerReservations[id] = vector<Reservation*>();
			m_LoanHistory[id] = vector<LoanHistory*>();
		}
		file.close();
	}
	catch (const ios_base::failure& e) {
		cout << "File Error: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while loading loaners." << endl;
	}
}
void Library_DB::loadLoanerFiles() {
	unordered_map<string, Loaner*>::iterator it;
	for (it = m_Loaners.begin(); it != m_Loaners.end(); ++it) {
		string id = it->first;
		Loaner* loaner = it->second;

		try {
			/// Loading loan history file
			string loanHistoryFile = id + "_loanHistory.csv";
			ifstream loanHistoryStream(loanHistoryFile);

			if (!loanHistoryStream.is_open()) {
				throw ios_base::failure("Error opening file: " + loanHistoryFile);
			}

			string line;
			getline(loanHistoryStream, line); // Skip headers

			while (getline(loanHistoryStream, line)) {
				stringstream ss(line);
				string isbn, startDate, endDate;
				getline(ss, isbn, ',');
				getline(ss, startDate, ',');
				getline(ss, endDate, ',');
				LoanHistory* loanHistory = new LoanHistory(isbn, startDate, endDate);
				m_LoanHistory[id].emplace_back(loanHistory);
			}
			loanHistoryStream.close();

			/// Loading active loan file
			string activeLoanFile = id + "_loans.csv";
			ifstream activeLoanStream(activeLoanFile);

			if (!activeLoanStream.is_open()) {
				throw ios_base::failure("Error opening file: " + activeLoanFile);
			}

			getline(activeLoanStream, line); // Skip headers

			while (getline(activeLoanStream, line)) {
				stringstream ss(line);
				string isbn, startDate, dueDate;
				getline(ss, isbn, ',');
				getline(ss, startDate, ',');
				getline(ss, dueDate, ',');
				ActiveLoan* activeLoan = new ActiveLoan(isbn, startDate, dueDate);
				m_loanerActiveLoans[id].emplace_back(activeLoan);
				m_activeLoans.insert({ dueDate,make_pair(id,activeLoan) });

			}
			activeLoanStream.close();

			/// Loading reservation file
			string reservationFile = id + "_reservations.csv";
			ifstream reservationStream(reservationFile);

			if (!reservationStream.is_open()) {
				throw ios_base::failure("Error opening file: " + reservationFile);
			}

			getline(reservationStream, line); // Skip headers

			while (getline(reservationStream, line)) {
				stringstream ss(line);
				string ordernumber;
				string isbn;

				getline(ss, ordernumber, ',');

				//if (ss.fail()) { // Check if the parsing failed
				//	throw invalid_argument("Invalid order number in file: " + reservationFile);
				//}				

				//ss.ignore(); // Skip the comma
				getline(ss, isbn, ',');

				Reservation* reservation = new Reservation(stoi(ordernumber), isbn);
				m_loanerReservations[id].emplace_back(reservation);
				m_reservation[isbn].insert({ stoi(ordernumber),make_pair(id,reservation) });
			}
			reservationStream.close();
		}
		catch (const invalid_argument& e) {
			cout << "Format Error: " << e.what() << endl;
		}
		catch (const ios_base::failure& e) {
			cout << e.what() << endl;
		}
		catch (...) {
			cout << "Unknown error occurred while loading Loaners Files." << endl;
		}
	}
}
void Library_DB::loadReservedForPickup() {
	try {
		ifstream file1("ReservedForPickup.csv");
		if (!file1.is_open()) {
			throw ios_base::failure("Error opening ReservedForPickup.csv");
		}
		string line;
		getline(file1, line); // Skip headers

		while (getline(file1, line)) {
			stringstream ss(line);
			string isbn, id, pickup_date;

			getline(ss, isbn, ',');
			getline(ss, id, ',');
			getline(ss, pickup_date, ',');

			if (m_Loaners.find(id) == m_Loaners.end() || m_Books.find(isbn) == m_Books.end()) {
				throw runtime_error("Invalid loaners or books");
			}

			m_reservedForPickup.insert({ isbn, make_pair(id,pickup_date) });
		}
		file1.close();
	}
	catch (const ios_base::failure& e) {
		cout << "File Error: " << e.what() << endl;
	}
	catch (const exception& e) {
		cout << "Error: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while loading Reservations For Pickup." << endl;
	}
}
void Library_DB::loadStaticVariablesFromFile() {
	try {
		ifstream file("StaticVariables.csv");
		if (!file.is_open()) {
			throw ios_base::failure("Error opening StaticVariables.csv for reading");
		}

		string line;
		while (getline(file, line)) {
			stringstream ss(line);
			string key, value;

			if (getline(ss, key, ',') && getline(ss, value)) {
				if (key == "MaxBooksPerLoaner") {
					Librarian::setMaxLoans(stoi(value));
				}
				else if (key == "OrderNumber") {
					orderNumber = stoi(value);
				}
			}
		}

		file.close();
		/*cout << "Static variables successfully loaded from file." << endl;*/
	}
	catch (const exception& e) {
		cout << "Error loading StaticVariables.csv: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while loading StaticVariables.csv." << endl;
	}
}

//Save Files
void Library_DB::saveBooksToFile() {
	try {
		ofstream file("Books.csv");
		if (!file.is_open()) {
			throw ios_base::failure("Error opening Books.csv for writing");
		}


		// Write headers
		file << "ISBN,Name,Authors,Publisher,Category,Available Copies,Max Loan Duration Days,Likes" << endl;

		unordered_map<string, Book*>::iterator it;
		for (it = m_Books.begin(); it != m_Books.end(); ++it)
		{
			Book* book = it->second;

			file << book->getISBN() << ","
				<< book->getBookName() << ",";

			unordered_map<string, vector<string>>::iterator itBookAuthors = m_book_authors.find(book->getISBN());
			vector<string>::iterator itAuthors;

			for (itAuthors = itBookAuthors->second.begin(); itAuthors != itBookAuthors->second.end(); itAuthors++)
			{
				file << *itAuthors << "|";
			}

			file << "," << book->getPublisher() << ",";

			unordered_map<string, vector<string>>::iterator itBookCategories = m_book_Categories.find(book->getISBN());
			vector<string>::iterator itCategories;

			for (itCategories = itBookCategories->second.begin(); itCategories != itBookCategories->second.end(); itCategories++)
			{
				file << *itCategories << "|";
			}

			file << "," << book->getAvailableCopies() << ","
				<< book->getMaxLoanDuration() << ","
				<< book->getLikes() << ',' << endl;

		}

		file.close();
		//cout << "Books successfully saved to file." << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while loading Books file." << endl;
	}
}
void Library_DB::saveLibrariansToFile() {
	try {
		ofstream file("Librarians.csv");
		if (!file.is_open()) {
			throw ios_base::failure("Error opening Librarians.csv for writing");
		}

		// Write headers
		file << "ID,Name,Password,Number Of Clients" << endl;

		// Iterate over m_Librarians map and write each librarian's details
		unordered_map<string, Librarian*>::iterator it;
		for (it = m_Librarians.begin(); it != m_Librarians.end(); ++it) {
			Librarian* librarian = it->second;
			file << librarian->getId() << ","
				<< librarian->getName() << ","
				<< librarian->getPassword() << ","
				<< librarian->getnumOfClients() << endl;
		}
		file.close();
		//cout << "Librarians successfully saved to file." << endl;
	}
	catch (const ios_base::failure& e) {
		cout << "File Error: " << e.what() << endl;
	}
	catch (const exception& e) {
		cout << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while saving librarians Files." << endl;
	}
}
void Library_DB::saveLoanersToFile() {
	try {
		ofstream file("Loaners.csv");
		if (!file.is_open()) {
			throw ios_base::failure("Error opening Loaners.csv for writing");
		}

		// Write headers
		file << "ID,Name,Password\n";

		// Iterate over m_Librarians map and write each librarian's details
		unordered_map<string, Loaner*>::iterator it;
		for (it = m_Loaners.begin(); it != m_Loaners.end(); ++it) {
			Loaner* loaner = it->second;
			file << loaner->getId() << ","
				<< loaner->getName() << ","
				<< loaner->getPassword() << endl;
		}

		file.close();
		//cout << "Loaners successfully saved to file." << endl;
	}
	catch (const ios_base::failure& e) {
		cout << "File Error: " << e.what() << endl;
	}
	catch (const exception& e) {
		cout << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while saving Loaners file." << endl;
	}
}
void Library_DB::saveLoanerFiles() {
	unordered_map<string, Loaner*>::iterator it;
	for (it = m_Loaners.begin(); it != m_Loaners.end(); ++it) {
		string id = it->first;
		Loaner* loaner = it->second;

		try {
			/// Saving loan history file
			string loanHistoryFile = id + "_loanHistory.csv";
			ofstream loanHistoryStream(loanHistoryFile);

			if (!loanHistoryStream.is_open()) {
				throw ios_base::failure("Error opening file: " + loanHistoryFile);
			}
			// Write headers
			loanHistoryStream << "ISBN,Start Date,End Date" << endl;

			// Save loan history
			unordered_map<string, vector<LoanHistory*>> ::iterator itloanhistory = m_LoanHistory.find(id);
			if (itloanhistory != m_LoanHistory.end()) {
				vector<LoanHistory*>::iterator historyIt = itloanhistory->second.begin();
				for (; historyIt != itloanhistory->second.end(); ++historyIt) {
					LoanHistory* loanhistory = *historyIt;
					loanHistoryStream << loanhistory->isbn << ","
						<< loanhistory->startDate << ","
						<< loanhistory->endDate << endl;
				}
			}
			loanHistoryStream.close();

			/// Saving active loan file
			string activeLoanFile = id + "_loans.csv";
			ofstream activeLoanStream(activeLoanFile);

			if (!activeLoanStream.is_open()) {
				throw ios_base::failure("Error opening file: " + activeLoanFile);
			}

			// Write headers
			activeLoanStream << "ISBN,Start Date,Due Date" << endl;

			// Save active loans
			unordered_map<string, vector<ActiveLoan*>>::iterator itactiveloan = m_loanerActiveLoans.find(id);
			if (itactiveloan != m_loanerActiveLoans.end()) {
				vector<ActiveLoan* > ::iterator ActiveloanIt = itactiveloan->second.begin();
				for (; ActiveloanIt != itactiveloan->second.end(); ++ActiveloanIt) {
					ActiveLoan* activeloan = *ActiveloanIt;
					activeLoanStream << activeloan->isbn << ","
						<< activeloan->startDate << ","
						<< activeloan->dueDate << endl;
				}
			}
			activeLoanStream.close();

			/// Saving reservation file
			string reservationFile = id + "_reservations.csv";
			ofstream reservationStream(reservationFile);

			if (!reservationStream.is_open()) {
				throw ios_base::failure("Error opening file: " + reservationFile);
			}

			// Write headers
			reservationStream << "Order Number,ISBN" << endl;

			// Save reservations
			unordered_map<string, vector<Reservation*>>::iterator itreservation = m_loanerReservations.find(id);
			if (itreservation != m_loanerReservations.end()) {
				vector<Reservation* > ::iterator reservationIt = itreservation->second.begin();
				for (; reservationIt != itreservation->second.end(); ++reservationIt) {
					Reservation* reservation = *reservationIt;
					reservationStream << reservation->orderNumber << ","
						<< reservation->isbn << endl;
				}
			}
			reservationStream.close();

		}
		catch (const ios_base::failure& e) {
			cout << "File Error: " << e.what() << endl;
		}
		catch (...) {
			cout << "Unknown error occurred while saving Loaners Files." << endl;
		}

	}
}
void Library_DB::saveReservedForPickup() {
	try {
		ofstream file1("ReservedForPickup.csv");
		if (!file1.is_open()) {
			throw ios_base::failure("Error opening ReservedForPickup.csv for writing");
		}

		file1 << "ISBN,LoanerID,PickUp Date\n"; // CSV Header

		unordered_multimap<string, pair<string, string>>::iterator it = m_reservedForPickup.begin();
		while (it != m_reservedForPickup.end()) {
			file1 << it->first << "," << it->second.first << "," << it->second.second << endl;
			++it;
		}
		file1.close();
		cout << "ReservedForPickup successfully saved to file." << endl;
	}
	catch (const ios_base::failure& e) {
		cout << "File Error: " << e.what() << endl;
	}
	catch (const runtime_error& e) {
		cout << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while saving ReservedForPickup file." << endl;
	}
}
void Library_DB::saveReservationsBooksToFile() {
	try {
		unordered_map<string, Book*>::iterator it = m_Books.begin();

		while (it != m_Books.end()) {
			string isbn = it->first;
			string file_name = isbn + "_reservations.csv";
			ofstream file(file_name);
			if (!file.is_open()) {
				throw ios_base::failure("Error opening file: " + file_name);
			}

			// Write header
			file << "OrderNumber,LoanerID" << endl;

			// Check if there are reservations for this book
			unordered_map<string, map<unsigned, pair<string, Reservation*>>>::iterator resIt = m_reservation.find(isbn);
			if (resIt != m_reservation.end()) {
				map<unsigned, pair<string, Reservation*>>::iterator entryIt = resIt->second.begin();

				while (entryIt != resIt->second.end()) {
					unsigned ordernumber = entryIt->first;
					string loanerID = entryIt->second.first;

					file << ordernumber << "," << loanerID << endl;
					++entryIt;
				}
			}

			file.close();
			++it;
		}
		cout << "Reservations successfully saved for all books." << endl;
	}
	catch (const ios_base::failure& e) {
		cout << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while saving reservations for books." << endl;
	}
}
void Library_DB::saveStaticVariablesToFile() {
	try {
		ofstream file("StaticVariables.csv");
		if (!file.is_open()) {
			throw ios_base::failure("Error opening StaticVariables.csv for writing");
		}

		// Save static variables
		file << "MaxBooksPerLoaner," << Librarian::getMaxLoans() << endl;
		file << "OrderNumber," << orderNumber << endl;

		file.close();
		cout << "Static variables successfully saved to file." << endl;
	}
	catch (const exception& e) {
		cout << "Error saving StaticVariables.csv: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while saving StaticVariables.csv." << endl;
	}
}


void Library_DB::OverdueBookReturns() {
	try {
		Date today;
		unordered_multimap<string, pair<string, ActiveLoan*>>::iterator dueit;
		dueit = m_activeLoans.begin();
		while (dueit != m_activeLoans.end()) { //run over all active loans in system
			string duedatestr = dueit->first;
			Date due_Date(duedatestr);
			if (today >= due_Date) { // If found active loan that is overdue
				// Iterate over all active loans that need to be removed 
					// Remove the active loan from the loaner's active loan list if it exists
				string id = dueit->second.first;
				ActiveLoan* activeloan = dueit->second.second;
				string isbn = activeloan->isbn;

				// Get loaner vector of active loans
				vector<ActiveLoan*>::iterator loaneractiveloanIt = m_loanerActiveLoans[id].begin();
				while (loaneractiveloanIt != m_loanerActiveLoans[id].end()) { // Iterate the vector
					if (activeloan == *loaneractiveloanIt) { // If found this active loan, remove it
						loaneractiveloanIt = m_loanerActiveLoans[id].erase(loaneractiveloanIt);
						// Update the loan history list for the loaner
						LoanHistory* loanHistory = new LoanHistory(isbn, activeloan->startDate, duedatestr);
						m_LoanHistory[id].emplace_back(loanHistory);
						// Check for reservations for this ISBN
						updateBookQueue(isbn);
						// Erase the current active loan
						delete activeloan;
						dueit = m_activeLoans.erase(dueit);
						break;
					}
					else {
						++loaneractiveloanIt;
					}
				}
			}
			else {
				++dueit;
			}
		}
	}
	catch (const exception& e) {
		cout << "Error in OverdueBookReturns: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred in OverdueBookReturns." << endl;
	}
}

void Library_DB::CheckExpiredReservations() {
	try {
		Date today;

		//go over all the pickup list
		unordered_multimap<string, pair<string, string>>::iterator it;
		it = m_reservedForPickup.begin();

		while (it != m_reservedForPickup.end()) {

			string isbn = it->first;
			string id = it->second.first;
			string reservationDate_str = it->second.second;
			Date reservationDate(reservationDate_str);

			//if reservation expired
			if (today >= (reservationDate + 7)) {
				//if the book was not exist at all
				if (m_Books[isbn]->getAvailableCopies() == 0) {
					m_availableBooksForLoaners[isbn] = m_Books[isbn];
				}
				//update the book copies
				m_Books[isbn]->incrementAvailableCopies();

				//remove reservation from reserved list
				it = m_reservedForPickup.erase(it);
			}
			else {
				++it;
			}
		}
	}
	catch (const out_of_range& e) {
		cout << "Error in CheckExpiredReservations: ISBN not found in m_Books. " << e.what() << endl;
	}
	catch (const exception& e) {
		cout << "Error in CheckExpiredReservations: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred in CheckExpiredReservations." << endl;
	}
}

void Library_DB::updateBookQueue(const string& isbn, unsigned size) {
	try {
		Date today;
		string today_str = today.date2string();

		map<unsigned, pair<string, Reservation*>>::iterator it;
		//iterator for the queue

		if (m_Books.find(isbn) == m_Books.end()) {//if book not found 
			throw out_of_range("Error in updateBookQueue: ISBN not found.");
		}
		m_Books[isbn]->setAvailableCopies(m_Books[isbn]->getAvailableCopies() + size);
		m_availableBooksForLoaners[isbn] = m_Books[isbn];

		it = m_reservation[isbn].begin();//start of the queue
		if (!m_reservation[isbn].empty()) { //if the queue not empty
			while (it != m_reservation[isbn].end() && size > 0) { //iterate over the queue

				string newId = it->second.first;//getting id of the loaner that reserve first
				Reservation* reservation = it->second.second;//getting the reservation
				unsigned size_loans;
				bool check = checkMaxLoans(newId, size_loans);
				if (check && size_loans > 0) { //if loaner max loans ok he can get his reservation 
					//else he stay in queue and the next one will get 
//Remove the reservation from loaner and general reservation list 
					vector<Reservation*>::iterator itreserv;  //if found the reservation in the loaner delete it
					itreserv = find(m_loanerReservations[newId].begin(), m_loanerReservations[newId].end(), reservation);
					if (itreserv != m_loanerReservations[newId].end())
					{
						size_loans--;
						size--;
						//delete pointer
						delete reservation;
						m_loanerReservations[newId].erase(itreserv);//remove the reservation from the loaner reservation list
						it = m_reservation[isbn].erase(it);//remove the reservation from the general reservation list			
						m_reservedForPickup.insert({ isbn, {newId, today_str} });
						if (m_Books[isbn]->getAvailableCopies() > 0)
						{
							m_Books[isbn]->decrmentAvailableCopies();
						}
					}
					//Add the book to the reservedForPickup list 
					// the book will wait for loaner to take it when he login

				}
				else {//going to the next one in queue
					++it;
				}
			}
		}
		if (m_Books[isbn]->getAvailableCopies() == 0)
		{
			m_availableBooksForLoaners.erase(isbn);
		}
		// if queue is empty or all loaners reach max loans 
		// no one took it so increment its AvailableCopies and add it to available Books list		
	}
	catch (const out_of_range& e) {
		cout << "Error in updateBookQueue: " << e.what() << endl;
	}
	catch (const exception& e) {
		cout << "General error in updateBookQueue: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred in updateBookQueue." << endl;
	}
}

void Library_DB::handleLoanerReservedPickup(Loaner* loaner) {
	try {

		unordered_multimap<string, pair<string, string>>::iterator reservedIt = m_reservedForPickup.begin();
		while (reservedIt != m_reservedForPickup.end())
		{
			//Checking for matching id's
			if (reservedIt->second.first == loaner->getId()) {
				string isbn = reservedIt->first;
				Book* book = findBookByISBN(isbn);
				if (book) {
					unsigned size_loans;
					if (checkMaxLoans(loaner->getId(), size_loans))
					{
						addActiveLoan(loaner->getId(), isbn);
						//Remove the waiting reservation from the reserved list
						reservedIt = m_reservedForPickup.erase(reservedIt);
					}
					else
					{
						cout << "You have reached the maximum loan limit of " << Librarian::getMaxLoans() << " books." << endl;
						++reservedIt;
					}
				}
				else {
					++reservedIt;
				}
			}
			else {
				++reservedIt;
			}
		}
	}
	catch (const out_of_range& e) {
		cout << "Error in handleLoanerReservedPickup: " << e.what() << endl;
	}
	catch (const exception& e) {
		cout << "General error in handleLoanerReservedPickup: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred in handleLoanerReservedPickup." << endl;
	}
}

//Ctor
Library_DB::Library_DB() {
	try {
		loadBooksFromFile();
		loadLibrariansFromFile();
		loadLoanersFromFile();
		loadStaticVariablesFromFile();
		loadLoanerFiles();
		loadReservationsBooksFromFile();
		loadReservedForPickup();

		OverdueBookReturns();
		CheckExpiredReservations();
	}
	catch (const exception& e) {
		cout << "Unexpected error during Library_DB initialization: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred during Library_DB initialization." << endl;
	}
}
//Dtor
Library_DB::~Library_DB() {
	try {
		saveLoanerFiles();
		saveReservationsBooksToFile();
		saveReservedForPickup();
		saveStaticVariablesToFile();
		saveBooksToFile();
		saveLibrariansToFile();
		saveLoanersToFile();
		cleanupDatabase();
	}
	catch (const exception& e) {
		cout << "Unexpected error during Library_DB destruction: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred during Library_DB destruction." << endl;
	}
}

//clean database
void Library_DB::cleanupDatabase() {
	try {
		deletePointerMap(m_Books);
	}
	catch (const exception& e) {
		cout << "Error while deleting books: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while deleting books." << endl;
	}

	try {
		deletePointerMap(m_Librarians);
	}
	catch (const exception& e) {
		cout << "Error while deleting librarians: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while deleting librarians." << endl;
	}

	try {
		deletePointerMap(m_Loaners);
	}
	catch (const exception& e) {
		cout << "Error while deleting loaners: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while deleting loaners." << endl;
	}

	try {
		deletePointerVector(m_loanerActiveLoans);
	}
	catch (const exception& e) {
		cout << "Error while deleting active loans: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while deleting active loans." << endl;
	}

	try {
		deletePointerVector(m_loanerReservations);
	}
	catch (const exception& e) {
		cout << "Error while deleting reservations: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while deleting reservations." << endl;
	}

	try {
		deletePointerVector(m_LoanHistory);
	}
	catch (const exception& e) {
		cout << "Error while deleting loan history: " << e.what() << endl;
	}
	catch (...) {
		cout << "Unknown error occurred while deleting loan history." << endl;
	}

}

//sign in
int Library_DB::Signin(const string& ID, const string& Password)
{
	if (m_Librarians.find(ID) != m_Librarians.end()) {
		//this is librarian
		if (m_Librarians[ID]->getPassword() == Password)
		{
			cout << "Login Succesfuly! " << endl; //login app librarian
			return 1;
		}
		else
		{
			return 0;//incorrect password
		}
	}
	else if (m_Loaners.find(ID) != m_Loaners.end()) {
		//this is loaner
		if (m_Loaners[ID]->getPassword() == Password)
		{
			handleLoanerReservedPickup(m_Loaners[ID]);
			OverdueBookReturns();

			cout << "Login Succesfuly!" << endl; //login app loaner
			return 2;
		}
		else
		{
			//Incorrect password
			return 0;
		}
	}
	//You need to Sign up
	return -1;
}

//check max loans
bool Library_DB::checkMaxLoans(const string& loanerID, unsigned& size_loans) const
{
	unordered_map<string, vector<ActiveLoan*>>::const_iterator itloanerActiveLoans = m_loanerActiveLoans.find(loanerID);
	if (itloanerActiveLoans != m_loanerActiveLoans.end())
	{
		int size_loanerActiveLoans = itloanerActiveLoans->second.size();
		if (size_loanerActiveLoans >= Librarian::getMaxLoans())
			return false;
		else
		{
			size_loans = Librarian::getMaxLoans() - size_loanerActiveLoans;
			return true;
		}

	}
	return false;
}

//loan by loaner
void Library_DB::requestBookLoanByISBN(const string& loanerID, const string& isbn) {
	Book* book = findBookAvailable(isbn);
	unsigned size_loans;
	if (!findBookByISBN(isbn))
	{
		cout << isbn << " does not exist in the library.";
	}
	else if (!book)
	{
		addReservation(loanerID, isbn);
		cout << "The book is currently unavailable. It has been added to your reservation list.";
	}
	else if (!checkMaxLoans(loanerID, size_loans))
	{
		addReservation(loanerID, isbn);
		cout << "You have reached the maximum loan limit of " << Librarian::getMaxLoans() << " books." << endl;
		cout << "Your loan request for book " << isbn << " has been moved to reservations." << endl;
		cout << "You must return books before borrowing new ones." << endl;
		cout << "----------------------------------------------" << endl;
	}
	else if (checkMaxLoans(loanerID, size_loans) && book)
	{
		book->decrmentAvailableCopies();
		if (book->getAvailableCopies() == 0)
		{
			m_availableBooksForLoaners.erase(isbn);
		}
		addActiveLoan(loanerID, isbn);
		cout << "The loan for " << book->getBookName() << " was successful.Enjoy your reading!";
	}
}
void Library_DB::requestBookLoanByName(const string& loanerID, const string& bookName)
{
	Book* book = findBookByName(bookName);
	if (!book)
	{
		cout << bookName << " does not exist in the library.";
	}
	else
	{
		requestBookLoanByISBN(loanerID, book->getISBN());
	}
}

//return book
void Library_DB::returnBookByISBN(const string& loanerID, const string& isbn)
{//Getting id of loaner that want to return book by the isbn 
 //search of the book
	Book* book = findBookByISBN(isbn);
	if (!book)//if not found
	{
		cout << " The book does not exist in the library.";
		return;
	}
	//search in the loaner active loans list for his active loan vector
	unordered_map<string, vector<ActiveLoan*>>::iterator it = m_loanerActiveLoans.find(loanerID);
	ActiveLoan* activeloan;
	if (it != m_loanerActiveLoans.end()) {//if found that vector and its not empty
		if (!it->second.empty()) {
			vector<ActiveLoan*>::iterator itvec = it->second.begin();//start to iterate in it
			while (itvec != it->second.end()) {
				activeloan = *itvec;
				if (activeloan->isbn == isbn) {//if found the active loan of the book 
					itvec = m_loanerActiveLoans[loanerID].erase(itvec);//remove it from the vector
					addLoanHistory(activeloan, loanerID);//add it to his history and remove the active loan
					RmActiveLoan(activeloan, loanerID);//remove active loan from general list of active loans and delete the pointer
					updateBookQueue(isbn);//give the book for next loaner that reserved it or make it available 
					cout << "Book returned successfully!" << endl;
					cout << "Did you like the book? (write 'like'/'unlike'): " << endl;
					cout << "if you dont want to rate, enter any key to continue.. " << endl;
					string like;
					getline(cin, like);
					if (like == "like")
					{
						incrementLikes(isbn);
						cout << "We appreciate your response. Thank you!" << endl;
					}
					else if (like == "unlike")
					{
						cout << "Sorry for that.." << endl;
					}

					return;//return successfully
				}
				else {//check for next active loan
					itvec++;
				}
			}//if empty
			cout << "You did not borrow this book, so there is nothing to return." << endl;
		}
		cout << "You don't have active loans at all." << endl;
	}
}
void Library_DB::returnBookByName(const string& loanerID, const string& bookName) {
	Book* book = findBookByName(bookName);
	if (!book) {
		cout << "The book '" << bookName << "' does not exist in the library." << endl;
		return;
	}
	string isbn = book->getISBN();
	returnBookByISBN(loanerID, isbn);
}

//use in cli
void Library_DB::addLibrarian(Librarian* librarian) {
	if (!librarian) {
		cout << "Error: Attempted to add a null librarian." << endl;
		return;
	}

	Librarian* oldlibrarian = findLibrarianById(librarian->getId());
	if (oldlibrarian) {
		cout << "A librarian with ID " << librarian->getId() << " already exists in the system." << endl;
		return;
	}

	m_Librarians[librarian->getId()] = librarian;
	cout << "The librarian with ID " << librarian->getId() << " has been successfully added." << endl;
}

//use for librarian when he add loaner
void Library_DB::addLoaner(Loaner* loaner) {
	if (!loaner) {
		cout << "Error: Attempted to add a null loaner." << endl;
		return;
	}

	Loaner* oldloaner = findLoanersById(loaner->getId());
	Librarian* oldlibrarian = findLibrarianById(loaner->getId());
	if (oldlibrarian) {
		cout << "A librarian with ID " << oldlibrarian->getId() << " already exists in the system." << endl;
		return;
	}

	if (oldloaner) {
		cout << "A loaner with ID " << loaner->getId() << " already exists in the system." << endl;
		return;
	}

	m_Loaners[loaner->getId()] = loaner;
	m_loanerActiveLoans[loaner->getId()] = vector<ActiveLoan*>();
	m_loanerReservations[loaner->getId()] = vector<Reservation*>();
	m_LoanHistory[loaner->getId()] = vector<LoanHistory*>();
	cout << "The loaner with ID " << loaner->getId() << " has been successfully added." << endl;
}
//remove loaner by librarian
void Library_DB::removeLoaner(const string& loanerID) {
	Loaner* loaner = findLoanersById(loanerID);
	if (loaner)
	{
		RmLoanerfromReservedforPickup(loanerID);
		RmLoanerfromReservations(loanerID);
		RmLoanerfromActiveLoans(loanerID);
		RmLoanerfromLoanHistory(loanerID);
		m_Loaners.erase(loanerID);
		delete loaner;
		cout << "The loaner with ID " << loanerID << " has been successfully deleted." << endl;
	}
	else {
		cout << "No loaner found with ID " << loanerID << " in the system." << endl;
	}
}

//add/remove book by librarian
void Library_DB::addBook(Book* book) {
	// Validate ISBN
	if (book->getISBN().empty()) {
		cout << "Error: Cannot add a book with an empty ISBN." << endl;
		return;
	}

	// Check if the book already exists in the system
	unordered_map<string, Book*>::iterator it = m_Books.find(book->getISBN());

	if (it != m_Books.end()) {
		// The book exists, update the available copies
		cout << "The book with ISBN " << book->getISBN() << " already exists." << endl;
	}
	else {
		// The book does not exist, add it to the system
		m_Books[book->getISBN()] = book;

		// Ensure available copies are positive before adding to loanable books
		if (book->getAvailableCopies() > 0) {
			m_availableBooksForLoaners[book->getISBN()] = book;
		}

		cout << "The book with ISBN " << book->getISBN() << " has been successfully added to the system." << endl;
	}
}
void Library_DB::removeBook(const string& isbn) {
	// Try to find the book by ISBN in the system
	unordered_map<string, Book*>::iterator it = m_Books.find(isbn);

	// Check if the book is found in the system
	if (it != m_Books.end()) {
		// Remove all references to the book before deleting it
		Book* book = it->second;
		RmBookfromActiveLoans(isbn);
		RmBookfromReservations(isbn);
		RmBookfromReservedforPickup(isbn);
		RmBookfromAvailableBooks(isbn);
		RmBookfromAuthors(isbn);
		RmBookfromCategories(isbn);
		delete book;
		m_Books.erase(it);

		cout << "The book with ISBN " << isbn << " has been removed from the system." << endl;
	}
	else {
		cout << "The book with ISBN " << isbn << " is not found in the system." << endl;
	}
}

//update book by librarian
void Library_DB::updateBookDetails(const string& isbn, const string& field, const string& newValue) {
	// Try to find the book in the system using the ISBN

	Book* book = findBookByISBN(isbn);

	// Check if the book is found in the system
	if (book) {
		if (field == "bookName") {
			book->setBookName(newValue);
			cout << "The book name of the book with ISBN " << isbn << " has been updated to: " << newValue << endl;
		}
		else if (field == "publisher") {
			book->setPublisher(newValue);
			cout << "The publisher of the book with ISBN " << isbn << " has been updated to: " << newValue << endl;
		}
		else if (field == "availableCopies") {
			unsigned newCopies = stoi(newValue);
			//book->setAvailableCopies(book->getAvailableCopies() + newCopies);
			cout << "The available copies of the book with ISBN " << isbn << " have been updated to: " << book->getAvailableCopies() + newCopies << endl;
			cout << "Updating the book's queue.." << endl;
			unsigned size = newCopies;
			updateBookQueue(book->getISBN(), size);
		}
		else if (field == "maxLoanDurationDays") {
			unsigned newMaxLoanDuration = stoi(newValue);
			book->setMaxLoanDuration(newMaxLoanDuration);
			cout << "The max loan duration of the book with ISBN " << isbn << " has been updated to: " << newMaxLoanDuration << " days." << endl;
		}
		else if (field == "category1") {
			// In this case, you need to update the category, which is a vector of strings
			//stringstream ss(newValue); // Create a string stream from the new value
			//string category;
			//vector<string> newCategories;
			//while (getline(ss, category, ',')) {
			//	newCategories.push_back(category); // Add each new category to the vector
			//}
			//book->setCategory(newCategories); // Update the categories list
			//cout << "The categories of the book with ISBN " << isbn << " have been updated." << endl;
			replaceAllCategoriesforbook(isbn, newValue);
		}
		else if (field == "category2") {
			addNewCategoryforbook(isbn, newValue);
		}
		else if (field == "category3") {
			RmCategoryforbook(isbn, newValue);
		}

		else if (field == "authors1") {
			//replace all authors
			//stringstream ss(newValue); 
			//string author;
			//vector<string> newAuthors;
			//while (getline(ss, author, ',')) {
			//	newAuthors.push_back(author); // Add each new author to the vector
			//}

			replaceAllAuthorsforbook(isbn, newValue);
			//book->setAuthors(newAuthors); // Update the authors list
			//cout << "The authors of the book with ISBN " << isbn << " have been updated." << endl;
		}
		else if (field == "authors2") {
			//add new author to the vector
			addNewAuthorforbook(isbn, newValue);

		}
		else if (field == "authors3") {
			//remove a author from the vector
			RmAuthorforbook(isbn, newValue);
		}

		// Handle invalid field input
		else {
			cout << "Invalid field specified. Available fields are: bookName, publisher, availableCopies, maxLoanDurationDays, category, authors." << endl;
		}
	}
	// If the book with the given ISBN is not found in the system
	else {
		cout << "The book with ISBN " << isbn << " is not found in the system." << endl;
	}
}

//for librarian manage category
void Library_DB::addCategory(const string& category) {

	if (m_category_Books.find(category) == m_category_Books.end()) {
		m_category_Books[category] = {};  // Add category with an empty book list
		cout << " Category '" << category << "' added successfully!\n";
	}
	else {
		cout << " Category '" << category << "' already exists.\n";
	}
}
void Library_DB::removeCategory(const string& category) {
	// Search for the category in the map
	unordered_map<string, vector<string>>::iterator it = m_category_Books.find(category);
	if (it != m_category_Books.end())
	{
		vector<string > ::iterator itvecisbn = it->second.begin();
		while (itvecisbn != it->second.end())
		{
			string isbn = *itvecisbn;
			unordered_map<string, vector<string>>::iterator itbook = m_book_Categories.find(isbn);
			if (itbook != m_book_Categories.end())
			{
				vector<string > ::iterator itveccategory = itbook->second.begin();
				while (itveccategory != itbook->second.end())
				{
					if (*itveccategory == category)
					{
						itbook->second.erase(itveccategory);
						if (itbook->second.size() == 0)
						{
							removeBook(isbn);
						}
						break;
					}
					else {
						itveccategory++;
					}
				}
			}
		}
		m_category_Books.erase(it);
		cout << " Category '" << category << "' removed successfully!\n";
	}
	else
	{
		cout << " Category '" << category << "' not found.\n";
	}
}

//cancel reservation by loaner
void Library_DB::cancelReservationByISBN(const string& loanerID, const string& isbn)
{
	unordered_map<string, vector<Reservation*>>::iterator it = m_loanerReservations.find(loanerID);
	if (it != m_loanerReservations.end()) // if found loaner in loaners reservations list
	{
		vector<Reservation*> ::iterator itloanerReservations = m_loanerReservations[loanerID].begin();
		while (itloanerReservations != m_loanerReservations[loanerID].end()) //looking for the reservation
		{
			Reservation* reservation = *itloanerReservations;
			if (reservation->isbn == isbn) //if isbn matching
			{
				unsigned ordernumber = reservation->orderNumber;
				unordered_map < string, map<unsigned, pair<string, Reservation*>> >::iterator itreservation;
				itreservation = m_reservation.find(isbn); // looking for resrvation with this isbn
				if (itreservation != m_reservation.end()) //if reservation found
				{
					if (!m_reservation[isbn].empty()) //check if queue for this book no empty
					{
						delete reservation;
						m_reservation[isbn].erase(ordernumber); //remove from all reservations in system 
						itloanerReservations = m_loanerReservations[loanerID].erase(itloanerReservations);
						cout << "Cancel reservation number " << ordernumber << " Successfully!" << endl;
						return;
					}
				}
				else
				{
					++itloanerReservations;
				}
			}
			else
			{
				++itloanerReservations;
			}
		}
	}
	cout << "Cancel failed.";

}
void Library_DB::cancelReservationByName(const string& loanerID, const string& bookName)
{
	Book* book = findBookByName(bookName);
	if (book)
	{
		string isbn = book->getISBN();
		cancelReservationByISBN(loanerID, isbn);
	}
	else
	{
		cout << "Cancel failed.";
	}

}


//find methods- help func
Librarian* Library_DB::findLibrarianById(const string& id) {

	unordered_map<string, Librarian*>::iterator it = m_Librarians.find(id);
	if (it != m_Librarians.end()) {
		return it->second; // Return the found librarian
	}
	return nullptr;
}

Loaner* Library_DB::findLoanersById(const string& id) {

	unordered_map<string, Loaner*>::iterator it = m_Loaners.find(id);
	if (it != m_Loaners.end()) {
		return it->second; // Return the found loaner
	}
	return nullptr;
}

Book* Library_DB::findBookByISBN(const string& isbn) {

	unordered_map<string, Book*>::iterator it = m_Books.find(isbn);
	if (it != m_Books.end()) {
		return it->second; // Return the found book
	}
	return nullptr;
}

Book* Library_DB::findBookAvailable(const string& isbn) {

	unordered_map<string, Book*>::iterator it = m_availableBooksForLoaners.find(isbn);
	if (it != m_availableBooksForLoaners.end()) {
		return it->second; // Return the available book
	}
	return nullptr;
}

const Book* Library_DB::findBookByISBN(const string& isbn) const {
	unordered_map<string, Book*>::const_iterator it = m_Books.find(isbn); // Search for ISBN
	if (it != m_Books.end()) {
		return it->second; // Return the stored pointer
	}
	return nullptr; // Return nullptr if not found
}

Book* Library_DB::findBookByName(const string& bookName)
{
	unordered_map<string, Book*>::iterator it = m_Books.begin();
	for (; it != m_Books.end(); it++)
	{
		if (it->second->getBookName() == bookName)
			return it->second;
	}
	return nullptr;
}


//print loaner status
void Library_DB::printActiveLoans(const string& loanerId) const
{
	unordered_map<string, vector<ActiveLoan*>> ::const_iterator it = m_loanerActiveLoans.find(loanerId);
	if (it != m_loanerActiveLoans.end())
	{
		vector<ActiveLoan* > ::const_iterator itActiveLoans = it->second.begin();
		if (it->second.empty())
		{
			cout << "No active loans found for this loaner." << endl;
		}
		else
		{
			cout << "Active loans for loaner with ID " << loanerId << ":" << endl;
			while (itActiveLoans != it->second.end())
			{
				ActiveLoan* loan = *itActiveLoans;
				cout << "ISBN: " << loan->isbn
					<< ", Start Date: " << loan->startDate
					<< ", Due Date: " << loan->dueDate << endl;
				itActiveLoans++;
			}
		}
	}
	else
	{
		cout << "No active loans found for this loaner." << endl;
	}
}
void Library_DB::printLoanHistory(const string& loanerID) const {
	// Find the loaner by their ID
	unordered_map<string, vector<LoanHistory*>>::const_iterator it = m_LoanHistory.find(loanerID);

	if (it != m_LoanHistory.end()) {
		vector<LoanHistory*>::const_iterator itLoanHistory = it->second.begin();

		if (it->second.empty()) {
			cout << "No loans history found for this loaner." << endl;
		}
		else {
			cout << "Loan history for loaner with ID " << loanerID << ":" << endl;
			while (itLoanHistory != it->second.end())
			{
				LoanHistory* loanhistory = *itLoanHistory;
				cout << "ISBN: " << loanhistory->isbn
					<< ", Start Date: " << loanhistory->startDate
					<< ", End Date: " << loanhistory->endDate << endl;
				itLoanHistory++;
			}

		}
	}
	else {
		cout << "No loans history found for this loaner." << endl;
	}
}
void Library_DB::printReservations(const string& loanerId) const
{
	unordered_map<string, vector<Reservation*>> ::const_iterator it = m_loanerReservations.find(loanerId);
	if (it != m_loanerReservations.end())
	{
		vector<Reservation* > ::const_iterator itreservation = it->second.begin();
		if (it->second.empty())
		{
			cout << "No reservations found for this loaner." << endl;
		}
		else
		{
			cout << "Reservations for loaner with ID " << loanerId << ":" << endl;
			while (itreservation != it->second.end())
			{
				Reservation* reservation = *itreservation;
				const Book* book = findBookByISBN(reservation->isbn);
				if (book) {
					cout << "ISBN: " << reservation->isbn
						<< ", Order Number: " << reservation->orderNumber
						<< ", Book Name: " << book->getBookName() << endl;
				}
				itreservation++;
			}
		}
	}
	else
	{
		cout << "No reservations found for this loaner." << endl;
	}
}
//print book
void Library_DB::printBookByISBN(const string& isbn) const
{
	//cout << "Searching for book with ISBN: " << isbn << "..." << endl;

	unordered_map<string, Book*>::const_iterator it = m_Books.find(isbn); // Search for ISBN
	if (it != m_Books.end()) {
		unordered_map<string, vector<string>>::const_iterator itcategory = m_book_Categories.find(isbn);
		unordered_map<string, vector<string>>::const_iterator itauthor = m_book_authors.find(isbn);

		const Book* book = it->second;

		cout << "Book Details:" << endl;
		cout << "------------------------" << endl;
		cout << "ISBN: " << book->getISBN() << endl;
		cout << "Title: " << book->getBookName() << endl;

		cout << "Categories: ";
		if (itcategory != m_book_Categories.end()) {
			vector<string>::const_iterator itcategoryvector = itcategory->second.begin();
			while (itcategoryvector != itcategory->second.end()) {
				cout << *itcategoryvector << " ";
				itcategoryvector++;
			}
		}
		cout << endl;

		cout << "Authors: ";
		if (itauthor != m_book_authors.end()) {
			vector<string>::const_iterator itauthorvector = itauthor->second.begin();
			while (itauthorvector != itauthor->second.end()) {
				cout << *itauthorvector << " ";
				itauthorvector++;
			}
		}
		cout << endl;

		cout << "Publisher: " << book->getPublisher() << endl;
		cout << "Available Copies: " << book->getAvailableCopies() << endl;
		cout << "Max Loan Duration (days): " << book->getMaxLoanDuration() << endl;
		cout << "------------------------" << endl;
	}
	else {
		cout << "The book was not found in the library." << endl;
	}
}

// Print up to 10 books in the category
void Library_DB::printBooksByCategory(const string& categoryName, int& count) const {

	if (count == 0)
		cout << "Searching for books in category: " << categoryName << "..." << endl;
	else
		cout << "Searching for more books in category: " << categoryName << "..." << endl;

	unordered_map<string, vector<string>>::const_iterator it = m_category_Books.find(categoryName);
	if (it != m_category_Books.end()) {
		vector<string>::const_iterator itcategory = it->second.begin();
		cout << "Books found in category \"" << categoryName << "\":" << endl;
		cout << "--------------------------------------" << endl;
		int i = count;
		for (; itcategory != it->second.end() && i < count + 10; i++, itcategory++) {
			cout << "Book number " << (i + 1) << ":" << endl;
			cout << "------------------------" << endl;
			printBookByISBN(*itcategory);
			cout << "------------------------" << endl;
		}
		count = i + 1; //how many book we print
	}
	else {
		if (!count)
		{
			cout << "Category: " << categoryName << " not found" << endl;
			count = -1;
		}
		else
			cout << "No more books found in category: " << categoryName << endl;

	}
}
//print more 10 or less if not exist 
void Library_DB::printMoreBooksByCategory(const string& categoryName, int& count) const
{
	if (count >= 10)
		printBooksByCategory(categoryName, count);
	else if (count == -1)
		cout << "Category: '" << categoryName << "' not found" << endl;
	else
		cout << "No more books found in category: " << categoryName << endl;
}

//C-tor for struct LoanHistory,ActiveLoan,Reservation
Library_DB::LoanHistory::LoanHistory(const string& isbn, const string& startDate, const string& endDate)
	: isbn(isbn), startDate(startDate), endDate(endDate) {
}
Library_DB::ActiveLoan::ActiveLoan(const string& isbn, const string& startDate, const string& dueDate)
	: isbn(isbn), startDate(startDate), dueDate(dueDate) {
}
Library_DB::Reservation::Reservation(unsigned orderNumber, const string& isbn)
	: orderNumber(orderNumber), isbn(isbn) {
}

//3 non-trivial func
void Library_DB::hardestBookToGet() const
{
	unsigned max = 0;
	string isbn;
	unordered_map<string, map<unsigned, pair<string, Reservation*>>>::const_iterator it = m_reservation.begin();
	if (m_reservation.empty())
	{
		return;
	}
	while (it != m_reservation.end())
	{
		if (it->second.size() >= max)
		{
			max = it->second.size();
			isbn = it->first;
		}
		it++;
	}
	const Book* book = findBookByISBN(isbn);
	cout << "The hardest book to get: " << book->getBookName() << " with ISBN:" << isbn << endl;
	cout << "========================================================" << endl;

}
void Library_DB::top3Books() const {

	if (m_Books.empty()) {
		cout << " No books available in the database.\n";
		return;
	}

	multimap<unsigned, Book*> sortBooksByLikes;

	unordered_map<string, Book*>::const_iterator it = m_Books.begin();
	while (it != m_Books.end()) {
		sortBooksByLikes.insert({ it->second->getLikes(), it->second });
		++it;
	}

	if (sortBooksByLikes.size() >= 3) {

		cout << "Your top 3 favorite books:\n";
		multimap<unsigned, Book*>::reverse_iterator itsort = sortBooksByLikes.rbegin();
		int count = 0;
		while (itsort != sortBooksByLikes.rend() && count < 3) {
			cout << count + 1 << ". " << itsort->second->getBookName() << endl;
			++itsort;
			++count;
		}
	}
	else
		cout << "Not enough books to display the top 3.Check back later for new additions!" << endl;
}
void Library_DB::bestLibrarian() const
{
	if (m_Librarians.empty()) {
		return;
	}

	unsigned maxClients = 0;
	string id;
	unordered_map<string, Librarian*>::const_iterator it = m_Librarians.begin();
	while (it != m_Librarians.end())
	{
		unsigned numOfClients = it->second->getnumOfClients();
		if (numOfClients >= maxClients)
		{
			maxClients = numOfClients;
			id = it->second->getId();
		}
		++it;
	}
	cout << "===========================================================================" << endl;
	cout << "Congratulations to our top librarian: " << id << "! Keep up the great work!" << endl;
	cout << "===========================================================================" << endl;

}

//using in remove Loaner
void Library_DB::RmLoanerfromReservedforPickup(const string& loanerID) {
	unordered_multimap<string, pair<string, string>>::iterator it = m_reservedForPickup.begin();
	while (it != m_reservedForPickup.end())
	{
		if (it->second.first == loanerID)
		{
			it = m_reservedForPickup.erase(it);
		}
		else
		{
			it++;
		}
	}
}
void Library_DB::RmLoanerfromReservations(const string& loanerID) {

	unordered_map<string, vector<Reservation*>>::iterator itloanerReservations;
	itloanerReservations = m_loanerReservations.find(loanerID);
	if (itloanerReservations != m_loanerReservations.end()) {
		vector<Reservation*>::iterator itReservationVec = itloanerReservations->second.begin();

		while (itReservationVec != itloanerReservations->second.end()) {

			Reservation* reservation = *itReservationVec;
			string isbn = reservation->isbn;
			unsigned orderNumber = reservation->orderNumber;

			if (!m_reservation[isbn].empty()) {

				map<unsigned, pair<string, Reservation*>>::iterator itmap = m_reservation[isbn].find(orderNumber);
				if (itmap != m_reservation[isbn].end()) {
					m_reservation[isbn].erase(itmap);
					delete reservation;

					itReservationVec = itloanerReservations->second.erase(itReservationVec);
					continue;
				}
			}
			itReservationVec++;
		}

		m_loanerReservations.erase(itloanerReservations);
	}
}
void Library_DB::RmLoanerfromActiveLoans(const string& loanerID) {
	unordered_map<string, vector<ActiveLoan*>>::iterator itloanerActiveLoans;
	itloanerActiveLoans = m_loanerActiveLoans.find(loanerID);

	if (itloanerActiveLoans != m_loanerActiveLoans.end())
	{
		vector<ActiveLoan*>::iterator itActiveLoan = itloanerActiveLoans->second.begin();

		while (itActiveLoan != itloanerActiveLoans->second.end()) {

			ActiveLoan* activeloan = *itActiveLoan;
			string isbn = activeloan->isbn;
			RmActiveLoan(activeloan, loanerID);
			itActiveLoan = itloanerActiveLoans->second.erase(itActiveLoan);
		}
		m_loanerActiveLoans.erase(itloanerActiveLoans);
	}
}
void Library_DB::RmLoanerfromLoanHistory(const string& loanerID) {
	unordered_map<string, vector<LoanHistory*>>::iterator it;
	it = m_LoanHistory.find(loanerID);
	if (it != m_LoanHistory.end()) {
		vector<LoanHistory*>::iterator itvec = it->second.begin();
		while (itvec != it->second.end()) {
			delete* itvec;
			itvec = it->second.erase(itvec);
		}
		m_LoanHistory.erase(it);
	}
}

//using in remove book
void Library_DB::RmBookfromReservedforPickup(const string& isbn) {
	pair <unordered_multimap<string, pair<string, string>>::iterator,
		unordered_multimap<string, pair<string, string>>::iterator> range;
	range = m_reservedForPickup.equal_range(isbn);

	unordered_multimap<string, pair<string, string>>::iterator it = range.first;

	while (it != range.second) {
		it = m_reservedForPickup.erase(it);
	}
}
void Library_DB::RmBookfromAvailableBooks(const string& isbn) {
	unordered_map<string, Book*>::iterator it = m_availableBooksForLoaners.find(isbn);
	if (it != m_availableBooksForLoaners.end()) {
		m_availableBooksForLoaners.erase(it);
	}
}
void Library_DB::RmBookfromReservations(const string& isbn) {
	unordered_map<string, map<unsigned, pair<string, Reservation*>>>::iterator itreservation;
	itreservation = m_reservation.find(isbn);

	if (itreservation != m_reservation.end()) {

		map<unsigned, pair<string, Reservation*>>::iterator itmap = itreservation->second.begin();

		while (itmap != itreservation->second.end()) {
			string id = itmap->second.first;
			Reservation* reservation = itmap->second.second;

			string ISBN = reservation->isbn;
			if (ISBN == isbn) {

				vector<Reservation*>::iterator itvec = m_loanerReservations[id].begin();
				while (itvec != m_loanerReservations[id].end()) {
					if (*itvec == reservation) {
						itvec = m_loanerReservations[id].erase(itvec);
					}
					else {
						itvec++;
					}

				}
				if (m_loanerReservations[id].empty()) {
					m_loanerReservations.erase(id);
				}
				delete reservation;
				itmap = itreservation->second.erase(itmap);
			}
			else
			{
				itmap++;
			}
		}
		if (itreservation->second.empty()) {
			m_reservation.erase(itreservation);
		}
	}
}
void Library_DB::RmBookfromActiveLoans(const string& isbn) {
	unordered_map<string, vector<ActiveLoan*>>::iterator it = m_loanerActiveLoans.begin();
	while (it != m_loanerActiveLoans.end()) {
		string id = it->first;
		vector<ActiveLoan*>::iterator itvec = it->second.begin();
		while (itvec != it->second.end()) {
			ActiveLoan* activeloan = *itvec;
			string ISBN = activeloan->isbn;
			if (ISBN == isbn) {
				addLoanHistory(activeloan, id);

				itvec = it->second.erase(itvec);
				RmActiveLoan(activeloan, id);//Remove from m_activeloans
			}
			else
			{
				itvec++;
			}

		}
		if (it->second.empty()) {
			it = m_loanerActiveLoans.erase(it);
		}
		else
		{
			++it;
		}
	}
}
void Library_DB::RmBookfromCategories(const string& isbn) {
	unordered_map<string, vector<string>>::iterator itisbn = m_book_Categories.find(isbn);
	if (itisbn != m_book_Categories.end()) {

		vector<string>::iterator itvec = itisbn->second.begin();
		while (itvec != itisbn->second.end())
		{
			string category = *itvec;
			unordered_map<string, vector<string>>::iterator itcategory = m_category_Books.find(category);
			if (itcategory != m_category_Books.end()) {

				vector<string>::iterator itIsbnFromCategory = itcategory->second.begin();
				while (itIsbnFromCategory != itcategory->second.end()) {
					if (*itIsbnFromCategory == isbn) {
						itIsbnFromCategory = itcategory->second.erase(itIsbnFromCategory);
					}
					else {
						++itIsbnFromCategory;
					}
				}
				if (itcategory->second.empty()) {
					m_category_Books.erase(itcategory);
				}
			}
			++itvec;
		}
		if (itisbn->second.empty()) {
			m_book_Categories.erase(itisbn);
		}
	}
}
void Library_DB::RmBookfromAuthors(const string& isbn) {
	unordered_map<string, vector<string>>::iterator itisbn = m_book_authors.find(isbn);
	if (itisbn != m_book_authors.end()) {

		vector<string>::iterator itvec = itisbn->second.begin();
		while (itvec != itisbn->second.end())
		{
			string author = *itvec;
			unordered_map<string, vector<string>>::iterator itauthor = m_author_Books.find(author);
			if (itauthor != m_author_Books.end()) {

				vector<string>::iterator itIsbnFromAuthor = itauthor->second.begin();
				while (itIsbnFromAuthor != itauthor->second.end()) {
					if (*itIsbnFromAuthor == isbn) {
						itIsbnFromAuthor = itauthor->second.erase(itIsbnFromAuthor);
					}
					else {
						++itIsbnFromAuthor;
					}
				}
				if (itauthor->second.empty()) {
					m_author_Books.erase(itauthor);
				}
			}
			++itvec;
		}
		if (itisbn->second.empty()) {
			m_book_authors.erase(itisbn);
		}
	}
}

//handle loans
void Library_DB::addActiveLoan(const string& loanerID, const string& isbn) {
	Book* book = findBookByISBN(isbn);
	if (book) {

		Date startdate;
		Date duedate(startdate + book->getMaxLoanDuration());
		ActiveLoan* activeloan = new ActiveLoan(isbn, startdate.date2string(), duedate.date2string());

		//Add the new active loan to the loaner and the library lists
		m_loanerActiveLoans[loanerID].push_back(activeloan);
		m_activeLoans.insert({ duedate.date2string(), { loanerID, activeloan } });
	}
}
void Library_DB::RmActiveLoan(const ActiveLoan* activeloan, const string& loanerID) {
	unordered_multimap<string, pair<string, ActiveLoan*>>::iterator it = m_activeLoans.begin();

	while (it != m_activeLoans.end()) {
		if (it->second.first == loanerID &&
			it->second.second->isbn == activeloan->isbn &&
			it->second.second->startDate == activeloan->startDate) {

			it = m_activeLoans.erase(it);
			break;
		}
		else {
			++it;
		}
	}

	delete activeloan;
}
void Library_DB::addLoanHistory(const ActiveLoan* activeloan, const string& loanerID) {
	string today_str = Date().date2string();
	LoanHistory* loanHistory = new LoanHistory(activeloan->isbn, activeloan->startDate, today_str);
	m_LoanHistory[loanerID].emplace_back(loanHistory);
}
void Library_DB::addReservation(const string& loanerID, const string& isbn) {
	updateOrderNumber();
	Book* book = findBookByISBN(isbn);
	if (book) {
		unsigned ordernumber = orderNumber;
		Reservation* reservation = new Reservation(ordernumber, isbn);
		m_loanerReservations[loanerID].emplace_back(reservation);
		m_reservation[isbn][ordernumber] = make_pair(loanerID, reservation);
	}
}


void Library_DB::updateOrderNumber() {
	orderNumber++;
}

void Library_DB::incrementLikes(const string& input)
{
	Book* book = findBookByISBN(input);
	if (book)
	{
		book->incrementLikes();
		return;
	}
	book = findBookByName(input);
	if (book)
	{
		book->incrementLikes();
	}

}


void Library_DB::updateAuthorCategoryByNewBook(const string& isbn, const string& newCategories, const string& newAuthors, char delimeter) {
	if (m_Books.find(isbn) != m_Books.end()) {

		vector<string> Categories;
		vector<string> Authors;
		split_to_vector(newCategories, delimeter, Categories);
		split_to_vector(newAuthors, delimeter, Authors);

		vector<string>::iterator itcat = Categories.begin();
		vector<string>::iterator itaut = Authors.begin();

		while (itcat != Categories.end()) {
			if (find(m_book_Categories[isbn].begin(), m_book_Categories[isbn].end(), *itcat) == m_book_Categories[isbn].end()) {
				m_book_Categories[isbn].push_back(*itcat);
				m_category_Books[*itcat].push_back(isbn);
			}

			++itcat;
		}
		while (itaut != Authors.end()) {
			if (find(m_book_authors[isbn].begin(), m_book_authors[isbn].end(), *itaut) == m_book_authors[isbn].end()) {
				m_book_authors[isbn].push_back(*itaut);
				m_author_Books[*itaut].push_back(isbn);
			}
			++itaut;
		}
	}
}

void Library_DB::replaceAllCategoriesforbook(const string& isbn, const string& newCategories)
{
	vector<string> Categories;
	split_to_vector(newCategories, ',', Categories);
	vector<string>::iterator itnewcat = Categories.begin();

	vector<string> oldCategories;
	unordered_map<string, vector<string>>::iterator itIsbn = m_book_Categories.find(isbn);

	if (itIsbn != m_book_Categories.end()) //if i found book
	{
		if (!itIsbn->second.empty())
		{
			oldCategories = itIsbn->second;
			vector<string>::iterator itoldcat = oldCategories.begin();

			while (itnewcat != Categories.end()) {
				addNewCategoryforbook(isbn, *itnewcat);//Add each new category to the vector
				++itnewcat;
			}

			while (itoldcat != oldCategories.end())
			{
				string cat = *itoldcat;
				RmCategoryforbook(isbn, cat);//remove all categories in book
				itoldcat++;
			}
		}

		cout << "The categories of the book with ISBN " << isbn << " have been updated." << endl;
	}

}
void Library_DB::addNewCategoryforbook(const string& isbn, const string& newValue)
{
	unordered_map<string, vector<string>>::iterator it = m_book_Categories.find(isbn);
	unordered_map<string, vector<string>>::iterator itcategory = m_category_Books.find(newValue);

	//if i found book
	if (it != m_book_Categories.end())
	{
		vector<string > ::iterator itvec = find(it->second.begin(), it->second.end(), newValue);
		if (itvec != it->second.end())
		{
			cout << "Category already exist in book's category" << endl;
			return;
		}
		it->second.emplace_back(newValue);
		if (itcategory == m_category_Books.end()) {
			m_category_Books[newValue].emplace_back(isbn);
		}
	}
	else {
		cout << "Book does not found in library" << endl;
	}
}
void Library_DB::RmCategoryforbook(const string& isbn, const string& oldValue)
{
	unordered_map<string, vector<string>>::iterator it = m_book_Categories.find(isbn);
	unordered_map<string, vector<string>>::iterator itcategory = m_category_Books.find(oldValue);

	if (it != m_book_Categories.end() && itcategory != m_category_Books.end())//if i find the book or category i want to remove
	{
		vector<string>::iterator itveccategory = find(it->second.begin(), it->second.end(), oldValue);
		if (itveccategory != it->second.end()) //if i find the category in book_category list 
		{
			it->second.erase(itveccategory);
		}
		vector<string>::iterator itvecbooks = find(itcategory->second.begin(), itcategory->second.end(), isbn);
		if (itvecbooks != itcategory->second.end()) //if i find the book in category_book list
		{
			itcategory->second.erase(itvecbooks);
		}

		if (it->second.empty())
		{
			removeBook(isbn);
		}

		if (itcategory->second.empty() && it->second.empty())
		{
			m_category_Books.erase(oldValue);
		}
	}
	else
	{
		cout << "Category doesn't exist" << endl;
	}

}

void Library_DB::replaceAllAuthorsforbook(const string& isbn, const string& newAuthors)
{
	vector<string> Authors;
	split_to_vector(newAuthors, ',', Authors);
	vector<string>::iterator itnewaut = Authors.begin();

	vector<string> oldAuthors;
	unordered_map<string, vector<string>>::iterator itIsbn = m_book_authors.find(isbn);

	if (itIsbn != m_book_authors.end()) // If I found the book
	{
		if (!itIsbn->second.empty())
		{
			oldAuthors = itIsbn->second;
			vector<string>::iterator itoldaut = oldAuthors.begin();

			while (itnewaut != Authors.end()) {
				addNewAuthorforbook(isbn, *itnewaut);//Add each new author to the vector
				++itnewaut;
			}

			while (itoldaut != oldAuthors.end())
			{
				string aut = *itoldaut;
				RmAuthorforbook(isbn, aut);// Remove all authors from the book
				itoldaut++;
			}
		}
		cout << "The authors of the book with ISBN " << isbn << " have been updated." << endl;
	}
}
void Library_DB::addNewAuthorforbook(const string& isbn, const string& newValue)
{
	unordered_map<string, vector<string>>::iterator it = m_book_authors.find(isbn);
	unordered_map<string, vector<string>>::iterator itAuthor = m_author_Books.find(newValue);

	// If I found the book
	if (it != m_book_authors.end())
	{
		vector<string>::iterator itvec = find(it->second.begin(), it->second.end(), newValue);
		if (itvec != it->second.end())
		{
			cout << "Author already exists in book's author list" << endl;
			return;
		}

		it->second.emplace_back(newValue);
		if (itAuthor == m_author_Books.end()) {
			m_author_Books[newValue].emplace_back(isbn);
		}


	}
	else
	{
		cout << "Book not found in the library" << endl;
	}
}
void Library_DB::RmAuthorforbook(const string& isbn, const string& oldValue)
{
	unordered_map<string, vector<string>>::iterator it = m_book_authors.find(isbn);
	unordered_map<string, vector<string>>::iterator itAuthor = m_author_Books.find(oldValue);

	if (it != m_book_authors.end() && itAuthor != m_author_Books.end()) // If I find the book or author I want to remove
	{
		vector<string>::iterator itvecAuthor = find(it->second.begin(), it->second.end(), oldValue);
		if (itvecAuthor != it->second.end()) // If I find the author in book_authors list 
		{
			it->second.erase(itvecAuthor);
		}
		vector<string>::iterator itvecBooks = find(itAuthor->second.begin(), itAuthor->second.end(), isbn);
		if (itvecBooks != itAuthor->second.end()) // If I find the book in author_books list
		{
			itAuthor->second.erase(itvecBooks);
		}

		if (it->second.empty())
		{
			removeBook(isbn);
		}

		if (itAuthor->second.empty())
		{
			m_author_Books.erase(itAuthor->first);
		}
	}
	else
	{
		cout << "Author doesn't exist" << endl;
	}
}


void Library_DB::searchForLoaner(const string& loanerID, const string& searchText) const {
	searchBooks(searchText);
	searchCategories(searchText);
	searchAuthors(searchText);
	searchResevation(loanerID, searchText);
	searchActiveloan(loanerID, searchText);
	searchLoanhistory(loanerID, searchText);
}
void Library_DB::searchForLibrarian(const string& searchText) const {
	searchBooks(searchText);
	searchCategories(searchText);
	searchAuthors(searchText);
	searchReservedforPickup(searchText);
	searchLoaners(searchText);
	searchLibrarians(searchText);

	unordered_map<string, Loaner*>::const_iterator it = m_Loaners.begin();
	while (it != m_Loaners.end()) {
		searchResevation(it->first, searchText);
		searchActiveloan(it->first, searchText);
		searchLoanhistory(it->first, searchText);
		it++;
	}
}

//Search functions for everyone
void Library_DB::searchBooks(const string& searchText) const {
	unordered_map<string, Book*>::const_iterator it = m_Books.begin();
	while (it != m_Books.end())
	{
		Book* book = it->second;
		string isbn = book->getISBN();
		string bookName = book->getBookName();
		string publisher = book->getPublisher();
		if (isSubstring(isbn, searchText) || isSubstring(bookName, searchText) || isSubstring(publisher, searchText))
		{
			cout << "========================================================" << endl;
			printBookByISBN(isbn);
			cout << "========================================================" << endl;
		}
		it++;
	}

}
void Library_DB::searchCategories(const string& searchText) const {
	unordered_map<string, vector<string>>::const_iterator it = m_category_Books.begin();
	while (it != m_category_Books.end()) {
		string categoryName = it->first;
		if (isSubstring(categoryName, searchText)) {
			cout << "Category name: " << categoryName << endl;
			cout << "Books under this category: ";
			vector<string>::const_iterator itbook = it->second.begin();
			while (itbook != it->second.end()) {
				const Book* book = findBookByISBN(*itbook);

				if (book) {
					cout << "========================================================" << endl;
					cout << "Book name: " << book->getBookName() << ',' << " ISBN: " << book->getISBN();
					cout << "========================================================" << endl;
				}

				itbook++;
				if (itbook != it->second.end()) {
					cout << ", ";
				}
			}
			cout << endl;
		}
		it++;
	}
}
void Library_DB::searchAuthors(const string& searchText) const {
	unordered_map<string, vector<string>>::const_iterator it = m_author_Books.begin();
	while (it != m_author_Books.end()) {
		string authorName = it->first;
		if (isSubstring(authorName, searchText)) {
			cout << "========================================================" << endl;
			cout << "Author name: " << authorName << endl;
			cout << "Books under this author: ";

			vector<string>::const_iterator itbook = it->second.begin();
			while (itbook != it->second.end()) {
				const Book* book = findBookByISBN(*itbook);

				if (book) {
					cout << "Book name: " << book->getBookName() << ',' << " ISBN: " << book->getISBN();
				}
				itbook++;
				if (itbook != it->second.end()) {
					cout << ", ";
				}
			}
			cout << "========================================================" << endl;
			cout << endl;
		}
		it++;
	}
}

//only for librarian
void Library_DB::searchReservedforPickup(const string& searchText) const {
	unordered_multimap<string, pair<string, string>>::const_iterator it = m_reservedForPickup.begin();
	// key: isbn, value = id,pickup date
	while (it != m_reservedForPickup.end())
	{
		string isbn = it->first;
		string id = it->second.first;
		string pickup_date = it->second.second;
		Date untillDate(pickup_date);
		untillDate = untillDate + 7;

		if (isSubstring(isbn, searchText) || isSubstring(id, searchText) || isSubstring(pickup_date, searchText))
		{
			cout << "========================================================" << endl;
			cout << "Order that Reserved for Pickup: " << endl;
			cout << "ISBN: " << isbn << " Client id: " << id << " Last chance for pickup until: " << untillDate.date2string() << endl;
			cout << "========================================================" << endl;
		}
		it++;
	}
}
void Library_DB::searchLibrarians(const string& searchText) const {
	unordered_map<string, Librarian*>::const_iterator it = m_Librarians.begin();
	while (it != m_Librarians.end())
	{
		Librarian* librarian = it->second;
		string id = librarian->getId();
		string name = librarian->getName();
		if (isSubstring(id, searchText) || isSubstring(name, searchText))
		{
			cout << "========================================================" << endl;
			cout << "Librarian: " << name << " With id: " << id << endl;
			cout << "========================================================" << endl;
		}
		it++;
	}

}
void Library_DB::searchLoaners(const string& searchText) const {
	unordered_map<string, Loaner*>::const_iterator it = m_Loaners.begin();
	while (it != m_Loaners.end())
	{
		Loaner* loaner = it->second;
		string id = loaner->getId();
		string name = loaner->getName();
		if (isSubstring(id, searchText) || isSubstring(name, searchText))
		{
			cout << "========================================================" << endl;
			cout << "Client: " << name << " With id: " << id << endl;
			cout << "========================================================" << endl;
		}
		it++;
	}
}

//for loaner himself - he and librarian can use this functions 
void Library_DB::searchResevation(const string& loanerID, const string& searchText) const {
	unordered_map<string, vector<Reservation*>>::const_iterator it = m_loanerReservations.find(loanerID);
	if (it != m_loanerReservations.end())
	{
		vector<Reservation* > ::const_iterator itvec = it->second.begin();
		while (itvec != it->second.end())
		{
			Reservation* reservation = *itvec;
			unsigned orderNumber = reservation->orderNumber;
			string isbn = reservation->isbn;
			if (isSubstring(loanerID, searchText) || isSubstring(to_string(orderNumber), searchText) || isSubstring(isbn, searchText))
			{
				cout << "========================================================" << endl;
				cout << "Library have Order number: " << orderNumber << " for ISBN: " << isbn <<
					" for client " << loanerID << endl;
				cout << "========================================================" << endl;
			}
			itvec++;
		}
	}
}
void Library_DB::searchActiveloan(const string& loanerID, const string& searchText) const {
	unordered_map<string, vector<ActiveLoan*>>::const_iterator it = m_loanerActiveLoans.find(loanerID);
	if (it != m_loanerActiveLoans.end()) {
		vector<ActiveLoan*>::const_iterator itActiveLoan = it->second.begin();
		while (itActiveLoan != it->second.end()) {
			ActiveLoan* activeLoan = *itActiveLoan;
			string isbn = activeLoan->isbn;
			string startDate = activeLoan->startDate;
			string dueDate = activeLoan->dueDate;

			if (isSubstring(loanerID, searchText) || isSubstring(isbn, searchText) || isSubstring(startDate, searchText) || isSubstring(dueDate, searchText)) {
				cout << "========================================================" << endl;
				cout << "Active Loan Found for Client: " << loanerID << endl;
				cout << "ISBN: " << isbn << endl;
				cout << "Start Date: " << startDate << endl;
				cout << "Due Date: " << dueDate << endl;
				cout << "========================================================" << endl;
			}
			itActiveLoan++;
		}
	}
}
void Library_DB::searchLoanhistory(const string& loanerID, const string& searchText) const {
	unordered_map<string, vector<LoanHistory*>>::const_iterator it = m_LoanHistory.find(loanerID);
	if (it != m_LoanHistory.end()) {
		vector<LoanHistory*>::const_iterator itloanHistory = it->second.begin();
		while (itloanHistory != it->second.end()) {
			LoanHistory* loanHistory = *itloanHistory;
			string isbn = loanHistory->isbn;
			string startDate = loanHistory->startDate;
			string endDate = loanHistory->endDate;

			if (isSubstring(loanerID, searchText) || isSubstring(isbn, searchText) || isSubstring(startDate, searchText) || isSubstring(endDate, searchText)) {
				cout << "========================================================" << endl;
				cout << "Loan History Found for client: " << loanerID << endl;
				cout << "ISBN: " << isbn << endl;
				cout << "Start Date: " << startDate << endl;
				cout << "End Date: " << endDate << endl;
				cout << "========================================================" << endl;
			}
			itloanHistory++;
		}
	}
}

//help func
bool isSubstring(const string& mainStr, const string& subStr) {
	int position = mainStr.find(subStr);
	return position >= 0;
}
void split_to_vector(const string& str, char delimiter, vector<string>& words) {
	words.clear();
	stringstream ss(str);
	string word;

	while (getline(ss, word, delimiter)) {
		trim(word);
		if (!word.empty())
			words.push_back(word); //add non-empty words
	}
}
void trim(string& str) {

	int first = (int)str.find_first_not_of(" \t\n\r\f\v"); // Find first non-whitespace
	if (first == -1) { // If all spaces, clear string
		str.clear();
		return;
	}

	int last = (int)str.find_last_not_of(" \t\n\r\f\v"); // Find last non-whitespace

	str.erase(last + 1);  // Remove ending spaces
	str.erase(0, first);   // Remove leading spaces

}


