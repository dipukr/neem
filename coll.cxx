#pragma once

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <time.h>
#include <ostream>
#include <initializer_list>

using std::cout;
using std::endl;

#define null NULL
#define KB 1024
#define MB KB*KB
#define GB KB*KB*KB

#define eval(x) time_t start = clock();\
    x;\
    time_t end = clock();\
    printf("Time elapsed: %d micros.\n", (end - start));

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;
typedef uint8_t ui8;
typedef uint16_t ui16;
typedef uint32_t ui32;
typedef uint64_t ui64;
typedef uint32_t uint;
typedef int8_t byte;

class String;

struct Error
{
	static void fatal(const char *what);
	static void error(String &what);
	static void assert(bool flag, const char *what);
};

void Error::fatal(const char *what)
{
	printf("Fatal error: %s\n", what);
	exit(EXIT_FAILURE);
}

void Error::assert(bool flag, const char *what)
{
	if (flag == false) {
		printf("Assertion failed: %s\n", what);
		exit(EXIT_FAILURE);
	}
}









template<class T>
class Set
{
	struct TreeNode
	{
		T data;
		int height = 0;
		int factor = 0;
		TreeNode *left = nullptr;
		TreeNode *right = nullptr;
		TreeNode(T data) : data(data) {}
	};
	
	TreeNode *root = nullptr;
	int count = 0;

	bool contains(TreeNode *node, const T &data) const
	{
		if (node == nullptr) return false;
		if (data < node->data) return contains(node->left, data);
		else if (data > node->data) return contains(node->right, data);
		else return true;
	}

	void update(TreeNode *node)
	{
		int lh = (node->left == nullptr) ? -1 : node->left->height;
		int rh = (node->right == nullptr) ? -1 : node->right->height;
		node->height = (lh > rh ? lh : rh) + 1;
		node->factor = rh - lh;
	}

	TreeNode* balance(TreeNode *root)
	{
		if (root->factor == -2) {
			if (root->left->factor <= 0)
	    		return leftLeftCase(root);
	    	return leftRightCase(root);
		} else if (root->factor == +2) {
			if (root->right->factor >= 0)
				return rightRightCase(root);
			return rightLeftCase(root);	
		}
		return root;
	}

	TreeNode* insert(TreeNode *root, const T &data)
	{
		if (root == nullptr)
			return new TreeNode(data);
		if (data > root->data)
			root->right = insert(root->right, data);
		else root->left = insert(root->left, data);
		update(root);
		return balance(root);
	}

	TreeNode* erase(TreeNode *root, const T &data)
	{
		if (root == nullptr) return root;
		if (data < root->data)
			root->left = erase(root->left, data);
		else if (data > root->data) 
			root->right = erase(root->right, data);
		else {
			if (root->left == nullptr and root->right == nullptr) {
				delete root;
				return nullptr;
			} else if (root->left == nullptr) {
				delete root;
				return root->right;
			} else if (root->right == nullptr) {
				delete root;
				return root->left;
			} else {
				TreeNode *minNode = findMin(root->right);
				root->data = minNode->data;
				root->right = erase(root->right, minNode->data);
			}
		}
		update(root);
		return balance(root);
	}

	TreeNode* leftLeftCase(TreeNode *node)
	{
		return rightRotation(node);
	}

	TreeNode* rightRightCase(TreeNode *node)
	{
		return leftRotation(node);
	}
	
	TreeNode* leftRightCase(TreeNode *node)
	{
		node->left = leftRotation(node->left);
		return rightRotation(node);
	}

	TreeNode* rightLeftCase(TreeNode *node)
	{
		node->right = rightRotation(node->right);
		return leftRotation(node);
	}

	TreeNode* leftRotation(TreeNode *node)
	{
		TreeNode *parent = node->right;
		node->right = parent->left;
		parent->left = node;
		update(node);
		update(parent);
		return parent;
	}

	TreeNode* rightRotation(TreeNode *node)
	{
		TreeNode *parent = node->left;
		node->left = parent->right;
		parent->right = node;
		update(node);
		update(parent);
		return parent;
	}

	TreeNode* findMin(TreeNode *root) const
	{
		while (root->left != nullptr)
			root = root->left;
		return root;
	}

	TreeNode* findMax(TreeNode *root) const
	{
		while (root->right != nullptr)
			root = root->right;
		return root;	
	}
public:
	Set();
	Set(const Set &arg);
	~Set();
	
	void operator=(const Set &rhs);

	Set operator+(const T &rhs);
	Set operator+(const Set &rhs);
	Set operator-(const T &rhs);
	Set operator-(const Set &rhs);
	
	void operator+=(const T &rhs);
	void operator+=(const Set &rhs);
	void operator-=(const T &rhs);
	void operator-=(const Set &rhs);

	bool contains(const T &data) const;
	void insert(const T &data);
	void erase(const T &data);

	T findMin() const;
	T findMax() const;

	void clear();
	List<T> traverse() const;

	int size() const;
	int height() const;
	bool empty() const;
};

template<class T>
Set<T>::Set() {}

template<class T>
Set<T>::~Set<T>()
{
	if (!empty())
		clear();
}

template<class T>
Set<T>::Set(const Set &arg)
{
	if (this == &arg) return;
	Queue<TreeNode*> queue;
	queue.enqueue(arg.root);
	while (queue.notEmpty()) {
		TreeNode *node = queue.dequeue();
		insert(node->data);
		if (node->left != nullptr) queue.enqueue(node->left);
		if (node->right != nullptr) queue.enqueue(node->right);
	}
}

template<class T>
void Set<T>::operator=(const Set<T> &rhs)
{
	if (this == &rhs) return;
	clear();
	Queue<TreeNode*> queue;
	queue.enqueue(rhs.root);
	while (queue.notEmpty()) {
		TreeNode *node = queue.dequeue();
		insert(node->data);
		if (node->left != nullptr) queue.enqueue(node->left);
		if (node->right != nullptr) queue.enqueue(node->right);
	}
}

template<class T>
Set<T> Set<T>::operator+(const T &rhs)
{
	Set<T> set(*this);
	set += rhs;
	return set;
}

template<class T>
Set<T> Set<T>::operator+(const Set<T> &rhs)
{
	Set<T> set(*this);
	set += rhs;
	return set;
}

template<class T>
Set<T> Set<T>::operator-(const T &rhs)
{
	Set<T> set(*this);
	set -= rhs;
	return set;
}

template<class T>
Set<T> Set<T>::operator-(const Set<T> &rhs)
{
	Set<T> set(*this);
	set -= rhs;
	return set;
}

template<class T>
void Set<T>::operator+=(const T &rhs)
{
	insert(rhs);
}

template<class T>
void Set<T>::operator+=(const Set<T> &rhs)
{
	Queue<TreeNode*> queue;
	queue.enqueue(rhs.root);
	while (queue.notEmpty()) {
		TreeNode *node = queue.dequeue();
		insert(node->data);
		if (node->left != nullptr) queue.enqueue(node->left);
		if (node->right != nullptr) queue.enqueue(node->right);
	}
}

template<class T>
void Set<T>::operator-=(const T &rhs)
{
	erase(rhs);
}

template<class T>
void Set<T>::operator-=(const Set<T> &rhs)
{
	Queue<TreeNode*> queue;
	queue.enqueue(rhs.root);
	while (queue.notEmpty()) {
		TreeNode *node = queue.dequeue();
		erase(node->data);
		if (node->left != nullptr) queue.enqueue(node->left);
		if (node->right != nullptr) queue.enqueue(node->right);
	}
}

template<class T>
void Set<T>::insert(const T &data)
{
	if (!contains(data)) {
		root = insert(root, data);
		count++;
	}
}

template<class T>
bool Set<T>::contains(const T &data) const
{
	return contains(root, data);
}

template<class T>
void Set<T>::erase(const T &data)
{
	if (contains(data)) {
		root = erase(root, data);
		count--;
	}
}

template<class T>
T Set<T>::findMin() const
{
	if (empty()) Error::fatal("Tree is empty.");
	return findMin(root)->data;	
}

template<class T>
T Set<T>::findMax() const
{
	if (empty()) Error::fatal("Tree is empty.");
	return findMax(root)->data;	
}

template<class T>
void Set<T>::clear()
{
	Queue<TreeNode*> queue;
	queue.enqueue(root);
	while (queue.notEmpty()) {
		TreeNode *node = queue.dequeue();
		if (node->left != nullptr) queue.enqueue(node->left);
		if (node->right != nullptr) queue.enqueue(node->right);
		delete node;
	}
	this->root = nullptr;
	this->count = 0;
}

template<class T>
List<T> Set<T>::traverse() const
{
	List<T> array(size());
	Queue<TreeNode*> queue;
	queue.enqueue(root);
	while (queue.notEmpty()) {
		TreeNode *node = queue.dequeue();
		array.add(node->data);
		if (node->left != nullptr) queue.enqueue(node->left);
		if (node->right != nullptr) queue.enqueue(node->right);
	}
	return array;
}

template<class T>
int Set<T>::size() const
{
	return count;
}

template<class T>
int Set<T>::height() const
{
	return root == nullptr ? -1 : root->height;
}

template<class T>
bool Set<T>::empty() const
{
	return size() == 0;
}



void Error::error(String &what)
{
	printf("ERROR: %s\n", what.cstr());
	exit(EXIT_FAILURE);
}

template<class T>
std::ostream& operator<<(std::ostream &lhs, const List<T> &rhs)
{
	lhs << "[";
	for (int i = 0; i < rhs.size(); i++) {
		if (i > 0) lhs << ", ";
		lhs << rhs[i];
	}
	lhs << "]";
	return lhs;
}

template<class T>
class BinaryHeap
{
	Array<T> data;

	void moveUP();
	void moveDown();
	void swap(int i, int j);
	bool hasParent(int i) const;
	bool hasLeft(int i) const;
	bool hasRight(int i) const;
	int left(int i) const;
	int right(int i) const;
	int parent(int i) const;
public:
	BinaryHeap();
	virtual ~BinaryHeap();

	void insert(const T &elem);
	const T& getMin() const;
	T deleteMin();
	
	int size() const;
	bool empty() const;
	bool notEmpty() const;
};


template<class T>
BinaryHeap<T>::BinaryHeap() {}

template<class T>
BinaryHeap<T>::~BinaryHeap() {}

template<class T>
void BinaryHeap<T>::insert(const T &elem)
{
	data.add(elem);
	moveUP();
}

template<class T>
T BinaryHeap<T>::deleteMin()
{
	T result = getMin();
	data[0] = data[data.size() - 1];
	data.remove(data.size() - 1);
	moveDown();
	return result;
}

template<class T>
const T& BinaryHeap<T>::getMin() const
{
	if (empty()) Error::fatal("Heap underflow.");
	return data[0];
}

template<class T>
void BinaryHeap<T>::moveUP()
{
	int index = data.size() - 1;
	while (hasParent(index) && data[index] < data[parent(index)]) {
		swap(index, parent(index));
		index = parent(index);
	}
}

template<class T>
void BinaryHeap<T>::moveDown()
{
	int index = 0;
	while (hasLeft(index)) {
		int lhs = left(index);
		int rhs = right(index);
		int smaller = lhs;
		if (hasRight(index) && data[rhs] < data[lhs])
			smaller = rhs;
		if (data[smaller] < data[index])
			swap(smaller, index);
		else break;
		index = smaller;
	}
}

template<class T>
void BinaryHeap<T>::swap(int i, int j)
{
	T temp = data[i];
	data[i] = data[j];
	data[j] = temp;
}

template<class T>
bool BinaryHeap<T>::hasParent(int i) const
{
	return i > 0;
}

template<class T>
bool BinaryHeap<T>::hasLeft(int i) const
{
	return left(i) < data.size();
}

template<class T>
bool BinaryHeap<T>::hasRight(int i) const
{
	return right(i) < data.size();
}

template<class T>
int BinaryHeap<T>::left(int i) const
{
	return 2 * i + 1;
}

template<class T>
int BinaryHeap<T>::right(int i) const
{
	return 2 * i + 2;
}

template<class T>
int BinaryHeap<T>::parent(int i) const
{
	return (i - 1) / 2;
}

template<class T>
int BinaryHeap<T>::size() const
{
	return data.size();
}

template<class T>
bool BinaryHeap<T>::empty() const
{
	return data.size() == 0;
}

template<class T>
bool BinaryHeap<T>::notEmpty() const
{
	return !empty();
}

int hash(int key) {return int(key);}
int hash(float key) {return int(key);}
int hash(double key) {return int(key);}
int hash(const String &str) {
	int h = 0;
	for (int it = 0; it < str.size(); it++)
		h = 31 * h + str[it];
	return (h & 0x7fffffff);
}

template<class K, class V>
class Map
{
	struct Node
	{
		K key;
		V val;
		Node *next;
		Node(K key, V val) {
			this->key = key;
			this->val = val;
			this->next = nullptr;
		}
	};
	Node** lists = nullptr;
	int listCount = 0;
	int count = 0;
public:
	Map();
	void put(const K &key, const V &val);
	bool hasKey(const K &key);
	void erase(const K &key);

	V get(const K &key);
	V getOrDefault(const K &key, const V &val);
	
	int size() const;
	bool empty() const;
	bool notEmpty() const;
};

template<class K, class V>
Map<K, V>::Map()
{
	listCount = 8;
	lists = new Node*[listCount];
	for (int it(0); it < listCount; it++)
		lists[it] = nullptr;
}

template<class K, class V>
void Map<K, V>::put(const K &key, const V &val)
{
	int h = hash(key) % listCount;
	Node *node = new Node(key, val);
	if (lists[h] == nullptr) lists[h] = node;
	else node->next = lists[h], lists[h] = node;
	count++;
}

template<class K, class V>
bool Map<K, V>::hasKey(const K &key)
{
	int h = hash(key) % listCount;
	for (auto it = lists[h]; it != nullptr; it = it->next)
		if (it->key == key) return true;
	return false;
}

template<class K, class V>
void Map<K, V>::erase(const K &key)
{
	int h = hash(key) % listCount;
	if (lists[h] == nullptr) return;
	if (lists[h]->next == nullptr) {
		delete lists[h];
		lists[h] = nullptr;
		return;
	}
	Node *curr = lists[h], *prev = nullptr;
	while (curr != nullptr) {
		Node *next = curr->next;
		if (curr->key == key) {
			prev->next = curr->next;
			delete curr;
			count--;
			break;
		}
		curr = next;
		prev = curr;
	}
}

template<class K, class V>
V Map<K, V>::get(const K &key)
{
	int h = hash(key) % listCount;
	for (auto it = lists[h]; it != nullptr; it = it->next)
		if (it->key == key) return it->val;
	return V();
}

template<class K, class V>
V Map<K, V>::getOrDefault(const K &key, const V &val)
{
	int h = hash(key) % listCount;
	for (auto it = lists[h]; it != nullptr; it = it->next)
		if (it->key == key) return it->val;
	return val;
}

template<class K, class V>
int Map<K, V>::size() const
{
	return count;
}

template<class K, class V>
bool Map<K, V>::empty() const
{
	return size() == 0;
}

template<class K, class V>
bool Map<K, V>::notEmpty() const
{
	return !empty();
}

class file_reader
{
	FILE *stream = nullptr;
	size_t size = 0;

public:
	file_reader(const char *file);
	~file_reader();

	void seek(U64 loc);
	U64 file_size();
	void close();
	
	void read(byte &val);
	void read(ubyte  &val);
	void read(short &val);
	void read(ushort &val);
	void read(int &val);
	void read(uint &val);
	void read(long &val);
	void read(ulong &val);
	void read(float &val);
	void read(double &val);
	void read(String* &v);
	void read(Value &v);
	void read(Code* &v);
	void read(Class* &v);
	void read(char *dest, size_t sz);	
};

file_reader::file_reader(const char *file)
{
	stream = fopen(file, "rb");
	assert(stream !=  nullptr);
	fseek(stream, 0, SEEK_END);
	size = (U64) ftell(stream);
	fseek(stream, 0, SEEK_SET);
}

file_reader::~file_reader()
{
	fclose(stream);
}

void file_reader::read(S8  &v) {read((char*) &v, sizeof(v));}
void file_reader::read(U8  &v) {read((char*) &v, sizeof(v));}
void file_reader::read(S16 &v) {read((char*) &v, sizeof(v));}
void file_reader::read(U16 &v) {read((char*) &v, sizeof(v));}
void file_reader::read(S32 &v) {read((char*) &v, sizeof(v));}
void file_reader::read(U32 &v) {read((char*) &v, sizeof(v));}
void file_reader::read(S64 &v) {read((char*) &v, sizeof(v));}
void file_reader::read(U64 &v) {read((char*) &v, sizeof(v));}
void file_reader::read(F32 &v) {read((char*) &v, sizeof(v));}
void file_reader::read(F64 &v) {read((char*) &v, sizeof(v));}

void file_reader::read(value &v)
{
	read(v.type);
	switch (v.type) {
	case Data::I64: read(v.i64); break;
	case Data::F64: read(v.f64); break;
	case Data::STR: read(v.str);  break;
	case Data::FUN: read(v.fun); break;
	case Data::CLS: read(v.cls); break;
	default: assert(false);
	}
}

void file_reader::read(text* &v)
{
	char str[1024];
	U32 len(0);
	read(len);
	assert(len < 1024);
	read(str, len);
	str[len] = 0;
	v = new text(str);
}

void file_reader::read(code* &v)
{
	v = (code*) malloc(sizeof(code));
	v->is_native = 0;
	read(v->id);
	read(v->argc);
	read(v->varc);
	read(v->addr);
}



void FileReader::read(Class* &v)
{
	v = (Class*) malloc(sizeof(clas_s));
	read(v->id);
	read(v->data_count);
}

void file_reader::read(char *dest, U64 sz) 
{
	U64 rd = fread(dest, sz, 1, stream);
	assert(rd == 1);
}

void file_reader::seek(U64 pos)
{
	assert(pos < size);
	fseek(stream, pos, SEEK_SET);
}

int file_reader::file_size()
{
	return size;
}

void file_reader::close()
{
	fclose(stream);
}

mem_reader::mem_reader(U8 *src, U64 sz)
{
	mem = src;
	loc = mem;
	mem_total = sz;
	assert(mem != nullptr);
}

void mem_reader::read(S8 &val)
{
	val = *(S8*) loc;
	loc += sizeof(S8);
}

void mem_reader::read(U8 &val)
{
	val = *(U8*) loc;
	loc += sizeof(U8);
}

void mem_reader::read(S16 &val)
{
	val = *(S16*) loc;
	loc += sizeof(S16);
}

void mem_reader::read(U16 &val)
{
	val = *(U16*) loc;
	loc += sizeof(U16);
}

void mem_reader::read(S32 &val)
{
	val = *(S32*) loc;
	loc += sizeof(S32);
}

void mem_reader::read(U32 &val)
{
	val = *(U32*) loc;
	loc += sizeof(U32);
}

void mem_reader::read(S64 &val)
{
	val = *(S64*) loc;
	loc += sizeof(S64);
}

void mem_reader::read(U64 &val)
{
	val = *(U64*) loc;
	loc += sizeof(U64);
}

void mem_reader::read(F32 &val)
{
	val = *(F32*) loc;
	loc += sizeof(F32);
}

void mem_reader::read(F64 &val)
{
	val = *(F64*) loc;
	loc += sizeof(F64);
}

void mem_reader::read(char* &s)
{
	U32 sz = 0;
	read(sz);
	s = (char*) malloc(sz + 1);
	for (U32 a = 0; a < sz; a++)
		*(s + a) = loc[a];
	s[sz] = 0;
	loc += sz;
}

class FileWriter
{
	FILE *stream = nullptr;

public:
	FileWriter(const char *file);
	~FileWriter();
	void close();
	
	void write(S8  val);
	void write(U8  val);
	void write(S16 val);
	void write(U16 val);
	void write(S32 val);
	void write(U32 val);
	void write(S64 val);
	void write(U64 val);
	void write(F32 val);
	void write(F64 val);
	void write(String &v);
	void write(const char *src, U64 sz);
};

class MemoryWriter
{
	U8 *mem = nullptr;
	U8 *loc = nullptr;
	U64 mem_total = 0;

public:
	mem_writer(U64 sz);
	~mem_writer();

	U8* get_mem();
	U64 size();
	void reset();

	void write(S8  val);
	void write(U8  val);
	void write(S16 val);
	void write(U16 val);
	void write(S32 val);
	void write(U32 val);
	void write(S64 val);
	void write(U64 val);
	void write(F32 val);
	void write(F64 val);
	void write(char* s);

};

FileWriter::FileWriter(const char *filename)
{
	stream = fopen(filename, "wb");
	if (stream == nullptr)
		fatal("file open error");
}

FileWriter::~FileWriter()
{
	fclose(stream);
}



void FileWriter::write(S8  v) {write((char*) &v, sizeof(v));}
void FileWriter::write(U8  v) {write((char*) &v, sizeof(v));}
void FileWriter::write(S16 v) {write((char*) &v, sizeof(v));}
void FileWriter::write(U16 v) {write((char*) &v, sizeof(v));}
void FileWriter::write(S32 v) {write((char*) &v, sizeof(v));}
void FileWriter::write(U32 v) {write((char*) &v, sizeof(v));}
void FileWriter::write(S64 v) {write((char*) &v, sizeof(v));}
void FileWriter::write(U64 v) {write((char*) &v, sizeof(v));}
void FileWriter::write(F32 v) {write((char*) &v, sizeof(v));}
void FileWriter::write(F64 v) {write((char*) &v, sizeof(v));}

void FileWriter::write(text &v)
{
	U32 sz = v.size();
	write(sz);
	write((char*) v.cstr(), sz);
}

void FileWriter::write(value &v)
{

}

void FileWriter::write(code *v)
{

}

void FileWriter::write(clas_s *v)
{

}

void FileWriter::write(const char *src, U64 sz)
{
	U64 wr = fwrite(src, sz, 1, stream);
	assert(wr == 1);
}

void FileWriter::close()
{
	fclose(stream); 
}

MemWriter::MemWriter(U64 sz)
{
	mem = (U8*) malloc(sz);
	assert(mem != nullptr);
	loc = mem;
	mem_total = sz;
}

MemWriter::~MemWriter()
{
	free(mem);
	loc = nullptr;
	mem = nullptr;
}

U8* MemWriter::get_mem()
{
	return mem;
}

U64 MemWriter::size()
{
	return mem_total;
}

void MemWriter::write(S8 val)
{
	*(S8*) loc = val;
	loc += sizeof(S8);
}

void MemWriter::write(U8 val)
{
	*(U8*) loc = val;
	loc += sizeof(U8);
}

void MemWriter::write(S16 val)
{
	*(S16*) loc = val;
	loc += sizeof(S16);
}

void MemWriter::write(U16 val)
{
	*(U16*) loc = val;
	loc += sizeof(U16);
}

void MemWriter::write(S32 val)
{
	*(S32*) loc = val;
	loc += sizeof(S32);
}

void MemWriter::write(U32 val)
{
	*(U32*) loc = val;
	loc += sizeof(U32);
}

void MemWriter::write(S64 val)
{
	*(S64*) loc = val;
	loc += sizeof(S64);
}

void MemWriter::write(U64 val)
{
	*(U64*) loc = val;
	loc += sizeof(U64);
}

void MemWriter::write(F32 val)
{
	*(F32*) loc = val;
	loc += sizeof(F32);
}

void MemWriter::write(F64 val)
{
	*(F64*) loc = val;
	loc += sizeof(F64);
}

void MemWriter::write(char* s)
{
	if (s == nullptr) return;
	U32 sz = strlen(s);
	write(sz);
	for (U32 a = 0; a < sz; a++)
		*(loc + a) = s[a];
	loc += sz;
}