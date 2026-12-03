#include <chrono>
#include "../headers/array.h"
#include "../headers/flist.h"
#include "../headers/dlist.h"
#include "../headers/queue.h"
#include "../headers/stack.h"
#include "../headers/hash_table.h"
#include "../headers/avl.h"

template<class F> void Measure(const string& name, F operation) {
	const int n = 1000;
	double total = 0;
	for (int r = 0; r < 5; r++) {
		const chrono::steady_clock::time_point start = chrono::steady_clock::now();
		for (int i = 0; i < n; i++) operation(r*n+i);
		chrono::duration<double, nano> elapsed = chrono::steady_clock::now() - start;
		total += elapsed.count();
	}
	cout << name << ": " << total / (5.0*n) << " ns/op\n";
}
int main() {
	Array a; Flist f; Dlist d; Queue q; Stack s; HashTable h, h2(17,Probe::Double); AVLTree t;
	Measure("Array", [&](int i){a.MPUSH(to_string(i));});
	Measure("Flist", [&](int i){f.FPUSH(to_string(i));});
	Measure("Dlist", [&](int i){d.LPUSH(to_string(i));});
	Measure("Queue", [&](int i){q.QPUSH(to_string(i));});
	Measure("Stack", [&](int i){s.SPUSH(to_string(i));});
	Measure("Hash linear", [&](int i){h.HPUSH(to_string(i));});
	Measure("Hash double", [&](int i){h2.HPUSH(to_string(i));});
	Measure("AVL", [&](int i){t.TINSERT(i);});
}
