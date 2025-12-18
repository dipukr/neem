#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <assert.h>
#include "string.h"

String::String(char c)
{
	count = 1;
	total = count + 1;
	chars = new char[total];
	chars[0] = c;
	chars[1] = 0;
}

String::String(int sz)
{
	count = 0;
	total = sz;
	chars = new char[total];
	chars[0] = 0;
}

String::String(int size, char c)
{
	count = size;
	total = size + 1;
	chars = new char[total];
	memset(chars, c, count);
	chars[count] = 0;
}

String::String(const char* str)
{
	count = strlen(str);
	total = count + 1;
	chars = new char[total];
	strcpy(chars, str);
}

String::String(const String &arg)
{
	count = arg.size();
	total = count + 1;
	chars = new char[total];
	strcpy(chars, arg.chars);
}

String::~String()
{
	if (chars != nullptr)
		delete[] chars;
}

void String::operator=(const String &rhs)
{
	if (this != &rhs) {
		delete[] chars;
		count = rhs.count;
		total = rhs.total;
		chars = new char[total];
		strcpy(chars, rhs.chars);
	}
}

void String::operator+=(const String &rhs)
{
	int ncount = count + rhs.count;
	if (ncount >= total) {
		total = ncount * 2;
		char *ptr = chars;
		chars  = new char[total];
		strcpy(chars, ptr);
		delete[] ptr;
	}
	strcpy(chars + count, rhs.chars);
	count = ncount;
}

String String::operator+(const String &rhs)
{
	String result(*this);
	result += rhs;
	return result;
}

char& String::operator[](int index)
{
	assert(index < count);
	return chars[index];
}

char String::operator[](int index) const
{
	assert(index < count);
	return chars[index];
}

void String::clear()
{
	count = 0;
	total = 0;
	chars[0] = 0;
}

void String::resize(int sz)
{
	total = sz;
	if (sz < count) count = sz;
	char *pt = chars;
	chars = new char[sz];
	memset(chars, 0, sz);
	memcpy(chars, pt, count);
}

int String::findFirst(char c) const
{
	if (c == 0) return String::NO_POS;
	char *ptr = strchr(chars, c);
	return ptr != nullptr ? ptr - chars : String::NO_POS;
}

int String::findLast(char c) const
{
	if (c == 0) return String::NO_POS;
	char *ptr = strrchr(chars, c);
	return ptr != nullptr ? ptr - chars: String::NO_POS;
}

String String::substr(int start, int end) const
{
	assert(start >= 0 and end >= 0 and start < count and end < count);
	int len = end - start;
	String str(len, 0);
	memcpy(str.chars, chars + start, len);
	return str;
}

String String::sub(int start, int sz) const
{
	assert(start + sz >= 0 and start + sz < count);
	String str(sz, 0);
	memcpy(str.chars, chars + start, sz);
	return str;
}

String String::leftPart(int end) const 
{
	assert(end >= 0 and end < count);
	return substr(0, end);
}

String String::rightPart(int start) const
{
	assert(start < count);
	return substr(start, count - 1);
}

String String::format(const char *fmt, ...)
{
	char buf[256];
	va_list args;
	va_start(args, fmt);
	vsnprintf(buf, 256, fmt, args);
	va_end(args);
	return buf;
}