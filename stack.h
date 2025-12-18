#pragma once
#include <assert.h>

template<class T>
class Stack
{
	struct Node {T data; Node *next;};
	Node *head = nullptr;
	int count = 0;

public:
	Stack();
	Stack(const Stack &arg);
	~Stack();

	void operator=(const Stack &rhs);
	
	void push(const T &elem);
	const T& peek() const;
	T pop();
	
	void reverse();
	void clear();
	
	int size() const;
	bool empty() const;
};

template<class T>
Stack<T>::Stack() {}

template<class T>
Stack<T>::~Stack()
{
	clear();
}

template<class T>
Stack<T>::Stack(const Stack<T> &arg)
{
	for (auto it = arg.head; it != nullptr; it = it->next)
		push(it->data);
	reverse();
}

template<class T>
void Stack<T>::operator=(const Stack<T> &rhs)
{
	if (this == &rhs) return;
	else clear();
	for (auto it = rhs.head; it != nullptr; it = it->next)
		push(it->data);
	reverse();
}

template<class T>
void Stack<T>::push(const T &elem)
{
	Node *node = new Node;
	node->data = elem;
	node->next = head;
	head = node;
	count++;
}

template<class T>
T Stack<T>::pop()
{
	assert(!empty());
	T retval = head->data;
	Node *node = head;
	head = head->next;
	delete node;
	count--;
	return retval;
}

template<class T>
const T& Stack<T>::peek() const
{
	assert(!empty());
	return head->data;
}

template<class T>
void Stack<T>::clear()
{
	Node *curr = head;
	while (curr != nullptr) {
		Node *next = curr->next;
		delete curr;
		curr = next;
	}
	this->count = 0;
	this->head = nullptr;
}

template<class T>
void Stack<T>::reverse()
{
	Node *prev = nullptr, *curr = head;
	while (curr != nullptr) {
		Node *next = curr->next;
		curr->next = prev;
		prev = curr;
		curr = next;
	}
	head = prev;
}

template<class T>
int Stack<T>::size() const
{
	return count;
}

template<class T>
bool Stack<T>::empty() const
{
	return size() == 0;
}