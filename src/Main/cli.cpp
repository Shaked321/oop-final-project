#include "cli.h"
#include "LibraryDB.h"
#include <sstream>
#include <algorithm>


cli::cli(const string& id, bool is_librarian)    //C-tor
	:m_id(id), m_is_librarian(is_librarian)
{}
cli::~cli()					//D-tor
{}

cli* firstScreenApp(Library_DB& DB) {

	while (true) {  // Loop to allow restarting from the beginning
		cout << "Welcome to Shahar & Shaked Library!" << endl
			<< "Enjoy your time here!" << endl;

		string id, password;

		// Ask for ID
		cout << "Enter your ID: ";
		getline(cin, id);

		while (id.length() != 9 || !isDigitsOnly(id)) {  //Check if id vailid
			cout << "ID Invalid! Please enter a 9-digit number: ";
			getline(cin, id);
		}

		// Ask for Password
		cout << "Enter your Password: ";
		getline(cin, password);

		int attempts = 3;
		while (attempts > 0) {  // Allow 3 attempts for incorrect passwords
			int userStatus = DB.Signin(id, password);
			if (userStatus == 1) {  // Already registered librarian
				return new cli(id, true); //return pointer for cli to know who the user is
			}
			if (userStatus == 2) {  // Already registered loaner
				return new cli(id, false);
			}
			if (password == "OOPLib") {  //New librarian use registration code
				cout << "Enter a new password for your account: ";
				getline(cin, password);

				while (password.empty()) { 
					cout << "Password cannot be empty! Please enter a password: ";
					getline(cin, password);
				}
				Librarian* librarian = new Librarian(id, "", password); //Create new librarian 
				DB.addLibrarian(librarian); //Add him to the system
				cout << "You have successfully registered as a librarian!" << endl;
				return new cli(id, true);
			}
			if (userStatus == -1 || userStatus == 0) {
				if (userStatus == -1) {
					cout << "User not found.." << endl;
				}
				else
				{
					cout << "Incorrect password.." << endl;	
				}
				cout << "If you want to leave enter 'Exit' else, enter any key to stay ." << endl;
				string exit;
				getline(cin, exit);
				if (exit == "Exit")
				{
					return nullptr; //for close app
				}
				// If user is not found
				if (attempts == 3) {
					cout << "New client? Contact a librarian to sign up." << endl
						<< "New librarian? Please enter the registration code or type 'restart' to restart: " << endl
						<< "(You have " << attempts << " attempts)" << endl;
				}
				else {
					cout << "Please enter the registration code or type 'restart' to restart: " << endl
						<< "(You have " << attempts << " attempts)" << endl;
				}

				getline(cin, password);
				if (password == "restart") {
					break;  // Restart the whole process
				}
				else {
					attempts--;
				}
			}
			if (attempts == 0) {
				cout << "Too many failed attempts." << endl;
				break;
			}
		}
	}
}

void cli::Update(Library_DB& DB)
{
	Librarian* librarian = DB.findLibrarianById(m_id);
	while (true)
	{
		
		cout << "Would you like to update your details or client details?" << endl;
		cout << "Enter '1' to update your details, or '2' to update client details: ";
		string ans1;
		getline(cin, ans1);
		string detail, id, name, password;
		if (ans1 == "1")
		{
			cout << "Which detail do you want to update? write name /password" << endl;
			getline(cin, detail);
			if (detail == "name")
			{
				cout << "Enter new name:" << endl;
				getline(cin, name);
				librarian->updateUserInfo(m_id, detail, name);
				cout << "Name successfuly updated!" << endl;
			}
			else if (detail == "password")
			{
				cout << "Enter new password:" << endl;
				getline(cin, password);
				librarian->updateUserInfo(m_id, detail, password);
				cout << "Password successfuly updated!" << endl;
			}
			else {
				cout << "Wrong detail. Try again" << endl;
			}
			break;
		}
		else if (ans1 == "2")
		{
			cout << "For which client would you like to update the details? Please enter their ID number: ";
			getline(cin, id);
			while (id.length() != 9 || !isDigitsOnly(id)) {
				cout << "ID Invalid! Please enter a 9-digit number: ";
				getline(cin, id);
			}
			if (DB.findLoanersById(id))
			{
				cout << "Client is found" << endl;
				cout << "Which detail do you want to update? write name /password" << endl;
				getline(cin, detail);
				if (detail == "name")
				{
					cout << "Enter new name:" << endl;
					getline(cin, name);
					trim(name);

					while (name == "")
					{
						cout << "Enter name again: ";
						getline(cin, name);
						trim(name);
					}

					librarian->updateUserInfo(id, detail, name);
					cout << "Name successfuly updated!" << endl;
				}
				else if (detail == "password")
				{
					cout << "Enter new password:" << endl;
					getline(cin, password);
					trim(password);

					while (password == "")
					{
						cout << "Enter password again: ";
						getline(cin, password);
						trim(password);
					}

					librarian->updateUserInfo(id, detail, password);
					cout << "Password successfuly updated!" << endl;
				}
				else {
					cout << "Wrong detail. Try again" << endl;
				}
				break;
			}
			else
			{
				cout << "Client is not found" << endl;
			}

			break;
		}
		else {
			cout << "Invalid input, Do you want to try again?" << endl;
			string ans2;
			cout << "'1'- yes, '2'- no" << endl;
			getline(cin, ans2);
			if (ans2 != "1")
			{
				break;
			}
		}
	}
}

void cli::secondScreenApp(Library_DB& DB)
{
	cout << endl << endl << endl;
	cout << "************************************" << endl;
	cout << "   Hello " << m_id << "             " << endl;
	cout << "   We're excited to have you here!  " << endl;
	cout << "************************************" << endl;

	
	bool flag = false; //for more func
	string categoryName;
	int count = 0;

	if (m_is_librarian)
	{
		Librarian* librarian = DB.findLibrarianById(m_id);
		DB.bestLibrarian();


		while (true)
		{
			displayMenuLibrarian();
			string answer;
			getline(cin, answer);
			pair<string, string> parts;
			split_to_pair(answer, ' ', parts);

			if (answer == "More" && flag == true)
			{
				librarian->printMoreBooks(DB, categoryName, count);
			}
			else if (answer == "Update")
			{
				Update(DB);
			}
			else if (answer == "UpdateBook")
			{
				string isbn;
				cout << "Please enter the ISBN of the book you want to update: ";
				getline(cin, isbn);
				trim(isbn);
				Book* book = DB.findBookByISBN(isbn);
				if (book)
				{
					cout << "Available Copies:" << book->getAvailableCopies() << endl;
					cout << "Which field would you like to update? Choose from the following options:\n"
						<< "1. Book Name\n"
						<< "2. Authors\n"
						<< "3. Publisher\n"
						<< "4. Categories\n"
						<< "5. Add Available Copies\n"
						<< "6. Maximum Loan Duration (Days) -it will be valid for new loans only  \n"
						<< "Enter the corresponding number: ";

					string book_detail;
					getline(cin, book_detail);
					trim(book_detail);
					while (book_detail !="1" && book_detail != "2" && book_detail != "3" && book_detail != "4" && book_detail != "5" && book_detail != "6")
					{
						cout << "Enter number from the options above: ";
						getline(cin, book_detail);
						trim(book_detail);
					}
					
					if (book_detail == "1")
					{
						string new_bookName;
						cout << "Enter book Name:" << endl;
						getline(cin, new_bookName);
						trim(new_bookName);
						while (new_bookName == "")
						{
							cout << "Enter valid book Name:" << endl;
							getline(cin, new_bookName);
							trim(new_bookName);
						}
						librarian->updateBook(DB, isbn, "bookName", new_bookName);
					}
					else if (book_detail == "2")
					{
						string select;
						cout << "How would you like to update the authors?\n";
						cout << "1. Replace all authors\n";
						cout << "2. Add a new author\n";
						cout << "3. Remove an existing author\n";
						getline(cin, select);
						trim(select);
						while (select != "1" && select != "2" && select != "3")
						{
							cout << "Enter valid select number:" << endl;
							getline(cin, select);
							trim(select);
						}
						
						if (select == "1")
						{
							string new_authors;
							cout << "Enter the author's names, separated by commas: " << endl;
							getline(cin, new_authors);
							trim(new_authors);
							while (new_authors=="")
							{
								cout << "Enter authors again:" << endl;
								getline(cin, new_authors);
								trim(new_authors);
							}
							librarian->updateBook(DB, isbn, "authors1", new_authors);

						}
						else if (select == "2")
						{
							string new_author;
							cout << "Enter the author name that you want to add: " << endl;
							getline(cin, new_author);
							trim(new_author);
							while (new_author == "")
							{
								cout << "Enter author again:" << endl;
								getline(cin, new_author);
								trim(new_author);
							}
							librarian->updateBook(DB, isbn, "authors2", new_author);

						}
						else if (select == "3")
						{
							string rm_author;
							cout << "Enter the author name that you want to remove: " << endl;
							getline(cin, rm_author);
							trim(rm_author);
							while (rm_author == "")
							{
								cout << "Enter author that you want to remove again:" << endl;
								getline(cin, rm_author);
								trim(rm_author);
							}
							librarian->updateBook(DB, isbn, "authors3", rm_author);
						}
					}
					else if (book_detail == "3")
					{
						string new_publisher;
						cout << "Enter the publisher's names:" << endl;
						getline(cin, new_publisher);
						trim(new_publisher);
						while (new_publisher == "")
						{
							cout << "Enter publisher again:" << endl;
							getline(cin, new_publisher);
							trim(new_publisher);
						}
						librarian->updateBook(DB, isbn, "publisher", new_publisher);
					}
					else if (book_detail == "4")
					{
						string select;
						cout << "How would you like to update the category?\n";
						cout << "1. Replace all categories\n";
						cout << "2. Add a new category\n";
						cout << "3. Remove an existing category\n";
						getline(cin, select);
						trim(select);
						while (select != "1" && select != "2" && select != "3")
						{
							cout << "Enter valid select number:" << endl;
							getline(cin, select);
							trim(select);
						}
						if (select == "1")
						{
							string new_categories;
							cout << "Enter the names of Categories, separated by commas: " << endl;
							getline(cin, new_categories);
							trim(new_categories);
							while (new_categories == "")
							{
								cout << "Enter categories again:" << endl;
								getline(cin, new_categories);
								trim(new_categories);
							}
							librarian->updateBook(DB, isbn, "category1", new_categories);

						}
						else if (select == "2")
						{
							string new_category;
							cout << "Enter the category name that you want to add: " << endl;
							getline(cin, new_category);
							trim(new_category);
							while (new_category == "")
							{
								cout << "Enter category again:" << endl;
								getline(cin, new_category);
								trim(new_category);
							}
							librarian->updateBook(DB, isbn, "category2", new_category);

						}
						else if (select == "3")
						{
							string rm_category;
							cout << "Enter category that you want to remove again:" << endl;
							getline(cin, rm_category);
							trim(rm_category);
							while (rm_category == "")
							{
								cout << "Enter categories again:" << endl;
								getline(cin, rm_category);
								trim(rm_category);
							}
							librarian->updateBook(DB, isbn, "category3", rm_category);
						}
						
					}
					else if (book_detail == "5")
					{
						string addCopies;
						cout << "Enter how much copies do you want to add: " << endl;
						getline(cin, addCopies);
						trim(addCopies);
						while (!isDigitsOnly(addCopies) || stoi(addCopies) <= 0) {
							cout << "Invalid input. Please enter a positive number: ";
							getline(cin, addCopies);
							trim(addCopies);
						}
						librarian->updateBook(DB, isbn, "availableCopies", addCopies);
					}
					else if (book_detail == "6")
					{
						string maxloan;
						cout << "Enter the maximum loan duration in days: " << endl;
						getline(cin, maxloan);
						trim(maxloan);
						while (!isDigitsOnly(maxloan) || stoi(maxloan) < 0) {
							cout << "Invalid input. Please enter a positive number: ";
							getline(cin, maxloan);
							trim(maxloan);
						}
						librarian->updateBook(DB, isbn, "maxLoanDurationDays", maxloan);
					}
				}
				else
				{
					cout << "The book does not exist in the system, try again." << endl;
				}

			}
			else if (answer == "AddBook")
			{
				string isbn, bookName, publisher, availableCopies, maxLoanDays;

				cout << "Enter ISBN: ";
				getline(cin, isbn);
				trim(isbn);
				
				while (isbn.length() != 13)
				{
					cout << "Enter ISBN again (13-digits number): ";
					getline(cin, isbn);
					trim(isbn);
				}
				if (DB.findBookByISBN(isbn) != nullptr)
				{
					cout << "Book already in system" << endl;
					continue;
				}

				cout << "Enter Book Name: ";
				getline(cin, bookName);
				trim(bookName);

				while (bookName == "")
				{
					cout << "Enter book Name again: ";
					getline(cin, bookName);
					trim(bookName);
				}

				cout << "Enter authors (comma-separated): ";
				string authorsInput;
				getline(cin, authorsInput);

				while (authorsInput == "")
				{
					cout << "Enter authors again: ";
					getline(cin, authorsInput);
					trim(authorsInput);
				}
				
				cout << "Enter publisher: ";
				getline(cin, publisher);
				trim(publisher);
				
				while (publisher == "")
				{
					cout << "Enter publisher again: ";
					getline(cin, publisher);
					trim(publisher);
				}


				cout << "Enter categories (comma-separated): ";
				string categoriesInput;
				getline(cin, categoriesInput);

				while (categoriesInput == "")
				{
					cout << "Enter categories again: ";
					getline(cin, categoriesInput);
					trim(categoriesInput);
				}


				cout << "Enter total copies available: ";
				getline(cin, availableCopies);
				trim(availableCopies);
				while (!isDigitsOnly(availableCopies) || stoi(availableCopies) <= 0) {
					cout << "Invalid input. Please enter a positive number: ";
					getline(cin, availableCopies);
					trim(availableCopies);
				}

				cout << "Enter maximum loan duration (days): ";
				getline(cin, maxLoanDays);
				trim(maxLoanDays);
				while (!isDigitsOnly(maxLoanDays) || stoi(maxLoanDays) <= 0) {
					cout << "Invalid input. Please enter a positive number: ";
					getline(cin, maxLoanDays);
					trim(maxLoanDays);
				}
				
				// Create a Book object (stack allocation, no memory leak)
				Book* book = new Book(isbn, bookName, publisher, stoi(availableCopies), stoi(maxLoanDays));

				// Add the book to the library database
				librarian->addBook(DB, book);
				DB.updateAuthorCategoryByNewBook(isbn, categoriesInput, authorsInput,',');
			}
			else if (answer == "AddClient")
			{
				string id_newClient, name_newClient, password_newClient;
				cout << "Enter client's ID:" << endl;
				getline(cin, id_newClient);
				while (id_newClient.length() != 9 || !isDigitsOnly(id_newClient)) {
					cout << "ID Invalid! Please enter a 9-digit number: ";
					getline(cin, id_newClient);
				}

				Loaner* loaner = DB.findLoanersById(id_newClient);
				Librarian* oldlibrarian = DB.findLibrarianById(id_newClient);
				if (oldlibrarian)
				{
					cout << "Cannot add the client. A librarian with this ID already exists." << endl;
				}
				else if (loaner)
				{
					cout << "Cannot add the client. A client with this ID already exists." << endl;
				}
				else {
					cout << "Enter client's name:" << endl;
					getline(cin, name_newClient);
					while (name_newClient == "")
					{
						cout << "Enter name again: ";
						getline(cin, name_newClient);
						trim(name_newClient);
					}

					cout << "Enter client's password:" << endl;
					getline(cin, password_newClient);
					while (password_newClient == "")
					{
						cout << "Enter password again: ";
						getline(cin, password_newClient);
						trim(password_newClient);
					}
					Loaner* new_client = new Loaner(id_newClient, name_newClient, password_newClient);
					librarian->addClient(DB, new_client);
				}

			}
			else if (parts.first == "Print")
			{
				vector<string> arguments;
				split_to_vector(parts.second, ' ', arguments);
				
				if (arguments.size() == 1 && isDigitsOnly(arguments[0]) && arguments[0].size()==13)//check if someone try to put isbn with more than 1 word
				{
					librarian->printBookDetails(DB, arguments[0]);
				}
				else
				{
					cout << "ISBN incorrect, write again all command" << endl;
				}

			}
			else if (parts.first == "PrintBooks")
			{
				count = 0;
				categoryName = parts.second;
				librarian->printBooksByCategory(DB, categoryName, count);
				flag = true;

			}
			else if (parts.first == "Search")
			{
				librarian->search(DB, parts.second);
			}
			else if (parts.first == "RmBook")
			{
				vector<string> arguments;
				split_to_vector(parts.second, ',', arguments);
				if (arguments.size() == 1)
				{
					Book* book = DB.findBookByISBN(arguments[0]);
					if (book)
					{
						librarian->removeBook(DB, arguments[0]);
					}
					else
					{
						cout << "We're sorry, Book does not exist in the library." << endl;
					}
				}
				else
				{
					cout << "ISBN incorrect, write again the command" << endl;
				}

			}
			else if (parts.first == "RmClient")
			{
				vector<string> arguments;
				split_to_vector(parts.second, ',', arguments);
				if (arguments.size() == 1)
				{
					if (arguments[0].length() == 9 && isDigitsOnly(arguments[0]))
					{
						Loaner* loaner = DB.findLoanersById(arguments[0]);
						if (loaner)
						{
							librarian->removeClient(DB, arguments[0]);
						}
						else
						{
							cout << "We're sorry, Client does not exist in the library." << endl;
						}
					}
					else
						cout << "ID incorrect must be 9-digit number, write again the command" << endl;
				}
				else
				{
					cout << "ID incorrect, write again the command" << endl;
				}
			}
			else if (parts.first == "AddCategory")
			{
				string cat;
				cat = parts.second;
				while (cat == "")
				{
					cout << "Enter valid name: ";
					getline(cin, cat);
					trim(cat);
				}
				librarian->addCategory(DB, cat);
			}
			else if (parts.first == "RmCategory")
			{
				librarian->removeCategory(DB, parts.second);
			}
			else if (parts.first == "setMaxLoans")
			{
				vector<string> arguments;
				split_to_vector(parts.second, ',', arguments);
				if (arguments.size() == 1 && isDigitsOnly(arguments[0]))
				{
					librarian->setMaxLoans(stoi(arguments[0]));
				}
				else
					cout << "Incorrect input, must be positive number. write again the command" << endl;
			}
			else if (answer == "Exit")
			{
				return;
			}
			else if (answer == "More" && flag == false)
			{
				cout << "Command not available at the moment. Please run printbooks first." << endl;
				}
			else
			{
				cout << "Invalid command. Please try again." << endl;
				}
		}
	}
	else
	{
		Loaner* loaner = DB.findLoanersById(m_id);

		while (true)
		{
			displayMenuLoaner();
			DB.hardestBookToGet();
			string answer;
			getline(cin, answer);
			pair<string, string> parts;
			split_to_pair(answer, ' ', parts);

			if (answer == "More" && flag == true)
			{
				loaner->printMoreBooks(DB, categoryName, count);
			}
			else if (answer == "Update")
			{
				Update(DB);
			}
			else if (parts.first == "Print")
			{
				vector<string> arguments;
				split_to_vector(parts.second, ' ', arguments);

				if (arguments.size() == 1 && isDigitsOnly(arguments[0]))//check if someone try to put isbn with more than 1 word
				{
					loaner->printBookDetails(DB, arguments[0]);
				}
				else
				{
					cout << "ISBN incorrect, write again all command" << endl;
				}

			}
			else if (parts.first == "PrintBooks")
			{
				count = 0;
				categoryName = parts.second;
				loaner->printBooksByCategory(DB, categoryName, count);
				flag = true;

			}
			else if (parts.first == "Return")
			{
				vector<string> arguments;
				split_to_vector(parts.second, ' ', arguments);
				if (isDigitsOnly(parts.second) && arguments.size() == 1 && arguments[0].size() == 13)
				{
					loaner->returnBookByISBN(DB, m_id, parts.second);
				}
				else
				{
					loaner->returnBookByName(DB, m_id, parts.second);
				}
				
			}
			else if (parts.first == "Search")
			{
				loaner->search(DB, parts.second);
			}
			else if (parts.first == "Cancel")
			{
				vector<string> arguments;
				split_to_vector(parts.second, ' ', arguments);
				if (isDigitsOnly(parts.second) && arguments.size() == 1 && arguments[0].size() == 13)
				{
					loaner->cancelReservationByISBN(DB, m_id, parts.second);
				}
				else
				{
					loaner->cancelReservationByName(DB, m_id, parts.second);
				}
			}
			else if (parts.first == "Loan")
			{
				vector<string> arguments;
				split_to_vector(parts.second, ' ', arguments);
				if (isDigitsOnly(parts.second) && arguments.size() == 1 && arguments[0].size() == 13)
				{
					loaner->loanBookByISBN(DB, m_id, parts.second);
				}
				else
				{
					loaner->loanBookByName(DB, m_id, parts.second);
				}
			}
			else if (answer == "PrintLoans")
			{
				loaner->printActiveLoans(DB, m_id);
			}
			else if (answer == "PrintReservation")
			{
				loaner->printReservations(DB, m_id);
			}
			else if (answer == "PrintHistory")
			{
				loaner->printLoanHistory(DB, m_id);
			}
			else if (answer == "Top3")
			{
				DB.top3Books();
			}
			else if (answer == "Exit")
			{
				return;
			}
			else if (answer == "More" && flag == false)
			{
				cout << "Command not available at the moment. Please run printbooks first." << endl;
			}
			else
			{
				cout << "Invalid command. Please try again." << endl;
			}
		}
	}
}


void displayMenuLibrarian()
{
	cout << endl << "========================================================" << endl;
	cout << "                LIBRARY MANAGEMENT SYSTEM          " << endl;
	cout << "========================================================" << endl;
	cout << "  Command                           |  Description" << endl;
	cout << "--------------------------------------------------------" << endl;
	cout << "  Print <ISBN>                      |  View book details by ISBN" << endl;
	cout << "  PrintBooks <category>             |  View first 10 books in a category" << endl;
	cout << "  More                              |  Show next 10 books in the list" << endl;
	cout << "  Search <text_search>              |  Search for books" << endl;
	cout << "  Update                            |  Edit your or a client's details" << endl;
	cout << "  AddBook                           |  Add a new book to the catalog" << endl;
	cout << "  UpdateBook                        |  Modify book information" << endl;
	cout << "  RmBook <ISBN>                     |  Remove a book by ISBN" << endl;
	cout << "  AddClient                         |  Register a new client" << endl;
	cout << "  RmClient <ID>                     |  Delete a client by ID" << endl;
	cout << "  AddCategory <category>            |  Create a new book category" << endl;
	cout << "  RmCategory <category>             |  Delete a category" << endl;
	cout << "  setMaxLoans <numLoans>            |  Set max loans per client" << endl;
	cout << "  Exit                              |  Quit the system" << endl;
	cout << "--------------------------------------------------------" << endl;
	cout << "Note: Enter commands as shown (without angle brackets)." << endl;
	cout << "Example: Print 9781234567897" << endl;
	cout << "========================================================" << endl;
}
void displayMenuLoaner()
{
	cout << endl << "========================================================" << endl;
	cout << "                LIBRARY LOAN SYSTEM                    " << endl;
	cout << "========================================================" << endl;
	cout << "  Command                          |  Description" << endl;
	cout << "--------------------------------------------------------" << endl;
	cout << "  Print <ISBN>                     |  View book details by ISBN" << endl;
	cout << "  PrintBooks <category>            |  View first 10 books in a category" << endl;
	cout << "  More                             |  Show next 10 books in the list" << endl;
	cout << "  Loan <ISBN>                      |  Loan a book by ISBN" << endl;
	cout << "  Loan <name>                      |  Loan a book by name" << endl;
	cout << "  Return <ISBN>                    |  Return a book by ISBN" << endl;
	cout << "  Return <name>                    |  Return a book by name" << endl;
	cout << "  Cancel <ISBN>                    |  Cancel a reservation by ISBN" << endl;
	cout << "  Cancel <name>                    |  Cancel a reservation by name" << endl;
	cout << "  Search <text_search>             |  Search for a book" << endl;
	cout << "  Update                           |  Update your personal details" << endl;
	cout << "  PrintLoans                       |  View your active loans" << endl;
	cout << "  PrintReservation                 |  View your current reservations" << endl;
	cout << "  PrintHistory                     |  View your completed loans" << endl;
	cout << "  Top3                             |  View 3 favorite books in the library" << endl;
	cout << "  Exit                             |  Quit the system" << endl;
	cout << "--------------------------------------------------------" << endl;
	cout << "Note: Enter commands as shown (without angle brackets)." << endl;
	cout << "Example: Loan 9781234567897" << endl;
	cout << "========================================================" << endl;
}

void split_to_pair(const string& input, char delimiter, pair<string, string>& result) {
	result.first.clear();
	result.second.clear();

	string::const_iterator it = input.begin();
	while (it != input.end() && *it != delimiter) {
		result.first += *it;
		++it;
	}

	if (it != input.end()) ++it; // Skip the delimiter

	while (it != input.end()) {
		result.second += *it;
		++it;
	}

	trim(result.first);
	trim(result.second);
}

bool isDigitsOnly(const string& str) {

	if (str.empty()) return false;
	int i = 0;
	while (i < str.length()) {
		if (!isdigit(str[i])) return false;
		i++;
	}
	return true;

}

void runApp()
{
	try {
		Library_DB DB;
		cli* CLI = firstScreenApp(DB);
		if (CLI)
		{
			CLI->secondScreenApp(DB);
			delete CLI;
			cout << endl << "Thank you for using the Library System. See you next time!" << endl;
			return;
		}
		throw runtime_error("We're sorry you couldn't access our application. Please contact a librarian or the library for assistance.");
	}
	catch (const exception& e) {
		cout << e.what() << endl;
	}
	catch (...) {
		cout << "An unexpected error occurred. Good Bye, see you next time :)" << endl;
	}
}