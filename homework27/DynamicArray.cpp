#include "DynamicArray.h"
#include<iostream>
using namespace std;

DynamicArray::DynamicArray()
{
	arr = nullptr;
	capacity = 0;
	elCounter = 0;
}

DynamicArray::DynamicArray(size_t size)
{
	arr = new int[size];
	capacity = size;
	elCounter = 0;
}

DynamicArray::DynamicArray(const DynamicArray& other)
{
	capacity = other.capacity;
	elCounter = 0;
	arr = new int[capacity];
	for (size_t i = 0; i < other.elCounter; i++) {
		arr[i] = other.arr[i];
		elCounter++;
	}
}

DynamicArray::DynamicArray(DynamicArray&& other)
{
	capacity = other.capacity;
	elCounter = 0;
	arr = new int[capacity];
	for (size_t i = 0; i < other.elCounter; i++) {
		arr[i] = other.arr[i];
		elCounter++;
	}
	other.arr = nullptr;
	other.capacity = 0;
	other.elCounter = 0;
}

DynamicArray::~DynamicArray()
{
	delete[] arr;
}

void DynamicArray::add(int value)
{
	if (elCounter < capacity) {
		arr[elCounter] = value;
		elCounter++;
	}
	else {
		int* tempArr = new int[capacity];
		for (size_t i = 0; i < elCounter; i++) {
			tempArr[i] = arr[i];
		}
		delete[] arr;
		capacity *= 2;
		arr = new int[capacity];
		for (size_t i = 0; i < elCounter; i++) {
			arr[i] = tempArr[i];
		}
		arr[elCounter] = value;
		elCounter++;
		delete[] tempArr;
	}
}

void DynamicArray::remove(size_t index)
{
	if (elCounter == 0) {
		cout << "There is no way to delete elements because the array is empty" << endl;
		return;
	}
	if (index >= elCounter) {
		cout << "Index out of range" << endl;
		return;
	}
	else {
		int* tempArr = new int[capacity];
		for (size_t i = 0; i < index; i++) {
			tempArr[i] = arr[i];
		}
		for (size_t i = index + 1; i < capacity; i++) {
			tempArr[i - 1] = arr[i];
		}
		delete[] arr;
		arr = tempArr;
		elCounter--;
	}
}

int DynamicArray::get(size_t index)
{
	if (elCounter != 0) {
		if (elCounter >= index) { return arr[index]; }
		else { cout << "This index does not have an element" << endl; return 0; }
	}
	else { cout << "I can't get an element from an empty array" << endl; return 0; }
}

size_t DynamicArray::getSize() const
{
	return elCounter;
}

size_t DynamicArray::getCapacity() const
{
	return capacity;
}

void DynamicArray::print() const
{
	if (elCounter != 0) {
		for (size_t i = 0; i < elCounter; i++) {
			cout << arr[i] << " ";
		}
		cout << endl;
	}
	else { cout << "I can't print an empty array" << endl; }
}

int& DynamicArray::operator[](size_t index)
{
	return arr[index];
}

DynamicArray DynamicArray::operator+(const DynamicArray& other)
{
	DynamicArray temp;
	temp.capacity = capacity + other.capacity;
	temp.arr = new int[temp.capacity];
	for (size_t i = 0; i < elCounter; i++) {
		temp.arr[i] = arr[i];
		temp.elCounter++;
	}
	for (size_t i = 0; i < other.elCounter; i++) {
		temp.arr[i + elCounter] = other.arr[i];
		temp.elCounter++;
	}
	return temp;
}

int* DynamicArray::operator+=(int el)
{
	if (elCounter < capacity) {
		arr[elCounter] = el;
		elCounter++;
		return arr;
	}
	else {
		int* tempArr = new int[capacity];
		for (size_t i = 0; i < elCounter; i++) {
			tempArr[i] = arr[i];
		}
		delete[] arr;
		capacity *= 2;
		arr = new int[capacity];
		for (size_t i = 0; i < elCounter; i++) {
			arr[i] = tempArr[i];
		}
		arr[elCounter] = el;
		elCounter++;
		delete[] tempArr;
		return arr;
	}
}

DynamicArray& DynamicArray::operator=(const DynamicArray& other)
{
	if (this == &other) return *this;
	if (this->arr != nullptr) delete[] arr;
	capacity = other.capacity;
	arr = new int[capacity];
	for (size_t i = 0; i < other.elCounter; i++) {
		arr[i] = other.arr[i];
		elCounter++;
	}
	return *this;
}

DynamicArray& DynamicArray::operator=(DynamicArray&& other)
{
	if (this == &other) return *this;
	if (this->arr != nullptr) delete[] arr;
	capacity = other.capacity;
	arr = new int[capacity];
	for (size_t i = 0; i < other.elCounter; i++) {
		arr[i] = other.arr[i];
		elCounter++;
	}
	other.arr = nullptr;
	other.capacity = 0;
	other.elCounter = 0;
	return *this;
}

bool DynamicArray::operator==(const DynamicArray& other)
{
	if (capacity != other.capacity) return false;
	else {
		if (elCounter != other.elCounter) return false;
		else {
			for (size_t i = 0; i < elCounter; i++) {
				if (arr[i] != other.arr[i]) return false;
			}
		}
	}
	return true;
}