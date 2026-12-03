#include <gtest/gtest.h>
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

TEST(Lab3, array_test) {
	Array a, b;
	a.MPUSH("a b");
	a.MPUSH_Index(0, "x");
	a.MPUSH_Index(2, "z");
	a.MPUSH_Index(-1, "bad");
	a.MSET(1, "hello world");
	a.MSET(9, "bad");
	EXPECT_EQ(a.MGET(1), "hello world");
	EXPECT_EQ(a.MGET(-1), "");
	a.MDEL(0);
	a.MDEL(99);
	a.PRINT();
	RoundTrip(a,b);
	EXPECT_EQ(b.MLEN(), 2);
	EXPECT_EQ(b.MGET(0), "hello world");
	stringstream bad;
	EXPECT_THROW(b.Load(bad), runtime_error);
}
TEST(Lab3, flist_test) {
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
	EXPECT_TRUE(b.FGET("tail") != nullptr);
	EXPECT_TRUE(b.FGET("b") == nullptr);
	a.FDEL_End();
	a.FDEL_End();
	a.FPUSH("x");
	a.FDEL("x");
}
TEST(Lab3, dlist_test) {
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
	EXPECT_TRUE(b.LGET_Reverse("c") != nullptr);
	EXPECT_TRUE(b.LGET_Reverse("b") == nullptr);
	a.LDEL_End();
	a.LDEL_End();
	a.LPUSH("x");
	a.LDEL("x");
}

TEST(Lab3, queue_test) {
	Queue q, r;
	q.QPOP();
	EXPECT_THROW(q.Front(), runtime_error);

	q.QPUSH("a b");
	q.QPUSH("c");
	q.PRINT();

	RoundTrip(q, r);

	EXPECT_EQ(r.Front(), "a b");
	r.QPOP();
	EXPECT_EQ(r.Front(), "c");
}

TEST(Lab3, stack_test) {
	Stack s, t;
	s.SPOP();
	EXPECT_THROW(s.Top(), runtime_error);

	s.SPUSH("a b");
	s.SPUSH("c");
	s.PRINT();

	RoundTrip(s, t);

	EXPECT_EQ(t.Top(), "c");
	t.SPOP();
	EXPECT_EQ(t.Top(), "a b");
}

TEST(Lab3, hash_test) {
	for (Probe m : {Probe::Linear, Probe::Double}) {
		HashTable a(4,m), b;
		size_t probes=0;
		for (int i=0;i<100;i++)
			a.HPUSH(to_string(i),i,nullptr,&probes);
		for (int i=0;i<100;i++)
			EXPECT_EQ(a.Get(to_string(i)),i);
		a.HPUSH("1",999);
		EXPECT_EQ(a.Get("1"),999);
		EXPECT_TRUE(a.HDEL("2"));
		EXPECT_TRUE(!a.HDEL("2"));
		EXPECT_THROW(a.Get("2"),runtime_error);
		RoundTrip(a,b);
		EXPECT_EQ(b.Get("1"),999);
		EXPECT_EQ(b.HGET("2"),-1);
		HashTable fixed(5,m,false);
		for(int i=0;i<5;i++)
			fixed.HPUSH(to_string(i),i);
		EXPECT_THROW(fixed.HPUSH("extra"),runtime_error);
		fixed.HDEL("1");
		fixed.HPUSH("extra",8);
		EXPECT_EQ(fixed.Get("extra"),8);
	}
}
TEST(Lab3, avl_test) {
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
			EXPECT_TRUE(b.TGET(i)!=nullptr);
		a.TDEL(2);
		a.TDEL(0);
		a.TDEL(4);
		a.TDEL(99);
		EXPECT_TRUE(a.TGET(2)==nullptr);
		EXPECT_TRUE(a.TGET(1)!=nullptr);
	}
}
