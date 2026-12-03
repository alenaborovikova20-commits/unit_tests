#include "../headers/flist.h"
#include <utility>

void Flist::Clear() {
	Node* cur = head;
	while (cur) { Node* n = cur->next; delete cur; cur = n; }
	head = nullptr;
}

void Flist::FPUSH(const string& data) {
	head = new Node{data, head};
}

void Flist::FPUSH_End(const string& data) {
	Node* new_node = new Node{data, nullptr};
	if (!head) { head = new_node; return; }
	Node* cur = head;
	while (cur->next) cur = cur->next;
	cur->next = new_node;
}

void Flist::FPUSH_After(Node* node, const string& data) {
	if (!node) return;
	node->next = new Node{data, node->next};
}

void Flist::FPUSH_Before(Node* node, const string& data) {
	if (!node || !head) return;
	if (head == node) { 
		head = new Node{data, head}; 
		return; 
	}
	Node* cur = head;
	while (cur->next && cur->next != node) { cur = cur->next; }
	if (!cur->next) return;
	cur->next = new Node{data, cur->next};
}

void Flist::FDEL_After(Node* prev_node) {
	if (!prev_node || !prev_node->next) return;
	Node* del = prev_node->next;
	prev_node->next = del->next;
	delete del;
}

void Flist::FDEL_Head() {
	if (!head) return;
	Node* del = head;
	head = del->next;
	delete del;
}

void Flist::FDEL_End() {
	if (!head) return;
	if (!head->next) { delete head; head = nullptr; return; }
	Node* cur = head;
	while (cur->next->next) cur = cur->next;
	delete cur->next;
	cur->next = nullptr;
}

void Flist::FDEL_Before(Node* next_node) {
	if (!next_node || !head || head == next_node) return;
	if (head->next == next_node) { FDEL_Head(); return; }
	Node* cur = head;
	while (cur->next && cur->next->next != next_node) cur = cur->next;
	if (!cur->next) return;
	Node* del = cur->next;
	cur->next = del->next;
	delete del;
}

Node* Flist::FGET(const string& find_data) {
	Node* cur = head;
	while (cur) { 
		if (cur->key == find_data) return cur;
		cur = cur->next; 
	}
	return nullptr;
}

void Flist::FDEL(const string& find_data) {
	if (!head) return;
	if (head->key == find_data) { FDEL_Head(); return; }
	Node* cur = head;
	while (cur->next) {
		if (cur->next->key == find_data) { FDEL_After(cur); return; }
		cur = cur->next;
	}
}

void Flist::PRINT() {
	for (Node* c = head; c; c = c->next) cout << c->key << " ";
	cout << endl;
}


Flist::~Flist() { Clear(); }

void Flist::Save(ostream& out) const {
	int n = 0;
	for (Node* cur = head; cur; cur = cur->next) n++;
	WriteBinary(out, n);
	for (Node* cur = head; cur; cur = cur->next) WriteString(out, cur->key);
}

void Flist::Load(istream& in) {
	int n = ReadCount(in);
	Flist tmp;
	for (int i = 0; i < n; i++) tmp.FPUSH_End(ReadString(in));
	std::swap(head, tmp.head);
}
