#ifndef SJTU_PRIORITY_QUEUE_HPP
#define SJTU_PRIORITY_QUEUE_HPP

#include <cstddef>
#include <functional>
#include "exceptions.hpp"

namespace sjtu {

template<typename T, class Compare = std::less<T>>
class priority_queue {
	struct Node {
		T val;
		Node *left;
		Node *right;
		int dist;
		Node(const T &v) : val(v), left(nullptr), right(nullptr), dist(1) {}
	};

	Node *root = nullptr;
	std::size_t n = 0;
	Compare comp;

	static int d(Node *p) { return p ? p->dist : 0; }

	Node *copy(Node *p) {
		if (!p) return nullptr;
		Node *q = new Node(p->val);
		q->left = copy(p->left);
		q->right = copy(p->right);
		q->dist = p->dist;
		return q;
	}

	void erase(Node *p) {
		if (!p) return;
		erase(p->left);
		erase(p->right);
		delete p;
	}

	Node *meld(Node *a, Node *b) {
		if (!a) return b;
		if (!b) return a;
		bool a_less_b;
		try { a_less_b = comp(a->val, b->val); }
		catch (...) { throw runtime_error(); }
		if (a_less_b) {
			Node *nr = meld(b->right, a);
			b->right = nr;
			if (d(b->left) < d(b->right)) { Node *t = b->left; b->left = b->right; b->right = t; }
			b->dist = d(b->right) + 1;
			return b;
		} else {
			Node *nr = meld(a->right, b);
			a->right = nr;
			if (d(a->left) < d(a->right)) { Node *t = a->left; a->left = a->right; a->right = t; }
			a->dist = d(a->right) + 1;
			return a;
		}
	}

public:
	priority_queue() = default;

	priority_queue(const priority_queue &other) : root(copy(other.root)), n(other.n), comp(other.comp) {}

	~priority_queue() { erase(root); }

	priority_queue &operator=(const priority_queue &other) {
		if (this == &other) return *this;
		Node *newRoot = nullptr;
		try { newRoot = copy(other.root); }
		catch (...) { erase(newRoot); throw; }
		erase(root);
		root = newRoot;
		n = other.n;
		comp = other.comp;
		return *this;
	}

	const T & top() const {
		if (!root) throw container_is_empty();
		return root->val;
	}

	void push(const T &e) {
		Node *node = nullptr;
		try { node = new Node(e); }
		catch (...) { throw; }
		try {
			root = meld(root, node);
			n += 1;
		} catch (...) {
			delete node;
			throw;
		}
	}

	void pop() {
		if (!root) throw container_is_empty();
		Node *old = root;
		Node *newRoot = nullptr;
		try { newRoot = meld(root->left, root->right); }
		catch (...) { throw runtime_error(); }
		root = newRoot;
		delete old;
		n -= 1;
	}

	size_t size() const { return n; }

	bool empty() const { return n == 0; }

	void merge(priority_queue &other) {
		if (this == &other || !other.root) return;
		Node *newRoot = nullptr;
		try { newRoot = meld(root, other.root); }
		catch (...) { throw runtime_error(); }
		root = newRoot;
		n += other.n;
		other.root = nullptr;
		other.n = 0;
	}
};

}

#endif
