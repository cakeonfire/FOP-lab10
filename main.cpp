#include <iostream>

#include "list.h"
#include "bilist.h"
#include "conv.h"

using namespace std;


namespace task_1 {
	void run_menu(void);
	void print_menu(void);
	void option_add(ListNode** head, ListNode** tail);
	void option_remove(ListNode** head, ListNode** tail);
	void option_edit(ListNode* head, ListNode* tail);
	void show_list(ListNode* head);
	void option_show_list(ListNode* head);
	int index_dialog(int* index, ListNode* head);
	void pause(void);

	int index_dialog(int* index, ListNode* head) {
		const int buf_size = 256;
		char buffer[buf_size];
		int item_conv_status = 0;  // 0 - success, 1 - conversion failed, 2 - index out of bounds
		int item;

		show_list(head);

		cout << "Enter item's number: ";
		cin.getline(buffer, buf_size);
		item_conv_status = to_int(&item, buffer, buf_size);
		item--;  // convert to index

		if (item_conv_status == 0 && item < 0 || item > list_len(head) - 1) {
			item_conv_status = 2;
		}

		*index = item;
		return item_conv_status;
	}

	void option_add(ListNode** head, ListNode** tail) {
		string input;

		cout << "Enter value: ";
		getline(cin, input);

		append_node(head, tail, input);
	}

	void option_remove(ListNode** head, ListNode** tail) {
		int index, index_status;

		index_status = index_dialog(&index, *head);
		if (index_status != 0) {
			cout << "Invalid item number!\n";
			cout << "Aborting operation...\n";
			return;
		}

		pop_node(head, tail, index);
	}

	void option_edit(ListNode* head, ListNode* tail) {
		int index, index_status;
		ListNode* mod_node;
		int node_access_status = 0;
		string input;

		index_status = index_dialog(&index, head);
		if (index_status != 0) {
			cout << "Invalid item number!\n";
			cout << "Aborting operation...\n";
			return;
		}

		cout << "Enter new value: ";
		getline(cin, input);

		node_access_status = get_node(&mod_node, head, index);
		mod_node->data = input;
	}

	void show_list(ListNode* head) {
		ListNode* node_ptr = head;

		int i = 0;
		while (node_ptr != nullptr) {
			cout << i+1 << ". " << node_ptr->data << "\n";
			node_ptr = node_ptr->next;
			i++;
		}
	}

	void option_show_list(ListNode* head) {
		show_list(head);
	}

	void pause(void) {
		string dummy;
		getline(cin, dummy);
	}

	void print_menu(void) {
		cout << "1 - add new\n";
		cout << "2 - remove\n";
		cout << "3 - edit\n";
		cout << "4 - show list\n";
		cout << "9 - exit\n";
	}

	void run_menu(void) {
		ListNode* head = nullptr;
		ListNode* tail = nullptr;
		bool running = true;

		int option, opt_conv_status;
		const int buf_size = 256;
		char buffer[buf_size];

		while (running) {
			system("cls");
			print_menu();

			cout << "\nEnter option: ";
			cin.getline(buffer, buf_size);
			opt_conv_status = to_int(&option, buffer, buf_size);

			if (opt_conv_status == 1) {
				cout << "Invalid option!\n";
				cout << ". . .";  pause();
				continue;
			}

			switch (option) {
			case 1:
				option_add(&head, &tail);
				break;
			case 2:
				option_remove(&head, &tail);
				break;
			case 3:
				option_edit(head, tail);
				break;
			case 4:
				option_show_list(head);
				break;
			case 9:
				cout << "exiting...\n";
				running = false;
				break;
			default:
				cout << "Invalid option!\n";
				break;
			}

			if (!running) break;
			cout << ". . ."; pause();
		}

		delete_list(&head, &tail);
	}

	void main_t1(void) {
		run_menu();
	}
}


int main(void) {
	// Tasks 1-3 (one-directional list)
	//task_1::main_t1();

	// Tasks 1-3 (bidirectional list) in bilist.cpp

	BiListNode* head = nullptr;
	BiListNode* tail = nullptr;

	append_binode(&head, &tail, "Hello");
	insert_binode(&head, &tail, 0, ">>>");
	insert_binode(&head, &tail, 0, "xx_remove_xx");
	append_binode(&head, &tail, "!");
	insert_binode(&head, &tail, 3, "World");
	insert_binode(&head, &tail, 100, "<<<");
	pop_binode(&head, &tail, 0);
	print_bilist(head, tail);

	return 0;
}
