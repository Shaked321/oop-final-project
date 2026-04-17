#ifndef _DATE_H_
#define _DATE_H_
#include <time.h>
#include <string>
using namespace std;
#define NUM_DAYS_YEAR 365

class Date {

private:

	int m_day, m_month, m_year;
	unsigned m_day_number;

public:

	Date(const Date& d);			// CC
	Date(int d, int m, int y);	// Constructor
	Date(const string& date);	// Constructor
	Date(unsigned long n);          // Constructor
	Date();
	~Date();

	//get set func
	void set_day_number(int d, int m, int y);
	void set_day_month_year(unsigned n);

	unsigned get_day_number() const; // return day_number
	int get_day() const; // return the day
	int get_month() const; // return the month
	int get_year() const; // return the year

	void set_day(int d); // set the day
	void set_month(int m); // set the month
	void set_year(int y); // set the year

	Date& operator=(const Date& d);

	Date operator+(int days) const;
	Date& operator+=(int days);

	bool operator==(const Date& d) const;

	bool operator<(const Date& d) const;
	bool operator>(const Date& d) const;
	bool operator<=(const Date& d) const;
	bool operator>=(const Date& d) const;

	const string date2string(unsigned n = 0);
	
	friend ostream& operator<<(ostream& os, const Date& d);

};

// convert number of days to Date object
Date& from_day_number(unsigned long n);

// return true if year is leap year, false otherwise
bool is_leap_year(int year);

//return number of days in month (year is provided to check leap year)
int num_days_month(int month, int year);

#endif		// _DATE_H_