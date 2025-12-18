#pragma once
#include <assert.h>

template<class T>
class Queue
{
	struct Node {T data; Node *next;};
	Node *tail = nullptr;
	Node *head = nullptr;
	int count = 0;

public:
	Queue();
	Queue(const Queue &arg);
	~Queue();

	void operator=(const Queue &rhs);
	
	void enqueue(const T &elem);
	void offer(const T &elem);

	T dequeue();
	T poll();

	const T& peek() const;
	void clear();

	int size() const;
	bool empty() const;
};

template<class T>
Queue<T>::Queue() {}

template<class T>
Queue<T>::~Queue()
{
	clear();
}

template<class T>
Queue<T>::Queue(const Queue<T> &arg)
{
	for (auto it = arg.head; it != nullptr; it = it->next)
		enqueue(it->data);
}

template<class T>
void Queue<T>::operator=(const Queue<T> &rhs)
{
	if (this == &rhs) return;
	else clear();
	for (auto it = rhs.head; it != nullptr; it = it->next)
		enqueue(it->data);
}

template<class T>
void Queue<T>::enqueue(const T &elem)
{
	Node *node = new Node;
	node->data = elem;
	if (empty()) {
		head = tail = node;
	} else {
		tail->next = node;
		tail = node;
	}
	count++;
}

template<class T>
void Queue<T>::offer(const T &elem)
{
	enqueue(elem);
}

template<class T>
T Queue<T>::dequeue()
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
T Queue<T>::poll()
{
	return dequeue();
}

template<class T>
const T& Queue<T>::peek() const
{
	assert(!empty());
	return head->data;
}

template<class T>
void Queue<T>::clear()
{
	Node *curr = head;
	while (curr != nullptr) {
		Node *next = curr->next;
		delete curr;
		curr = next;
	}
	head = nullptr;
	tail = nullptr;
	count = 0;
}

template<class T>
int Queue<T>::size() const
{
	return count;
}

template<class T>
bool Queue<T>::empty() const
{
	return size() == 0;
}