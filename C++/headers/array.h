#pragma once
#include "serialization.h"



class Array {
	private:
	friend class HashTable;
	string* data = nullptr;
	int size = 0;

	Array(const Array&);
	Array& operator=(const Array&);

	public:
	Array() {}
	Array(int size);

	void Clear();
	void MPUSH(const string& value);
	void MPUSH_Index(int index, const string& value);
	string MGET(int index) const;
	void MDEL(int index);
	void MSET(int index, const string& value);
	int MLEN() const;
	void PRINT();
	void Swap(Array& other);
	void Save(ostream& out) const;
	void Load(istream& in);
	~Array();
};
