#include<iostream>
using namespace std;

class SLL {
private:
	class Node {
	public:
		string type;
		Node* next;
		int id;

		Node()
		{
			type = "";
			next = nullptr;
		}

		Node(const string& type, int id)
		{
			this->type = type;
			next = nullptr;
			this->id = id;
		}
	};

	Node* head;
	Node* tail;

	bool checkID(int i)
	{
		Node* temp = head;
		while (temp != NULL)
		{
			if (temp->id == i)
			{
				return true;
			}
			temp = temp->next;
		}

		return false;
	}

public:
	SLL() :head(nullptr), tail(nullptr) {}

	void insertAtStart(string t, int i)
	{
		if (checkID(i))
		{
			cout << "Duplicate ID not Allowed" << endl;
			return;
		}

		Node* temp = new Node(t, i);

		if (head != NULL)
		{
			temp->next = head;
			head = temp;
		}
		else
		{
			head = temp;
			tail = temp;
		}
	}

	void insertAtEnd(string t, int i)
	{
		if (checkID(i))
		{
			cout << "Duplicate ID not Allowed" << endl;
			return;
		}

		Node* temp = new Node(t, i);

		if (head != NULL)
		{
			tail->next = temp;
			tail = temp;

		}
		else
		{
			head = temp;
			tail = temp;
		}
	}

	void display()
	{
		cout << "Train Composition: " << endl;

		if (head == NULL)
		{
			cout << "Train is Empty" << endl;
			return;
		}
		else
		{
			Node* temp = head;
			while (temp != NULL)
			{
				cout << temp->id << "(" << temp->type << ")";
				if (temp->next != NULL)
				{
					cout << "->";
				}
				temp = temp->next;
			}
			cout << "->NULL" << endl;

		}
	}

	void search(int i)
	{
		if (head == NULL)
		{
			cout << "Train is Empty" << endl;
			return;
		}
		else
		{
			Node* temp = head;
			while (temp != NULL)
			{
				if (temp->id == i)
				{
					cout << "Compartment " << i << " is in the Train" << endl;
					return;
				}
				temp = temp->next;
			}
			cout << "Not Found" << endl;
		}
	}

	void countComp()
	{
		int count = 0;
		Node* temp = head;
		while (temp != NULL)
		{
			count++;
			temp = temp->next;
		}

		if (count == 0)
		{
			cout << "Train has 0 Compartments" << endl;
		}
		else
		{
			cout << "Total Compartments: " << count << endl;
		}
	}

	void detach(int target_id)
	{
		if (!checkID(target_id))
		{
			cout << "ID not Found" << endl;
			return;
		}

		if (head->id == target_id)
		{
			Node* temp2 = head;
			head = head->next;
			delete temp2;
			cout << target_id << " compartment Detached Successfully" << endl;
			return;
		}

		Node* temp = head;
		while (temp->next != NULL)
		{
			temp = temp->next;
		}

		Node* temp2 = temp->next;
		temp->next = temp->next->next;
		delete temp2;
		cout << target_id << " compartment Detached Successfully" << endl;
	}

	void insertAfter(int target, int new_id, const string& t)
	{
		Node* temp = head;

		while (temp != NULL && temp->id != target)
		{
			temp = temp->next;
		}

		if (temp == NULL)
		{
			cout << "ID not found" << endl;
			return;
		}

		Node* newNode = new Node(t, new_id);
		newNode->next = temp->next;
		temp->next = newNode;
	}

	void swapComp(int id1, int id2)
	{
		if (!checkID(id1) || !checkID(id2))
		{
			cout << "One or both IDs not found" << endl;
			return;
		}

		Node* node1 = head;
		while (node1 != NULL && node1->id != id1)
		{
			node1 = node1->next;
		}

		Node* node2 = head;
		while (node2 != NULL && node2->id != id2)
		{
			node2 = node2->next;
		}

		int tempID = node1->id;
		string tempType = node1->type;

		node1->id = node2->id;
		node1->type = node2->type;

		node2->id = tempID;
		node2->type = tempType;

		cout << "Compartments swapped successfully" << endl;

	}

	~SLL()
	{
		Node* temp = head;
		while (temp != NULL)
		{
			Node* temp2 = temp->next;
			delete temp;
			temp = temp2;

		}
		head = tail = NULL;
	}
};

void menu()
{
	cout << endl;
	cout << "=== Thomas & Friends: Train Compartment Manager ===" << endl;
	cout << "1. Attach Compartment at Start(VIP)" << endl;
	cout << "2. Attach Compartment at End(Normal)" << endl;
	cout << "3. Attach Compartment After a Specific Compartment" << endl;
	cout << "4. Detach Compartment" << endl;
	cout << "5. Search Compartment" << endl;
	cout << "6. Display Train" << endl;
	cout << "7. Count Compartments" << endl;
	cout << "8. Swap Two Compartments" << endl;
	cout << "0. Exit" << endl;
	cout << "Enter your choice: ";
}

int main()
{
	SLL SLL1;
	int choice = -1;

	while (choice != 0)
	{
		do
		{
			menu();
			cin >> choice;

			if (cin.fail())
			{
				cout << "ERROR:Try again" << endl;
				cin.ignore(10000, '\n');
				cin.clear();
			}
			if (choice < 0 || choice>8)
			{
				cout << "ERROR:Try again" << endl;
			}
		} while (cin.fail() || (choice < 0 || choice>8));

		switch (choice)
		{
		case 1:
		{
			int comp_id;
			do
			{
				cout << "Enter Compartment ID: ";
				cin >> comp_id;

				if (cin.fail())
				{
					cout << "ERROR:Try again" << endl;
					cin.ignore(10000, '\n');
					cin.clear();
				}
				if (comp_id < 0)
				{
					cout << "ERROR: ID must be greater than 0" << endl;
				}
			} while (cin.fail() || (comp_id < 0));

			string comp_t;

			cout << "Enter Cargo Type (Passengers, Coal, Mail, Toys): ";
			cin >> comp_t;

			SLL1.insertAtStart(comp_t, comp_id);
			cout << "Compartment " << comp_id << " (" << comp_t << ") attached at start" << endl;

			break;
		}

		case 2:
		{
			int comp_id;
			do
			{
				cout << "Enter Compartment ID: ";
				cin >> comp_id;

				if (cin.fail())
				{
					cout << "ERROR:Try again" << endl;
					cin.ignore(10000, '\n');
					cin.clear();
				}
				if (comp_id < 0)
				{
					cout << "ERROR: ID must be greater than 0" << endl;
				}
			} while (cin.fail() || (comp_id < 0));

			string comp_t;

			cout << "Enter Cargo Type (Passengers, Coal, Mail, Toys): ";
			cin >> comp_t;

			SLL1.insertAtEnd(comp_t, comp_id);
			cout << "Compartment " << comp_id << " (" << comp_t << ") attached at end" << endl;

			break;
		}

		case 3:
		{
			int comp_id;
			do
			{
				cout << "Enter Target Compartment ID: ";
				cin >> comp_id;

				if (cin.fail())
				{
					cout << "ERROR:Try again" << endl;
					cin.ignore(10000, '\n');
					cin.clear();
				}
				if (comp_id < 0)
				{
					cout << "ERROR: ID must be greater than 0" << endl;
				}
			} while (cin.fail() || (comp_id < 0));

			int new_id;
			do
			{
				cout << "Enter New Compartment ID: ";
				cin >> new_id;

				if (cin.fail())
				{
					cout << "ERROR:Try again" << endl;
					cin.ignore(10000, '\n');
					cin.clear();
				}
				if (comp_id < 0)
				{
					cout << "ERROR: ID must be greater than 0" << endl;
				}
			} while (cin.fail() || (new_id < 0));


			if (comp_id == new_id)
			{
				cout << "Target compartment " << comp_id << " not found" << endl;
				break;
			}

			string comp_t;

			cout << "Enter Cargo Type (Passengers, Coal, Mail, Toys): ";
			cin >> comp_t;

			SLL1.insertAfter(comp_id, new_id, comp_t);
			cout << "Compartment " << new_id << " (" << comp_t << ") attached after " << comp_id << endl;

			break;
		}

		case 4:
		{
			int comp_id;
			do
			{
				cout << "Enter Compartment ID to Detach: ";
				cin >> comp_id;

				if (cin.fail())
				{
					cout << "ERROR:Try again" << endl;
					cin.ignore(10000, '\n');
					cin.clear();
				}
				if (comp_id < 0)
				{
					cout << "ERROR: ID must be greater than 0" << endl;
				}
			} while (cin.fail() || (comp_id < 0));

			SLL1.detach(comp_id);
			break;
		}

		case 5:
		{
			int comp_id;
			do
			{
				cout << "Enter Compartment ID to search: ";
				cin >> comp_id;

				if (cin.fail())
				{
					cout << "ERROR:Try again" << endl;
					cin.ignore(10000, '\n');
					cin.clear();
				}
				if (comp_id < 0)
				{
					cout << "ERROR: ID must be greater than 0" << endl;
				}
			} while (cin.fail() || (comp_id < 0));

			SLL1.search(comp_id);
			break;
		}

		case 6:
		{
			SLL1.display();
			break;
		}

		case 7:
		{
			SLL1.countComp();
			break;
		}

		case 8:
		{
			int id1;
			int id2;

			do
			{
				cout << "Enter First Compartment ID: ";
				cin >> id1;

				if (cin.fail())
				{
					cout << "ERROR:Try again" << endl;
					cin.ignore(10000, '\n');
					cin.clear();
				}
				if (id1 < 0)
				{
					cout << "ERROR: ID must be greater than 0" << endl;
				}
			} while (cin.fail() || (id1 < 0));

			do
			{
				cout << "Enter Second Compartment ID: ";
				cin >> id2;

				if (cin.fail())
				{
					cout << "ERROR:Try again" << endl;
					cin.ignore(10000, '\n');
					cin.clear();
				}
				if (id2 < 0)
				{
					cout << "ERROR: ID must be greater than 0" << endl;
				}
			} while (cin.fail() || (id2 < 0));

			SLL1.swapComp(id1, id2);
			cout << "Compartments " << id2 << " and " << id1 << " Swapped" << endl;

			break;
		}

		case 0:
		{
			cout << "Program Terminated successfully" << endl;
			return 0;
		}

		default:
			break;
		}
	}

	return 0;
}
