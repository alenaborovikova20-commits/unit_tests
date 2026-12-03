#pragma once
#include "serialization.h"
struct ANode {
	int key;
	ANode* left = nullptr;
	ANode* right = nullptr;
	int height = 1;};
class AVLTree {
	private:
	ANode* root = nullptr;
	static int getHeight(ANode* node);
	static int getBalance(ANode* node);
	static void updateHeight(ANode* node);
	static ANode* rotateRight(ANode* node);
	static ANode* rotateLeft(ANode* node);
	static ANode* balance(ANode* node);
	static ANode* insert(ANode* node, int key);
	static ANode* findMin(ANode* node);
	static ANode* remove(ANode* node, int key);
	static ANode* search(ANode* node, int key);
	static void PrintNode(ANode* node);
	static void CleanNode(ANode*& node);
	static int CountNodes(ANode* node);
	static void WritePreorder(ANode* node, ostream& out);
	AVLTree(const AVLTree&);
	AVLTree& operator=(const AVLTree&);

	public:
	AVLTree() {}
	void Clear();
	void TINSERT(int key);
	void TDEL(int key);
	ANode* TGET(int key) const;
	void PRINT() const;
	void Save(ostream& out) const;
	void Load(istream& in);
	~AVLTree();
};
