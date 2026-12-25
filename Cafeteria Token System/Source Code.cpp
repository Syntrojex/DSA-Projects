#include <iostream>
#include <string>
using namespace std;

class Queue {
	int* arr;
	int size, front, rear, count;
public:
	Queue(int capacity = 10)
	{
		size = capacity;
		front = 0;
		rear = -1;
		count = 0;
		arr = new int[size];
	}

	~Queue()
	{
		delete[] arr;
	}

	bool isEmpty()
	{
		return count == 0;
	}

	bool isFull()
	{
		return count == size;
	}

	int getSize()
	{
		return count;
	}

	void enqueue(int val)
	{
		if (isFull())
		{
			cout << "Queue is full" << endl;
			return;
		}
		rear = (rear + 1) % size;
		arr[rear] = val;
		count++;
	}

	void dequeue()
	{
		if (isEmpty())
		{
			cout << "Queue is empty" << endl;
			return;
		}
		front = (front + 1) % size;
		count--;
	}

	int peek()
	{
		if (isEmpty())
		{
			return -1;
		}
		return arr[front];
	}

	void display()
	{
		int i = front;
		for (int c = 0; c < count; c++)
		{
			cout << arr[i] << " ";
			i = (i + 1) % size;
		}
		cout << "\n";
	}
};

const int SIZE = 100;

void task1()
{
	Queue q(SIZE);
	string names[SIZE], orders[SIZE];
	int nextToken = 1, choice;
	do
	{
		cout << "\n==== Cafeteria Token Menu ====" << endl;
		cout << "1. Issue New Token" << endl;
		cout << "2. Serve Next Student" << endl;
		cout << "3. Show Next in Line(Peek)" << endl;
		cout << "4. Show Waiting Queue" << endl;
		cout << "5. Count Waiting Students" << endl;
		cout << "6. Exit" << endl;
		cout << "Enter choice: ";
		cin >> choice;

		int t;
		switch (choice)
		{
		case 1:
			if (q.isFull())
			{
				cout << "Queue is ful no tkeons can be isue" << endl;
				break;
			}

			cout << "Name: ";
			cin >> names[nextToken % SIZE];
			cout << "Order: ";
			cin >> orders[nextToken % SIZE];
			q.enqueue(nextToken);
			cout << "Token #" << nextToken << " issued.\n";
			nextToken++;
			break;

		case 2:
			if (q.isEmpty())
			{
				cout << "No students waiting" << endl;
			}
			else
			{
				t = q.peek();
				q.dequeue();
				cout << "Serving Token #" << t << " (" << names[t % SIZE] << "): " << orders[t % SIZE] << endl;
			}
			break;
		case 3:

			if (q.isEmpty())
			{
				cout << "No students waiting" << endl;
			}
			else
			{
				t = q.peek();
				cout << "Next in line: Token #" << t << " (" << names[t % SIZE] << ")" << endl;
			}
			break;

		case 4:
			if (q.isEmpty())
			{
				cout << "No students waiting" << endl;
			}
			else
				for (int i = 0; i < q.getSize(); i++)
				{
					cout << i + 1 << ". Token #" << t << " - " << names[t % SIZE] << " - " << orders[t % SIZE] << endl;
				}
			break;

		case 5:
			cout << "Students waiting: " << q.getSize() << endl;
			break;

		case 6:
			cout << "Exiting cafeteria system" << endl;
			break;

		default:
			cout << "Invalid choice" << endl;
		}
	} while (choice != 6);
}

int main()
{
	int choice;
	do
	{
		cout << "1. Cafeteria Token System" << endl;
		cout << "0. Exit" << endl;

		cout << "Enter choice: ";
		cin >> choice;
		switch (choice)
		{
		case 1:
			task1();
			break;

		case 0:
			cout << "Terminate" << endl;
			break;

		default:
			cout << "Invalid choice" << endl;

		}
	} while (choice != 0);

	return 0;
}
