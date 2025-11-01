#include "String.h"
#include <iostream>

using namespace std;

String::String(const char* str)
{
    if (str) {
        lenght = 0;
        while (str[lenght] != '\0') {
            lenght++;
        }
        data = new char[lenght + 1];
        for (int i = 0; i < lenght; i++) {
            data[i] = str[i];
        }
        data[lenght] = '\0';
    }
    else {
        lenght = 0;
        data = new char[1];
        data[0] = '\0';
    }
}

String::String(const String& other)
{
    lenght = other.lenght;
    data = new char[lenght + 1];
    for (int i = 0; i < lenght; i++) {
        data[i] = other.data[i];
    }
    data[lenght] = '\0';
}

String::String(String&& other)
{
    lenght = other.lenght;
    data = new char[lenght + 1];
    for (int i = 0; i < lenght; i++) {
        data[i] = other.data[i];
    }
    data[lenght] = '\0';
    other.data = nullptr;
    other.lenght = 0;
}

String& String::operator=(const String& other)
{
    if (this != &other) {
        delete[] data;
        lenght = other.lenght;
        data = new char[lenght + 1];
        for (int i = 0; i < lenght; i++) {
            data[i] = other.data[i];
        }
        data[lenght] = '\0';
    }
    return *this;
}

String& String::operator=(String&& other)
{
    if (this != &other) {
        delete[] data;
        lenght = other.lenght;
        data = new char[lenght + 1];
        for (int i = 0; i < lenght; i++) {
            data[i] = other.data[i];
        }
        data[lenght] = '\0';
        other.data = nullptr;
        other.lenght = 0;
    }
    return *this;
}

String String::operator*(const String& other)
{
    int identElCounter = 0;
    for (size_t i = 0; i < lenght; i++) {
        for (size_t j = 0; j < other.lenght; j++) {
            if (data[i] == other.data[j]) identElCounter++;
        }
    }
    String temp;
    temp.lenght = identElCounter;
    temp.data = new char[temp.lenght + 1];
    int k = 0;
    for (size_t i = 0; i < lenght; i++) {
        for (size_t j = 0; j < other.lenght; j++) {
            if (data[i] == other.data[j]) temp.data[k++] = data[i];
        }
    }
    temp.data[identElCounter] = '\0';
    return temp;
}

String String::operator/(const String& other)
{
    int notIndentElCounter = 0;
    for (size_t i = 0; i < lenght; i++) {
        int skip = false;
        for (size_t j = 0; j < other.lenght; j++) {
            if (data[i] == other.data[j]) {
                skip = true;
                break;
            }
        }
        if (skip == false) notIndentElCounter++;
    }
    String temp;
    temp.lenght = notIndentElCounter;
    temp.data = new char[temp.lenght + 1];
    int k = 0;
    for (size_t i = 0; i < lenght; i++) {
        int skip = false;
        for (size_t j = 0; j < other.lenght; j++) {
            if (data[i] == other.data[j]) {
                skip = true;
                break;
            }
        }
        if (skip == false) temp.data[k++] = data[i];
    }
    temp.data[notIndentElCounter] = '\0';
    return temp;
}

String::~String()
{
    delete[] data;
}

size_t String::size() const
{
    return lenght;
}

bool String::empty() const
{
    return lenght == 0;
}

const char* String::c_str() const
{
    return data;
}

char String::at(int index) const
{
    if (index < 0 || index >= lenght) {
        return '\0';
    }
    return data[index];
}

void String::push_back(char c)
{
    char* newData = new char[lenght + 2];
    for (int i = 0; i < lenght; i++) {
        newData[i] = data[i];
    }
    newData[lenght] = c;
    newData[lenght + 1] = '\0';
    delete[] data;
    data = newData;
    lenght++;
}

void String::pop_back()
{
    if (lenght == 0) {
        return;
    }
    lenght--;
    data[lenght] = '\0';
}

void String::clear()
{
    delete[] data;
    data = new char[1];
    data[0] = '\0';
    lenght = 0;
}

void String::append(const char* str)
{
    if (!str) {
        return;
    }
    int addSize = 0;
    while (str[addSize] != '\0') {
        addSize++;
    }
    char* newData = new char[lenght + addSize + 1];
    for (int i = 0; i < lenght; i++) {
        newData[i] = data[i];
    }
    for (int i = 0; i < addSize; i++) {
        newData[lenght + i] = str[i];
    }
    newData[lenght + addSize] = '\0';
    delete[] data;
    data = newData;
    lenght += addSize;
}

void String::assign(const char* str)
{
    clear();
    append(str);
}

int String::find(char c)
{
    for (int i = 0; i < lenght; i++) {
        if (data[i] == c) {
            return i;
        }
    }
    return -1;
}

String String::substr(int pos, int count) const
{
    if (pos >= lenght) {
        return String();
    }
    if (pos + count > lenght) {
        count = lenght - pos;
    }
    char* buffer = new char[count + 1];
    for (int i = 0; i < count; i++) {
        buffer[i] = data[pos + i];
    }
    buffer[count] = '\0';
    String result(buffer);
    delete[] buffer;
    return result;
}

void String::resize(int newSize)
{
    if (newSize < 0) {
        return;
    }
    char* newData = new char[newSize + 1];
    int minSize;
    if (newSize < lenght) {
        minSize = newSize;
    }
    else {
        minSize = lenght;
    }
    for (int i = 0; i < minSize; i++) {
        newData[i] = data[i];
    }
    for (int i = minSize; i < newSize; i++) {
        newData[i] = '\0';
    }
    newData[newSize] = '\0';
    delete[] data;
    data = newData;
    lenght = newSize;
}