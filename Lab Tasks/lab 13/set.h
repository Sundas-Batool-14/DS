#pragma once
#include <iostream>

template<typename T>
class set {
private:
	template <typename U>
	struct node {
		U val;
		node<U>* left, * right, * parent;
		bool is_H;
		node(node<T>* p = nullptr, node<T>* l = nullptr, node<T>* r = nullptr) {
			parent = p;
			left = l;
			right = r;
			is_H = false;
		}
	};
	node<T>* head;
	int n;
	void clear_r(node<T>* ptr) {
		if (ptr != head) {
			clear_r(ptr->left);
			clear_r(ptr->right);
			delete ptr;
		}
	}
public:
	class iterator
	{
	private:
		node<T>* ptr;
		friend class set;
		
	public:
		T& operator*() const
		{
			return ptr->val;
		}
		/*T* operator->()const
		{
			return &ptr->val;
		}*/
		iterator& operator++()
		{
			if (!ptr->right->is_H) {
				ptr = ptr->right;
				while (!ptr->left->is_H) {
					ptr = ptr->left;
				}
				return *this;
			}
			else {
				while (ptr->parent->val < ptr->val && ptr->parent->is_H) {
					ptr = ptr->parent;
				}
				ptr = ptr->parent;
				return *this;
			}

		}
		iterator operator++(int)
		{
			node<T>* temp = *this;
			++(*this);
			return temp;
		}
		bool operator==(const iterator& rhs) const
		{
			return ptr == rhs.ptr;
		}
		bool operator!=(const iterator& rhs) const
		{
			return ptr != rhs.ptr;
		}
	};
	class reverse_iterator
	{
	private:
		node<T> *r_ptr;
		friend class set;

	public:
		T& operator*() const
		{
			return r_ptr->val;
		}
		/*T* operator->()const
		{
			return &ptr->val;
		}*/
		
		bool operator==(const iterator& rhs) const
		{
			return r_ptr == rhs.r_ptr;
		}
		bool operator!=(const iterator& rhs) const
		{
			return r_ptr != rhs.r_ptr;
		}
	};
	iterator next(iterator pos){
		return ++pos;
	}
	iterator begin()const
	{
		iterator it;
		it.ptr = head->left;
		return it;
	}
	iterator end() const
	{
		iterator it;
		it.ptr = head;
		return it;
	}
	iterator rbegin()const
	{
		iterator it;
		it.ptr = head->right;
		return it;
	}
	iterator rend() const
	{
		iterator it;
		it.ptr = head;
		return it;
	}
	iterator erase(iterator pos) {
		node <T> *temp;
		temp = pos.ptr;
		auto it = next(pos);
		if (pos.ptr->left == head && pos.ptr->right == head) {
			if (temp->parent->left == temp)
				temp->parent->left = head;
			else
				temp->parent->right = head;
			delete temp;
			--n;
		}
		else if (head->parent == temp) {
			if (temp->right != it.ptr) {
				it.ptr->parent->left = head;
				it.ptr->right = temp->right;
			}
			temp->parent->parent = it.ptr;
			it.ptr->parent = head;
			it.ptr->left = temp->left;
			delete temp;
			--n;
		}
		else if (temp->left != head && temp->right != head) {
			if (it.ptr->right != head) {
				it.ptr->right->parent = it.ptr->parent;
				it.ptr->parent->left = it.ptr->right;
			}
			temp->parent->left = temp->right->parent = temp->left->parent = it.ptr;
			it.ptr->parent = temp->parent;
			it.ptr->right = temp->right;
			it.ptr->left = temp->left;
			delete temp;
			--n;
		}
		return it;
	}

	set() {
		head = new node<T>;
		head->parent = head->left = head->right = head;
		head->is_H = true;
		n = 0;
	}
	~set() {
		clear();
		delete head;
	}
	void insert(const T& v) {
		node<T>* temp;
		temp = new node<T>;
		temp->val = v;
		temp->left = temp->right = head;
		if (head->parent == head) {
			head->parent = temp;
			temp->parent = head;
			head->right = head->left = temp;
			++n;
		}
		else {
			node<T>* ptr;
			ptr = head->parent;
			while (true) {
				if (temp->val > ptr->val) {
					if (ptr->right == head) {
						ptr->right = temp;
						temp->parent = ptr;
						if (temp->val > head->right->val)
							head->right = temp;
						++n;
						return;
					}
					else {
						ptr = ptr->right;
					}
				}
				else {
					if (ptr->left == head) {
						ptr->left = temp;
						temp->parent = ptr;
						if (temp->val < head->left->val)
							head->left = temp;
						++n;
						break;
					}
					else {
						ptr = ptr->left;
					}
				}
			}
		}

	}
	bool contains(const T& val) {
		node<T>* ptr;
		ptr = head->parent;
		while (ptr != head) {
			if (val == ptr->val)
				return true;
			else if (val > ptr->val)
				ptr = ptr->right;
			else
				ptr = ptr->left;
		}
		return false;
	}
	bool empty()const {
		return (head->parent == head);
			
	}
	int size()const
	{
		return n;
	}
	iterator find(T& val) {
		node<T>* ptr;
		iterator it;
		ptr = head->parent;
		while (ptr != head) {
			if (val == ptr->val) {
				it->ptr = ptr;
				return it;
			}
			else if (val > ptr->val)
				ptr = ptr->right;
			else
				ptr = ptr->left;
		}
		it->ptr = head;
		return it;
	}
	void clear() {
		if (!empty()) {
			clear_r(head->parent);
			head->left = head->parent = head->left = head;
		}
		n = 0;
	}
};