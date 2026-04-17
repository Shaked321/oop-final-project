#ifndef _CLIH
#define _CLIH

#include "OOPLib.h"

class cli
{
private:
    const string m_id;
    const bool m_is_librarian;
public:
    cli(const string& id, bool is_librarian); //C-tor
    ~cli();                 //D-tor


    void Update(Library_DB& DB);
    void secondScreenApp(Library_DB& DB);//run until exit
};

//Menu for librarian and loaner
void displayMenuLibrarian();
void displayMenuLoaner();

//run first screen(login)
cli* firstScreenApp(Library_DB& DB);

void runApp(); //run the app 


//help func
bool isDigitsOnly(const string& str);
void split_to_pair(const string& input, char delimiter, pair<string, string>& result);

#endif