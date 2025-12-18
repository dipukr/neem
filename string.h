#pragma once
#include <string.h>

class String
{
	char *chars = nullptr;
	int total = 0;
	int count = 0;	

public:
	String(char c);
	String(int size);
	String(int size, char c);
	String(const char *str = "");
	String(const String &arg);
	
	virtual ~String();

	void operator=(const String &rhs);
	void operator+=(const String &rhs);

	String operator+(const String &rhs);

	char& operator[](int index);
	char operator[](int index) const;
	
	String substr(int start, int end) const;
	String sub(int start, int sz) const;
	String rightPart(int start) const;
	String leftPart(int end) const;

	int findFirst(char c) const;
	int findLast(char c) const;
	
	void resize(int sz);
	void clear();

	int size() const {return count;}
	bool empty() const {return size() == 0;}
	const char* cstr() const {return chars;}

	static const int NO_POS = -1;
	static String format(const char *fmt, ...);

	bool operator==(const String &rhs) const {return strcmp(this->chars, rhs.chars) == 0;}
	bool operator!=(const String &rhs) const {return strcmp(this->chars, rhs.chars) != 0;}
	bool operator< (const String &rhs) const {return strcmp(this->chars, rhs.chars) <  0;}
	bool operator<=(const String &rhs) const {return strcmp(this->chars, rhs.chars) <= 0;}
	bool operator> (const String &rhs) const {return strcmp(this->chars, rhs.chars) >  0;}
	bool operator>=(const String &rhs) const {return strcmp(this->chars, rhs.chars) >= 0;}
};
