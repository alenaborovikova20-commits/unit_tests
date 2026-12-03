#include "../headers/dlist.h"
#include <utility>

void Dlist::Clear() {
	DNode* cur = head;
	while (cur) { DNode* n = cur->next; delete cur; cur = n; }
	head = nullptr;
	tail = nullptr;
}

void Dlist::LPUSH(const string& data) {
	DNode* n = new DNode{data, nullptr, head};
	if (head) head->prev = n;
	else tail = n;
	head = n;
}

void Dlist::LPUSH_End(const string& data) {
	DNode* n = new DNode{data, tail, nullptr};
	if (!head) { head = n; }
	else { tail->next = n; }
	tail = n;
}

void Dlist::LPUSH_After(DNode* node, const string& data) {
	if (!node) return;
	DNode* n = new DNode{data, node, node->next};
	if (node->next) node->next->prev = n;
	else tail = n;
	node->next = n;
}

void Dlist::LPUSH_Before(DNode* node, const string& data) {
	if (!node || !head) return;
	if (head == node) {
		LPUSH(data);
		return; 
	}
	DNode* n = new DNode{data, node->prev, node};
	node->prev->next = n;
	node->prev = n;
}

void Dlist::LDEL_Head() {
	if (!head) return;
	DNode* del = head;
	head = del->next;
	if (head) head->prev = nullptr;
	else tail = nullptr;
	delete del;
}

void Dlist::LDEL_End() {
	if (!head) return;
	if (head == tail) { 
		delete head; 
		head = nullptr; 
		tail = nullptr; 
		return; 
	}
	DNode* del_node = tail;
	tail = tail->prev;
	tail->next = nullptr;
	delete del_node;
}

void Dlist::LDEL_After(DNode* prev_node) {
	if (!prev_node || !prev_node->next) return;
	DNode* del = prev_node->next;
	prev_node->next = del->next;
	if (del->next) del->next->prev = prev_node;
	else tail = prev_node;
	delete del;
}

void Dlist::LDEL_Before(DNode* next_node) {
	if (!next_node || !head || head == next_node) return;
	if (head->next == next_node) {
		LDEL_Head(); 
		return; 
	}
	DNode* del = next_node->prev;
	del->prev->next = next_node;
	next_node->prev = del->prev;
	delete del;
}

DNode* Dlist::LGET(const string& find_data) {
	DNode* cur = head;
	while (cur) { if (cur->key == find_data) return cur; cur = cur->next; }
	return nullptr;
}

DNode* Dlist::LGET_Reverse(const string& find_data) {
	if (!head) return nullptr;
	DNode* cur = tail;
	while (cur) { if (cur->key == find_data) return cur; cur = cur->prev; }
	return nullptr;
}

void Dlist::LDEL(const string& find_data) {
	if (!head) return;
	if (head->key == find_data) { LDEL_Head(); return; }
	DNode* cur = head;
	while (cur->next) {
		if (cur->next->key == find_data) { LDEL_After(cur); return; }
		cur = cur->next;
	}
}

void Dlist::PRINT() {
	for (DNode* c = head; c; c = c->next) cout << c->key << " ";
	cout << endl;
}

void Dlist::PRINT_Reverse() {
	if (!head) return;
	DNode* cur = tail;
	while (cur) { cout << cur->key << " "; cur = cur->prev; }
	cout << endl;
}


Dlist::~Dlist() { Clear(); }

void Dlist::Save(ostream& out) const {
	int n = 0;
	for (DNode* cur = head; cur; cur = cur->next) n++;
	WriteBinary(out, n);
	for (DNode* cur = head; cur; cur = cur->next) WriteString(out, cur->key);
}

void Dlist::Load(istream& in) {
	int n = ReadCount(in);
	Dlist tmp;
	for (int i = 0; i < n; i++) tmp.LPUSH_End(ReadString(in));
	std::swap(head, tmp.head);
	std::swap(tail, tmp.tail);
}
