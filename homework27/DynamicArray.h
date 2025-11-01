#pragma once
#include<iostream>
using namespace std;

class DynamicArray
{
	int* arr;
	size_t capacity;
	size_t elCounter;
public:
	DynamicArray();
	DynamicArray(size_t size);
	DynamicArray(const DynamicArray& other);
	DynamicArray(DynamicArray&& other);
	~DynamicArray();

	void add(int value);
	void remove(size_t index);
	int get(size_t index);
	size_t getSize() const;
	size_t getCapacity() const;

	void print() const;

	int& operator[](size_t index);
	DynamicArray operator+(const DynamicArray& other);
	int* operator+=(int el);
	DynamicArray& operator=(const DynamicArray& other);
	DynamicArray& operator=(DynamicArray&& other);
	bool operator==(const DynamicArray& other);
};