#include "../headers/array.h"
#include "../headers/flist.h"
#include "../headers/dlist.h"
#include "../headers/queue.h"
#include "../headers/stack.h"
#include "../headers/hash_table.h"
#include "../headers/avl.h"
#include <fstream>

int passed = 0;
int failed = 0;

void Check(const string& name, const string& expected, const string& received) {
	bool ok = expected == received;
	if (ok) passed++;
	else failed++;
	cout << (ok ? "[OK] " : "[FAIL] ") << name << endl;
	cout << "  Expected: " << expected << " | Received: " << received << endl;
}

void Check(const string& name, bool result) {
	Check(name, "true", result ? "true" : "false");
}

template<class T> void RoundTrip(T& a, T& b, const string& name) {
	ofstream out(name, ios::binary);
	if (!out) throw runtime_error("Cannot open " + name);
	a.Save(out);
	out.close();
	if (!out) throw runtime_error("Cannot write " + name);
	ifstream in(name, ios::binary);
	if (!in) throw runtime_error("Cannot read " + name);
	b.Load(in);
	cout << "  Binary file: " << name << endl;
}

void TestArray() {
	Array a, b;
	a.MPUSH("apple"); a.MPUSH("pear");
	Check("MPUSH / MLEN", "2", to_string(a.MLEN()));
	Check("MGET", "apple", a.MGET(0));
	a.MSET(0, "plum"); Check("MSET", "plum", a.MGET(0));
	a.MDEL(1); Check("MDEL", "1", to_string(a.MLEN()));
	RoundTrip(a, b, "array.bin");
	Check("Save / Load", b.MLEN() == 1 && b.MGET(0) == "plum");
}

void TestFlist() {
	Flist a, b;
	a.FPUSH("apple"); a.FPUSH_End("pear");
	Check("FPUSH / FGET", a.FGET("apple") != nullptr);
	a.FDEL("apple"); Check("FDEL", a.FGET("apple") == nullptr);
	RoundTrip(a, b, "flist.bin");
	Check("Save / Load", b.FGET("pear") != nullptr && b.FGET("apple") == nullptr);
}

void TestDlist() {
	Dlist a, b;
	a.LPUSH("apple"); a.LPUSH_End("pear");
	Check("LPUSH / LGET", a.LGET("apple") != nullptr);
	Check("LGET_Reverse", a.LGET_Reverse("pear") != nullptr);
	a.LDEL("apple"); Check("LDEL", a.LGET("apple") == nullptr);
	RoundTrip(a, b, "dlist.bin");
	Check("Save / Load", b.LGET("pear") != nullptr && b.LGET("apple") == nullptr);
}

void TestQueue() {
	Queue a, b;
	a.QPUSH("first"); a.QPUSH("second"); a.QPUSH("third");
	Check("QPUSH / Front", "first", a.Front());
	a.QPOP(); Check("QPOP", "second", a.Front());
	RoundTrip(a, b, "queue.bin");
	Check("Save / Load", "second", b.Front());
	b.QPOP(); Check("Restored FIFO order", "third", b.Front());
}

void TestStack() {
	Stack a, b;
	a.SPUSH("first"); a.SPUSH("second"); a.SPUSH("third");
	Check("SPUSH / Top", "third", a.Top());
	a.SPOP(); Check("SPOP", "second", a.Top());
	RoundTrip(a, b, "stack.bin");
	Check("Save / Load", "second", b.Top());
	b.SPOP(); Check("Restored LIFO order", "first", b.Top());
}

void TestHash(Probe method, const string& name) {
	HashTable a(5, method), b;
	a.HPUSH("apple", 10); a.HPUSH("pear", 20);
	Check("HPUSH / Get", "10", to_string(a.Get("apple")));
	a.HPUSH("apple", 30); Check("Update", "30", to_string(a.Get("apple")));
	Check("HDEL", a.HDEL("pear") && a.HGET("pear") == -1);
	RoundTrip(a, b, name);
	Check("Save / Load", b.Get("apple") == 30 && b.HGET("pear") == -1);
}

void TestHashTable() {
	cout << "Linear probing" << endl;
	TestHash(Probe::Linear, "hash_linear.bin");
	cout << "Double hashing" << endl;
	TestHash(Probe::Double, "hash_double.bin");
}

void TestAVL() {
	AVLTree a, b;
	a.TINSERT(3); a.TINSERT(2); a.TINSERT(1);
	Check("TINSERT / TGET", a.TGET(1) != nullptr && a.TGET(3) != nullptr);
	ANode* node = a.TGET(2);
	Check("Rotation", node && node->left && node->right && node->left->key == 1 && node->right->key == 3);
	a.TDEL(1); Check("TDEL", a.TGET(1) == nullptr);
	RoundTrip(a, b, "avl.bin");
	Check("Save / Load", b.TGET(2) != nullptr && b.TGET(3) != nullptr && b.TGET(1) == nullptr);
}

void Run(const string& name, void (*test)()) {
	cout << "\n========== " << name << " ==========\n";
	try { test(); }
	catch (const exception& e) {
		failed++;
		cout << "[FAIL] " << e.what() << endl;
	}
}

int main() {
	Run("ARRAY", TestArray);
	Run("FLIST", TestFlist);
	Run("DLIST", TestDlist);
	Run("QUEUE", TestQueue);
	Run("STACK", TestStack);
	Run("HASH TABLE", TestHashTable);
	Run("AVL TREE", TestAVL);
	cout << "\n========== SUMMARY ==========\n";
	cout << "Total: " << passed + failed << "\nPassed: " << passed << "\nFailed: " << failed << endl;
	return failed ? 1 : 0;
}
