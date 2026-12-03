#pragma once
#include "serialization.h"

struct Node {
	string key;
	Node* next = nullptr;
};

class Flist {
	private:
	Node* head = nullptr;

	Flist(const Flist&);
	Flist& operator=(const Flist&);

	public:
	Flist() {}

	void Clear();
	void FPUSH(const string& data);
	void FPUSH_End(const string& data);
	void FPUSH_After(Node* node, const string& data);
	void FPUSH_Before(Node* node, const string& data);
	void FDEL_After(Node* prev_node);
	void FDEL_Head();
	void FDEL_End();
	void FDEL_Before(Node* next_node);
	Node* FGET(const string& find_data);
	void FDEL(const string& find_data);
	void PRINT();
	void Save(ostream& out) const;
	void Load(istream& in);
	~Flist();
};
