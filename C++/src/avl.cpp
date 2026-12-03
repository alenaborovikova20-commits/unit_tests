#include "../headers/avl.h"
#include <algorithm>

int AVLTree::getHeight(ANode* node) {
	if (!node) return 0;
	return node->height;
}

int AVLTree::getBalance(ANode* node) {
	if (!node) return 0;
	return getHeight(node->left) - getHeight(node->right);
}

void AVLTree::updateHeight(ANode* node) {if (node) {node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));}}

ANode* AVLTree::rotateRight(ANode* y) {
	ANode* x = y->left;
	ANode* T2 = x->right;
	x->right = y;
	y->left = T2;
	updateHeight(y);
	updateHeight(x);
	return x;
}

ANode* AVLTree::rotateLeft(ANode* x) {
	ANode* y = x->right;
	ANode* T2 = y->left;
	y->left = x;
	x->right = T2;
	updateHeight(x);
	updateHeight(y);
	return y;
}

ANode* AVLTree::balance(ANode* node) {
	if (!node) return node;
	updateHeight(node);
	int balanceFactor = getBalance(node);
	if (balanceFactor > 1 && getBalance(node->left) >= 0) return rotateRight(node);
	if (balanceFactor < -1 && getBalance(node->right) <= 0) return rotateLeft(node);
	if (balanceFactor > 1 && getBalance(node->left) < 0) {
		node->left = rotateLeft(node->left);
		return rotateRight(node);}
	if (balanceFactor < -1 && getBalance(node->right) > 0) {
		node->right = rotateRight(node->right);
		return rotateLeft(node);}
	return node;
}


ANode* AVLTree::insert(ANode* node, int key) {
	if (!node) return new ANode{key, nullptr, nullptr, 1};
	if (key < node->key)
		node->left = insert(node->left, key);
	else if (key > node->key)
		node->right = insert(node->right, key);
	else
		return node;
	return balance(node);
}

ANode* AVLTree::findMin(ANode* node) {
	while (node && node->left) node = node->left;
	return node;
}

ANode* AVLTree::remove(ANode* node, int key) {
	if (!node) return nullptr;
	if (key < node->key)
		node->left = remove(node->left, key);
	else if (key > node->key)
		node->right = remove(node->right, key);
	else {
		if (!node->left || !node->right) {
			ANode* child = node->left ? node->left : node->right;
			delete node;
			return child;
		} else {
			ANode* successor = findMin(node->right);
			node->key = successor->key;
			node->right = remove(node->right, successor->key);
		}
	}
	return balance(node);
}

ANode* AVLTree::search(ANode* node, int key) {
	if (!node || node->key == key) return node;
	if (key < node->key) return search(node->left, key);
	return search(node->right, key);
}



void AVLTree::PrintNode(ANode* n) {
	if (!n) return;
	cout << n->key << " ";
	PrintNode(n->left);
	PrintNode(n->right);
}


void AVLTree::CleanNode(ANode*& node) {
	if (!node) return;
	CleanNode(node->left);
	CleanNode(node->right);
	delete node;
	node = nullptr;
}


int AVLTree::CountNodes(ANode* node) {
	if (!node) return 0;
	return 1 + CountNodes(node->left) + CountNodes(node->right);
}

void AVLTree::WritePreorder(ANode* node, ostream& out) {
	if (!node) return;
	WriteBinary(out, node->key);			 
	WritePreorder(node->left, out);
	WritePreorder(node->right, out);
}


AVLTree::~AVLTree() { Clear(); }
void AVLTree::Clear() { CleanNode(root); }
void AVLTree::TINSERT(int key) { root = insert(root, key); }
void AVLTree::TDEL(int key) { root = remove(root, key); }
ANode* AVLTree::TGET(int key) const { return search(root, key); }
void AVLTree::PRINT() const { PrintNode(root); cout << endl; }
void AVLTree::Save(ostream& out) const {
	WriteBinary(out, CountNodes(root));
	WritePreorder(root, out);
}
void AVLTree::Load(istream& in) {
	AVLTree tmp;
	int n = ReadCount(in);
	for (int i = 0; i < n; i++) tmp.TINSERT(ReadBinary<int>(in));
	std::swap(root, tmp.root);
}
