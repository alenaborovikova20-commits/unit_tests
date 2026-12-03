#include "../headers/stack.h"
#include <utility>

void Stack::Clear() {
	while (head) SPOP();
}

void Stack::SPUSH(const string& data) {
	
	SNode* new_node = new SNode{data, head};
	head = new_node;
}

void Stack::SPOP() {
	if (!head) return;
	SNode* del = head;
	head = del->ptr;
	delete del;
}

void Stack::PRINT() {
	
	for (SNode* c = head; c; c = c->ptr) {
		cout << c->field << endl;
	}
}


string Stack::Top() const {
	if (!head) throw runtime_error("empty");
	return head->field;
}

Stack::~Stack() { Clear(); }

void Stack::Save(ostream& out) const {
	int n = 0;
	for (SNode* cur = head; cur; cur = cur->ptr) n++;
	WriteBinary(out, n);
	for (SNode* cur = head; cur; cur = cur->ptr) WriteString(out, cur->field);
}

void Stack::Load(istream& in) {
	int n = ReadCount(in);
	Stack tmp;
	for (int i = 0; i < n; i++) tmp.SPUSH(ReadString(in));
	Stack reversed;
	while (tmp.head) { reversed.SPUSH(tmp.head->field); tmp.SPOP(); }
	std::swap(head, reversed.head);
}
