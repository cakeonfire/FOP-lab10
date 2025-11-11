#ifndef _LAB10_LIST_
#define _LAB10_LIST_

#include <string>

struct ListNode {
	std::string data;
	ListNode* next = nullptr;
};

// might consider adding keys for easier accessing (although indexes serve the same function and are automatic)

void append_node(ListNode** head, ListNode** tail, std::string data);
void insert_node(ListNode** head, ListNode** tail, int index, std::string data);
int pop_node(ListNode** head, ListNode** tail, int index);
int remove_node(ListNode** head, ListNode** tail, std::string data);
void delete_list(ListNode** head, ListNode** tail);
int list_len(ListNode* head);
//ListNode* find_node(ListNode* head, std::string data);
int get_node(ListNode** res_node, ListNode* head, int index);
void print_node(ListNode* node);
void print_list(ListNode* head);

#endif