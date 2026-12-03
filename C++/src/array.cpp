#include "../headers/array.h"
#include <utility>

void Array::Clear() {
	delete[] data;
	data = nullptr;
	size = 0;
}

void Array::MPUSH(const string& value) {
	string* new_data = new string[size + 1];
	for (int i = 0; i < size; ++i) new_data[i] = data[i];
	new_data[size] = value;
	delete[] data;
	data = new_data;
	size++;
}

void Array::MPUSH_Index(int index, const string& value) {
	if (index < 0 || index > size) return;
	string* new_data = new string[size + 1];
	for (int i = 0; i < index; ++i) new_data[i] = data[i];
	new_data[index] = value;
	for (int i = index; i < size; ++i) new_data[i + 1] = data[i];
	delete[] data;
	data = new_data;
	size++;
}

string Array::MGET(int index) const {
	if (index < 0 || index >= size) return "";
	return data[index];
}

void Array::MDEL(int index) {
	if (index < 0 || index >= size) return;
	string* new_data = new string[size - 1];
	for (int i = 0; i < index; ++i) new_data[i] = data[i];
	for (int i = index + 1; i < size; ++i) new_data[i - 1] = data[i];
	delete[] data;
	data = new_data;
	size--;
}


void Array::MSET(int index, const string& value) {
	if (index < 0 || index >= size) return;
	data[index] = value;
}

int Array::MLEN() const {
	return size;
}

void Array::PRINT() {
	for (int i = 0; i < size; ++i) cout << data[i] << " ";
	cout << endl;
}


Array::Array(int n) {
	
	data = new string[n];
	size = n;
}

void Array::Swap(Array& other) {
	std::swap(data, other.data);
	std::swap(size, other.size);
}

Array::~Array() { Clear(); }

void Array::Save(ostream& out) const {
	WriteBinary(out, size);
	for (int i = 0; i < size; i++) WriteString(out, data[i]);
}

void Array::Load(istream& in) {
	int n = ReadCount(in);
	Array tmp(n);
	for (int i = 0; i < n; i++) tmp.data[i] = ReadString(in);
	Swap(tmp);
}
