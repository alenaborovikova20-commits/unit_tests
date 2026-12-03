#define BOOST_TEST_MODULE Lab3
#include <boost/test/included/unit_test.hpp>
#include <sstream>
#include "../headers/array.h"
#include "../headers/flist.h"
#include "../headers/dlist.h"
#include "../headers/queue.h"
#include "../headers/stack.h"
#include "../headers/hash_table.h"
#include "../headers/avl.h"

template<class T> void RoundTrip(T& a, T& b) {
	stringstream stream;
	a.Save(stream);
	b.Load(stream);
}
BOOST_AUTO_TEST_CASE(array_test) {
	Array a, b;
	a.MPUSH("a b");
	a.MPUSH_Index(0, "x");
	a.MPUSH_Index(2, "z");
	a.MPUSH_Index(-1, "bad");
	a.MSET(1, "hello world");
	a.MSET(9, "bad");
	BOOST_CHECK_EQUAL(a.MGET(1), "hello world");
	BOOST_CHECK_EQUAL(a.MGET(-1), "");
	a.MDEL(0);
	a.MDEL(99);
	a.PRINT();
	RoundTrip(a,b);
	BOOST_CHECK_EQUAL(b.MLEN(), 2);
	BOOST_CHECK_EQUAL(b.MGET(0), "hello world");
	stringstream bad;
	BOOST_CHECK_THROW(b.Load(bad), runtime_error);
}
BOOST_AUTO_TEST_CASE(flist_test) {
	Flist a,b;
	a.FDEL_Head();
	a.FDEL_End();
	a.FDEL("x");
	a.FPUSH_End("b");
	a.FPUSH("a");
	a.FPUSH_After(a.FGET("b"), "c");
	a.FPUSH_Before(a.FGET("a"), "first");
	a.FPUSH_Before(a.FGET("c"), "mid");
	a.FDEL_Before(a.FGET("a"));
	a.FDEL_Before(a.FGET("c"));
	a.FDEL_After(a.FGET("b"));
	a.FDEL("b");
	a.FPUSH_After(nullptr,"x");
	a.FPUSH_Before(nullptr,"x");
	a.FDEL_After(nullptr);
	a.FDEL_Before(nullptr);
	a.FPUSH_End("tail");
	a.PRINT();
	RoundTrip(a,b);
	BOOST_CHECK(b.FGET("tail") != nullptr);
	BOOST_CHECK(b.FGET("b") == nullptr);
	a.FDEL_End();
	a.FDEL_End();
	a.FPUSH("x");
	a.FDEL("x");
}
BOOST_AUTO_TEST_CASE(dlist_test) {
	Dlist a,b;
	a.LDEL_Head();
	a.LDEL_End();
	a.LDEL("x");
	a.PRINT_Reverse();
	a.LPUSH_End("b");
	a.LPUSH("a");
	a.LPUSH_After(a.LGET("b"),"c");
	a.LPUSH_After(a.LGET("a"),"mid");
	a.LPUSH_Before(a.LGET("a"),"first");
	a.LPUSH_Before(a.LGET("c"),"last");
	a.LDEL_Before(a.LGET("a"));
	a.LDEL_Before(a.LGET("c"));
	a.LDEL_After(a.LGET("a"));
	a.LDEL("b");
	a.LPUSH_After(nullptr,"x");
	a.LPUSH_Before(nullptr,"x");
	a.LDEL_After(nullptr);
	a.LDEL_Before(nullptr);
	a.PRINT();
	a.PRINT_Reverse();
	RoundTrip(a,b);
	BOOST_CHECK(b.LGET_Reverse("c") != nullptr);
	BOOST_CHECK(b.LGET_Reverse("b") == nullptr);
	a.LDEL_End();
	a.LDEL_End();
	a.LPUSH("x");
	a.LDEL("x");
}

BOOST_AUTO_TEST_CASE(queue_test) {
	Queue q, r;
	q.QPOP();
	BOOST_CHECK_THROW(q.Front(), runtime_error);

	q.QPUSH("a b");
	q.QPUSH("c");
	q.PRINT();

	RoundTrip(q, r);

	BOOST_CHECK_EQUAL(r.Front(), "a b");
	r.QPOP();
	BOOST_CHECK_EQUAL(r.Front(), "c");
}

BOOST_AUTO_TEST_CASE(stack_test) {
	Stack s, t;
	s.SPOP();
	BOOST_CHECK_THROW(s.Top(), runtime_error);

	s.SPUSH("a b");
	s.SPUSH("c");
	s.PRINT();

	RoundTrip(s, t);

	BOOST_CHECK_EQUAL(t.Top(), "c");
	t.SPOP();
	BOOST_CHECK_EQUAL(t.Top(), "a b");
}

BOOST_AUTO_TEST_CASE(hash_test) {
	for (Probe m : {Probe::Linear, Probe::Double}) {
		HashTable a(4,m), b;
		size_t probes=0;
		for (int i=0;i<100;i++)
			a.HPUSH(to_string(i),i,nullptr,&probes);
		for (int i=0;i<100;i++)
			BOOST_CHECK_EQUAL(a.Get(to_string(i)),i);
		a.HPUSH("1",999);
		BOOST_CHECK_EQUAL(a.Get("1"),999);
		BOOST_CHECK(a.HDEL("2"));
		BOOST_CHECK(!a.HDEL("2"));
		BOOST_CHECK_THROW(a.Get("2"),runtime_error);
		RoundTrip(a,b);
		BOOST_CHECK_EQUAL(b.Get("1"),999);
		BOOST_CHECK_EQUAL(b.HGET("2"),-1);
		HashTable fixed(5,m,false);
		for(int i=0;i<5;i++)
			fixed.HPUSH(to_string(i),i);
		BOOST_CHECK_THROW(fixed.HPUSH("extra"),runtime_error);
		fixed.HDEL("1");
		fixed.HPUSH("extra",8);
		BOOST_CHECK_EQUAL(fixed.Get("extra"),8);
	}
}
BOOST_AUTO_TEST_CASE(avl_test) {
	for (int mode=0;mode<4;mode++) {
		AVLTree a,b;
		int keys[4][3]={{3,2,1},{1,2,3},{3,1,2},{1,3,2}};
		for(int k:keys[mode])
			a.TINSERT(k);
		a.TINSERT(2);
		a.TINSERT(4);
		a.TINSERT(0);
		a.PRINT();
		RoundTrip(a,b);
		for(int i=0;i<5;i++)
			BOOST_CHECK(b.TGET(i)!=nullptr);
		a.TDEL(2);
		a.TDEL(0);
		a.TDEL(4);
		a.TDEL(99);
		BOOST_CHECK(a.TGET(2)==nullptr);
		BOOST_CHECK(a.TGET(1)!=nullptr);
	}
}
