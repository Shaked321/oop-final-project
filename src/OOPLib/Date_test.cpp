#include <iostream>
#include "Date.h"
#include <time.h>
using namespace std;

#define   _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

#ifdef _DEBUG
#ifndef DBG_NEW
#define DBG_NEW new ( _NORMAL_BLOCK , __FILE__ , __LINE__ )
#define new DBG_NEW
#endif
#endif  // _DEBUG


void test_date_class() {
    cout << "Testing Date class..." << endl;

    // Test Constructors
    Date d1(15, 2, 2024);
    cout << "Date initialized with (15,2,2024): " << d1 << endl;

    Date d2("01/01/2000");
    cout << "Date initialized from string \"01/01/2000\": " << d2 << endl;

    Date d3(730485); // Some large day number
    cout << "Date initialized from day number 730485: " << d3 << endl;

    Date d4;
    cout << "Current Date: " << d4 << endl;

    // Test Copy Constructor
    Date d5 = d1;
    cout << "Copied Date (d1 -> d5): " << d5 << endl;

    // Test Arithmetic Operators
    Date d6 = d1 + 10;
    cout << "Date after adding 10 days to d1: " << d6 << endl;

    d1 += 5;
    cout << "Date after adding 5 days to d1: " << d1 << endl;

    // Test Comparison Operators
    cout << "Comparing d1 and d2: " << (d1 == d2 ? "Equal" : "Not Equal") << endl;
    cout << "Comparing d1 and d6: " << (d1 < d6 ? "d1 is earlier" : "d1 is later or same") << endl;

    // Test Getters
    cout << "Day: " << d1.get_day() << ", Month: " << d1.get_month() << ", Year: " << d1.get_year() << endl;

    // Test Setters
    d1.set_day(20);
    d1.set_month(12);
    d1.set_year(2025);
    cout << "Updated d1 to 20/12/2025: " << d1 << endl;
}