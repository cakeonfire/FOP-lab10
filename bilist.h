#ifndef _LAB10_BILIST_
#define _LAB10_BILIST_

#include <string>

struct BiListNode {
	std::string data;
	BiListNode* next = nullptr;
	BiListNode* prev = nullptr;
};

void append_binode(BiListNode** head, BiListNode** tail, std::string data);
void insert_binode(BiListNode** head, BiListNode** tail, int index, std::string data);
int pop_binode(BiListNode** head, BiListNode** tail, int index);
int remove_binode(BiListNode** head, BiListNode** tail, std::string data);
void delete_bilist(BiListNode** head, BiListNode** tail);
int bilist_len(BiListNode* head);
int get_binode(BiListNode** res_node, BiListNode* head, int index);
void print_binode(BiListNode* node);
void print_bilist(BiListNode* head, BiListNode *tail);
void print_bilist_rev(BiListNode* head, BiListNode *tail);

#endif