#pragma once
#include "serialization.h"

struct QNode {
	string data;
	QNode* next = nullptr;
};

class Queue {
	private:
	QNode* head = nullptr;
	QNode* tail = nullptr;

	Queue(const Queue&);
	Queue& operator=(const Queue&);

	public:
	Queue() {}

	void QPUSH(const string& data);
	void QPOP();
	void PRINT();
	void Clear();
	string Front() const;
	void Save(ostream& out) const;
	void Load(istream& in);
	~Queue();
};
