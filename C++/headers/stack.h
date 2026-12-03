#pragma once
#include "serialization.h"

struct SNode {
	string field;
	SNode* ptr = nullptr;
};

class Stack {
	private:
	SNode* head = nullptr;

	Stack(const Stack&);
	Stack& operator=(const Stack&);

	public:
	Stack() {}

	void Clear();
	void SPUSH(const string& data);
	void SPOP();
	void PRINT();
	string Top() const;
	void Save(ostream& out) const;
	void Load(istream& in);
	~Stack();
};
