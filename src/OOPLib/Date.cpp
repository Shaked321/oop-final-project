#include <iostream>
#include "Date.h"

using namespace std;

// Constructor 
Date::Date(int d, int m, int y)
	: m_day(d), m_month(m), m_year(y) {
	set_day_number(m_day, m_month, m_year);
}

// Constructor from string
Date::Date(const string& date)
	: m_day(stoi(date.substr(0, 2))),
	m_month(stoi(date.substr(3, 2))),
	m_year(stoi(date.substr(6, 4))) {
	set_day_number(m_day, m_month, m_year);
}

// Constructor from day number
Date::Date(unsigned long n) : m_day_number(n) {
	set_day_month_year(m_day_number);
}

// Copy Constructor
Date::Date(const Date& d)
	: m_day(d.m_day), m_month(d.m_month), m_year(d.m_year), m_day_number(d.m_day_number) {}

// Constructor current date
Date::Date() {
	time_t current_date;
	time(&current_date);
	struct tm local_time;

	if (localtime_s(&local_time, &current_date)) // Try & Catch
		cout << "error in converting time" << endl;

	m_day = local_time.tm_mday;
	m_month = local_time.tm_mon + 1;
	m_year = local_time.tm_year + 1900;

	set_day_number(m_day, m_month, m_year);
}

Date::~Date() {}

unsigned Date::get_day_number() const {
	return m_day_number;
}

void Date::set_day_number(int d, int m, int y) {
	m_day_number = 0;
	for (int i = 0; i < y; i++)
		m_day_number += NUM_DAYS_YEAR + is_leap_year(i);
	for (int i = 1; i < m; i++)
		m_day_number += num_days_month(i, y);
	m_day_number += m_day - 1;
}

void Date::set_day_month_year(unsigned n) {
	m_day_number = n;
	for (m_year = 0; n >= NUM_DAYS_YEAR; m_year++)
		n -= NUM_DAYS_YEAR + is_leap_year(m_year);
	for (m_month = 1; n >= num_days_month(m_month, m_year); m_month++)
		n -= num_days_month(m_month, m_year);
	m_day = n + 1;
}

int Date::get_day() const { return m_day; }
int Date::get_month() const { return m_month; }
int Date::get_year() const { return m_year; }

void Date::set_day(int d) {
	m_day = d;
	set_day_number(m_day, m_month, m_year);
}

void Date::set_month(int m) {
	m_month = m;
	set_day_number(m_day, m_month, m_year);
}

void Date::set_year(int y) {
	m_year = y;
	set_day_number(m_day, m_month, m_year);
}

// Assignment Operator
Date& Date::operator=(const Date& d) {
	if (this != &d) {
		m_day = d.m_day;
		m_month = d.m_month;
		m_year = d.m_year;
		m_day_number = d.m_day_number;
	}
	return *this;
}

// Arithmetic Operators
Date Date::operator+(int days) const {
	return Date(m_day_number + days);
}

Date& Date::operator+=(int days) {
	m_day_number += days;
	set_day_month_year(m_day_number);
	return *this;
}

// Comparison Operators
bool Date::operator==(const Date& d) const { return m_day_number == d.m_day_number; }
bool Date::operator<(const Date& d) const { return m_day_number < d.m_day_number; }
bool Date::operator>(const Date& d) const { return m_day_number > d.m_day_number; }
bool Date::operator<=(const Date& d) const { return !(*this > d); }
bool Date::operator>=(const Date& d) const { return !(*this < d); }

// Stream Operators
ostream& operator<<(ostream& os, const Date& d) {
	os << d.m_day << "/" << d.m_month << "/" << d.m_year;
	return os;
}

// Leap year checking
bool is_leap_year(int year) {
	if (year % 400 == 0) return true;
	if (year % 100 == 0) return false;
	if (year % 4 == 0) return true;
	return false;
}

// Number of days in month
int num_days_month(int month, int year) {
	if (month == 4 || month == 6 || month == 9 || month == 11) return 30;
	if (is_leap_year(year) && month == 2) return 29;
	if (!is_leap_year(year) && month == 2) return 28;
	return 31;
}

Date& from_day_number(unsigned long n) {
	Date d(n);
	return d;
}

const string Date::date2string(unsigned n) {
	Date d(m_day_number + n);
	string day ,month ;
	if (d.m_day < 10) {
		day = "0" + to_string(d.m_day);
	}
	else {
		day = to_string(d.m_day);
	}
	if (d.m_month < 10) {
		month = "0" + to_string(d.m_month);
	}
	else {
		month = to_string(d.m_month);
	}

	
	return day + '/' + month + '/' + to_string(d.m_year);
}

