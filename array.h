#pragma once
#include <assert.h>

template<class T>
class Array
{
	T *data = nullptr;
	int count = 0;
	int total = 0;
	
public:
	Array(int sz = 2);
	Array(int sz, const T &val);
	Array(const Array &arg);
	~Array();
	
	void operator=(const Array &rhs);
	bool operator==(const Array &rhs);

	Array operator+(const T &rhs);
	Array operator+(const Array &rhs);
	Array operator-(const T &rhs);
	Array operator-(const Array &rhs);
	
	void operator+=(const T &rhs);
	void operator+=(const Array &rhs);
	void operator-=(const T &rhs);
	void operator-=(const Array &rhs);

	Array& operator<<(const T &rhs);

	T& operator[](int index);
	const T& operator[](int index) const;

	void add(const T &elem);
	void append(const T &elem);
	void addLast(const T &elem);
	void add(const Array &array);
	void erase(const T &elem);
	void erase(const Array &array);
	void insert(int index, const T &elem);
	void remove(int index);
	void removeLast();
	bool contains(const T &elem);
	void reserve(int sz);
	void clear();

	int size() const;
	bool empty() const;
};

template<class T>
Array<T>::Array(int sz)
{
	this->count = 0;
	this->total = sz;
	this->data = new T[sz];
}

template<class T>
Array<T>::Array(int sz, const T &val)
{
	this->count = sz;
	this->total = sz;
	this->data = new T[sz];
	for (int it(0); it < count; it++)
		this->data[it] = val;
}

template<class T>
Array<T>::Array(const Array &arg)
{
	operator=(arg);
}

template<class T>
Array<T>::~Array()
{
	if (data != nullptr)
		delete[] data;
}

template<class T>
void Array<T>::operator=(const Array<T> &rhs)
{
	if (this == &rhs) return;
	this->count = rhs.count;
	this->total = rhs.total;
	delete[] this->data;
	this->data = new T[total];
	for (int it(0); it < count; it++)
		this->data[it] = rhs.data[it];
}

template<class T>
bool Array<T>::operator==(const Array<T> &rhs)
{
	if (this->count != rhs.count) return false;
	for (int it(0); it < count; it++)
		if (this->data[it] != rhs.data[it])
			return false;
	return true;
}

template<class T>
Array<T> Array<T>::operator+(const T &rhs)
{
	Array<T> array(*this);
	array += rhs;
	return array;
}

template<class T>
Array<T> Array<T>::operator+(const Array<T> &rhs)
{
	Array<T> array(*this);
	array += rhs;
	return array;
}

template<class T>
Array<T> Array<T>::operator-(const T &rhs)
{
	Array<T> array(*this);
	array -= rhs;
	return array;
}

template<class T>
Array<T> Array<T>::operator-(const Array<T> &rhs)
{
	Array<T> array(*this);
	array -= rhs;
	return array;
}

template<class T>
void Array<T>::operator+=(const T &rhs)
{
	add(rhs);
}

template<class T>
void Array<T>::operator+=(const Array<T> &rhs)
{
	add(rhs);
}

template<class T>
void Array<T>::operator-=(const T &rhs)
{
	erase(rhs);
}

template<class T>
void Array<T>::operator-=(const Array<T> &rhs)
{
	erase(rhs);
}

template<class T>
Array<T>& Array<T>::operator<<(const T &rhs)
{
	add(rhs);
	return *this;
}

template<class T>
void Array<T>::add(const T &elem)
{
	if (count == total)
		reserve(total * 2);
	data[count] = elem;
	count += 1;
}

template<class T>
void Array<T>::append(const T &elem)
{
	if (count == total)
		reserve(total * 2);
	data[count] = elem;
	count += 1;
}

template<class T>
void Array<T>::addLast(const T &elem)
{
	if (count == total)
		reserve(total * 2);
	data[count] = elem;
	count += 1;
}

template<class T>
void Array<T>::add(const Array<T> &array)
{
	for (int it(0); it < array.size(); it++)
		add(array[it]);
}

template<class T>
void Array<T>::erase(const T &elem)
{
	for (int it(0); it < count; it++)
		if (data[it] == elem)
			erase(it);
}

template<class T>
void Array<T>::erase(const Array<T> &array)
{
	for (int it(0); it < array.size(); it++)
		erase(array[it]);
}

template<class T>
void Array<T>::insert(int index, const T &elem)
{
	if (index >= count) Error::fatal("Array index out of bound.");
	if (count == total) reserve(total * 2);
	for (int it = count; it > index; it--)
		data[it] = data[it - 1];
	data[index] = elem;
	count++;
}

template<class T>
void Array<T>::remove(int index)
{
	if (index >= count) Error::fatal("Array index out of bound1.");
	count--;
	for (int it = index; it < count; it++)
		data[it] = data[it + 1];
}

template<class T>
void Array<T>::removeLast()
{
	if (empty()) Error::fatal("Array is empty.");
	count -= 1;
}

template<class T>
bool Array<T>::contains(const T &elem)
{
	for (int it(0); it < count; it++)
		if (data[it] == elem)
			return true;
	return false;
}

template<class T>
void Array<T>::reserve(int sz)
{
	T *temp = data;
	data = new T[sz];
	for (int it(0); it < count; it++)
		data[it] = temp[it];
	total = sz;
	delete[] temp;
}

template<class T>
void Array<T>::clear()
{
	if (data != nullptr) delete[] data;
	count = 0;
	total = 0;
}

template<class T>
T& Array<T>::operator[](int index)
{
	if (index >= count) Error::fatal("Array index out of bound2.");
	return data[index];
}

template<class T>
const T& Array<T>::operator[](int index) const
{
	if (index >= count) Error::fatal("Array index out of bound3.");
	return data[index];
}

template<class T>
int Array<T>::size() const
{
	return count;
}

template<class T>
bool Array<T>::empty() const
{
	return size() == 0;
}