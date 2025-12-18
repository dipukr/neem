#pragma once
#include <assert.h>

template<class T>
class Deque
{
	struct Node {T data; Node *next;};	
	Node *head = nullptr;
	Node *tail = nullptr;
	int count = 0;

public:
	Deque();
	~Deque();

	Deque(const Deque &arg);
	void operator=(const Deque &rhs);
	
	void addFirst(const T &elem);
	void addLast(const T &elem);
	
	T removeFirst();
	T removeLast();
	
	const T& first() const;
	const T& last() const;
	
	bool contains(const T &elem);
	void erase(const T &elem);
	void clear();
	void reverse();
	
	int size() const;
	bool empty() const;
};

template<class T>
Deque<T>::Deque() {}

template<class T>
Deque<T>::Deque(const Deque<T> &arg)
{
	operator=(arg);
}

template<class T>
Deque<T>::~Deque()
{
	clear();
}

template<class T>
void Deque<T>::operator=(const Deque<T> &rhs)
{
	if (this == &rhs) return;
	else clear();
	for (auto it = rhs.head; it != nullptr; it = it->next)
		addLast(it->data);
}

template<class T>
bool Deque<T>::contains(const T &elem)
{
	for (auto iter = head; iter != nullptr; iter = iter->next)
		if (iter->data == elem)
			return true;
	return false;
}

template<class T>
void Deque<T>::erase(const T &elem)
{
	assert(!empty());
	if (head->data == elem) {
		removeFirst();
		return;
	}
	Node *curr = head;
	while (curr->next != nullptr) {
		if (curr->next->data == elem) {
			Node *temp = curr->next;
			curr->next = curr->next->next;
			delete temp;
			count--;
			break;
		}
		curr = curr->next;
	}
}

template<class T>
void Deque<T>::addFirst(const T &elem)
{
	Node *node = new Node;
	node->data = elem;
	node->next = nullptr;
	if (empty()) head = tail = node;
	else {
		node->next = head;
		head = node;
	}
	count++;
}

template<class T>
void Deque<T>::addLast(const T &elem)
{
	Node *node = new Node;
	node->data = elem;
	node->next = nullptr;
	if (empty()) head = tail = node;
	else {
		tail->next = node;
		tail = node;
	}
	count++;
}

template<class T>
T Deque<T>::removeFirst()
{
	assert(!empty());
	T elem = head->data;
	Node *node = head;
	head = head->next;
	if (head == nullptr)
		tail = nullptr;
	delete node;
	count--;
	return elem;
}

template<class T>
T Deque<T>::removeLast()
{
	assert(!empty());
	T elem = tail->data;
	erase(elem);
	return elem;
}

template<class T>
void Deque<T>::clear()
{
	while (!empty())
		removeFirst();
}

template<class T>
void Deque<T>::reverse()
{
	if (size() < 2) return;
	Node *prev = nullptr;
	Node *curr = head;
	while (curr != nullptr) {
		Node *next = curr->next;
		curr->next = prev;
		prev = curr;
		curr = next;
	}
	tail = head;
	head = prev;
}

template<class T>
const T& Deque<T>::first() const
{
	assert(!empty());
	return head->data;
}

template<class T>
const T& Deque<T>::last() const
{
	assert(!empty());
	return tail->data;
}

template<class T>
int Deque<T>::size() const
{
	return count;
}

template<class T>
bool Deque<T>::empty() const
{
	return size() == 0;
}