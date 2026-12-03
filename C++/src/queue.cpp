#include "../headers/queue.h"
#include <utility>

void Queue::QPUSH(const string& data) {
	QNode* n = new QNode{data, nullptr};
	if (tail) tail->next = n;
	tail = n;
	if (!head) head = n;
}

void Queue::QPOP() {
	if (!head) return;
	QNode* del = head;
	head = del->next;
	delete del;
	if (!head) tail = nullptr;
}

void Queue::PRINT() {
	for (QNode* c = head; c; c = c->next) cout << c->data << " ";
	cout << endl;
}

void Queue::Clear() { while (head) QPOP(); }


string Queue::Front() const {
	if (!head) throw runtime_error("empty");
	return head->data;
}

Queue::~Queue() { Clear(); }

void Queue::Save(ostream& out) const {
	int n = 0;
	for (QNode* cur = head; cur; cur = cur->next) n++;
	WriteBinary(out, n);
	for (QNode* cur = head; cur; cur = cur->next) WriteString(out, cur->data);
}

void Queue::Load(istream& in) {
	int n = ReadCount(in);
	Queue tmp;
	for (int i = 0; i < n; i++) tmp.QPUSH(ReadString(in));
	std::swap(head, tmp.head);
	std::swap(tail, tmp.tail);
}
