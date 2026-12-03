#pragma once
#include "serialization.h"

struct DNode {
	string key;
	DNode* prev = nullptr;
	DNode* next = nullptr;
};

class Dlist {
	private:
	DNode* head = nullptr;
	DNode* tail = nullptr;

	Dlist(const Dlist&);
	Dlist& operator=(const Dlist&);

	public:
	Dlist() {}

	void Clear();
	void LPUSH(const string& data);
	void LPUSH_End(const string& data);
	void LPUSH_After(DNode* node, const string& data);
	void LPUSH_Before(DNode* node, const string& data);
	void LDEL_Head();
	void LDEL_End();
	void LDEL_After(DNode* prev_node);
	void LDEL_Before(DNode* next_node);
	DNode* LGET(const string& find_data);
	DNode* LGET_Reverse(const string& find_data);
	void LDEL(const string& find_data);
	void PRINT();
	void PRINT_Reverse();
	void Save(ostream& out) const;
	void Load(istream& in);
	~Dlist();
};
