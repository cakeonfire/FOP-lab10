#include <iostream>

#include "bilist.h"

using namespace std;


void append_binode(BiListNode** head, BiListNode** tail, std::string data) {
	BiListNode* new_node = new BiListNode;
	new_node->data = data;

	if (*head == nullptr) {  // no elements
		*head = new_node;
	}
	else {
		new_node->prev = *tail;
		(*tail)->next = new_node;
	}

	*tail = new_node;
}


void insert_binode(BiListNode** head, BiListNode** tail, int index, string data) {  // effectively append
	BiListNode* new_node = new BiListNode;
	BiListNode* node_ptr = *head;
	new_node->data = data;

	if (*head == nullptr) {  // no elements yet
		*head = new_node;
		*tail = new_node;
		return;
	}

	if (index == 0) {
		new_node->next = *head;
		(*head)->prev = new_node;
		*head = new_node;
		return;
	}

	int i = 0;
	bool found_node = false;
	while (node_ptr->next != nullptr) {  // locates last element
		if (i == index - 1 && node_ptr->next != nullptr) {
			found_node = true;
			break;
		}
		node_ptr = node_ptr->next;
		i++;
	}

	if (!found_node) {  // insert at the end
		node_ptr->next = new_node;
		new_node->prev = node_ptr;
		*tail = new_node;
		return;
	}

	// insert in mid
	new_node->next = node_ptr->next;
	new_node->prev = node_ptr;
	node_ptr->next->prev = new_node;
	node_ptr->next = new_node;
}


int pop_binode(BiListNode** head, BiListNode** tail, int index) {
	BiListNode* del_node;
	int status = 0;  // 0 - success, 1 - fail

	if (*head == nullptr) {  // no elements
		status = 1;  // can't remove any elements as there's none
		return status;
	}

	if (index == 0) {
		del_node = *head;

		if ((*head)->next == nullptr) {  // one element long
			*head = nullptr;
			*tail = nullptr;
		}
		else {
			*head = (*head)->next;
			(*head)->prev = nullptr;
		}
		delete del_node;
		return status;
	}

	// index != 0 and more than 1 element in list
	BiListNode* node_ptr = *head;
	bool found_node = false;
	int i = 0;
	while (node_ptr->next != nullptr) {
		if (i == index - 1 && node_ptr->next != nullptr) {
			found_node = true;
			break;
		}
		node_ptr = node_ptr->next;
		i++;
	}

	if (!found_node) {  // index out of bounds, nothing to del
		status = 1;
		return status;
	}

	// found node to remove
	del_node = node_ptr->next;

	if (node_ptr->next->next == nullptr) {  // remove last
		node_ptr->next = nullptr;
		*tail = node_ptr;
	}
	else {  // remove in mid
		node_ptr->next = node_ptr->next->next;
		del_node->next->prev = node_ptr;
	}
	delete del_node;
	return status;
}


int remove_binode(BiListNode** head, BiListNode** tail, string data) {
	int status = 0;  // 0 - success, 1 - fail
	BiListNode* del_node, * node_ptr;

	if (*head == nullptr) {  // empty
		status = -1;
		return status;  // nothing to remove
	}

	if ((*head)->data == data) {  // remove first
		del_node = *head;
		if ((*head)->next == nullptr) {  // 1-element long
			*head = nullptr;
			*tail = nullptr;
		}
		else {
			*head = (*head)->next;
			(*head)->prev = nullptr;
		}
		delete del_node;
		return status;
	}

	bool found_node = false;
	node_ptr = *head;
	while (node_ptr->next->next != nullptr) {  // locates one node before last
		if (node_ptr->next->data == data) {
			found_node = true;
			break;
		}
		node_ptr = node_ptr->next;
	}

	// check for last (which is not included in the loop)
	if (!found_node) {
		if (node_ptr->next->data == data) {  // remove last
			del_node = node_ptr->next;
			node_ptr->next = nullptr;
			*tail = node_ptr;
			delete del_node;
		}
		else {  // no element with this data found (not even last)
			status = 1;
		}
		return status;
	}

	// remove in mid
	del_node = node_ptr->next;
	node_ptr->next = node_ptr->next->next;
	del_node->next->prev = node_ptr;

	delete del_node;
	return status;
}


void delete_bilist(BiListNode** head, BiListNode** tail) {
	BiListNode* node_ptr = *head;
	BiListNode* del_node;

	while (node_ptr != nullptr) {
		del_node = node_ptr;
		node_ptr = node_ptr->next;
		delete del_node;
	}

	*head = nullptr;
	*tail = nullptr;
}


int bilist_len(BiListNode* head) {
	BiListNode* node_ptr = head;
	int len = 0;

	while (node_ptr != nullptr) {
		node_ptr = node_ptr->next;
		len++;
	}

	return len;
}


int get_binode(BiListNode** res_node, BiListNode* head, int index) {
	int status = 0;

	if (index < 0) {
		status = 1;
		return status;
	}

	bool found_node = false;
	BiListNode* node_ptr = head;
	int i = 0;
	while (node_ptr != nullptr) {
		if (i == index) {
			found_node = true;
			break;
		}
		node_ptr = node_ptr->next;
		i++;
	}

	*res_node = node_ptr;
	if (!found_node) status = 1;
	return status;
}


void print_binode(BiListNode* node) {
	cout << "(" << node->data << ")";
}


void print_bilist(BiListNode* head, BiListNode* tail) {
	BiListNode* node_ptr = head;

	int i = 0;
	while (node_ptr != nullptr) {
		cout << "(" << i << " " << node_ptr->data << ") <-> ";
		node_ptr = node_ptr->next;
		i++;
	}
}


void print_bilist_rev(BiListNode* head, BiListNode* tail) {
	BiListNode* node_ptr = tail;
	int i = 0;
	int len = bilist_len(head);

	while (node_ptr != nullptr) {
		cout << "(" << len-i-1 << " " << node_ptr->data << ") <-> ";
		node_ptr = node_ptr->next;
		i++;
	}
}
