#include <stdio.h>
#include "string.h"
#include "stack.h"
#include "neem.h"
#include "queue.h"
#include "list.h"

// --- Base interface ---
template <typename T>
struct ConsumerBase
{
	virtual ~ConsumerBase() {}
	virtual void call(T) = 0;
	virtual ConsumerBase *clone() const = 0;
};

// --- Wrapper for any callable ---
template <typename T, typename F>
struct ConsumerImpl : ConsumerBase<T>
{
	F func;
	ConsumerImpl(F f) : func(f) {}

	void call(T value) override
	{
		func(value);
	}

	ConsumerImpl *clone() const override
	{
		return new ConsumerImpl(*this);
	}
};

// --- Public Consumer<T> class ---
template <typename T>
class Consumer
{
	ConsumerBase<T> *ptr = nullptr;

public:
	Consumer() = default;

	// Construct from lambda or function pointer
	template <typename F>
	Consumer(F f)
	{
		ptr = new ConsumerImpl<T, F>(f);
	}

	// Copy
	Consumer(const Consumer &other)
	{
		if (other.ptr)
			ptr = other.ptr->clone();
	}

	// Move
	Consumer(Consumer &&other) : ptr(other.ptr)
	{
		other.ptr = nullptr;
	}

	// Copy assign
	Consumer &operator=(const Consumer &other)
	{
		if (this != &other)
		{
			delete ptr;
			ptr = other.ptr ? other.ptr->clone() : nullptr;
		}
		return *this;
	}

	// Move assign
	Consumer &operator=(Consumer &&other)
	{
		if (this != &other)
		{
			delete ptr;
			ptr = other.ptr;
			other.ptr = nullptr;
		}
		return *this;
	}

	~Consumer()
	{
		delete ptr;
	}

	// Invoke like Java's accept()
	void accept(T value) const
	{
		if (ptr)
			ptr->call(value);
	}
};

int main(int argc, char const **argv)
{
	List<int> list;
	list.addLast(100);
	list.addLast(200);
	list.addLast(300);
	list.addLast(400);
	list.addLast(500);

	for (auto iter = list.start(); iter != nullptr; iter = iter->next)
		logger("%d", iter->data);

	list.reverse();

	for (auto iter = list.start(); iter != nullptr; iter = iter->next)
		logger("%d", iter->data);

	Consumer<int> consumer = [](int a)
	{ logger("%shello", abc); };
	consumer.accept(1387);
}