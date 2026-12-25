#include <iostream>
#include <string>
using namespace std;

class ParkingStack {
	string* number;
	int capacity;
	int top;

public:
	ParkingStack()
	{
		number = nullptr;
		capacity = 0;
		top = -1;
	}

	ParkingStack(int capacity)
	{
		this->capacity = capacity;
		number = new string[capacity];
		top = -1;
	}

	~ParkingStack()
	{
		delete[] number;
		number = nullptr;
	}

	bool isEmpty()
	{
		if (top == -1)
		{
			return true;
		}
		return false;
	}

	bool isFull()
	{
		if (top == capacity - 1)
		{
			return true;
		}
		return false;
	}

	void push(string value)
	{
		if (!isFull())
		{
			number[++top] = value;
			cout << "Car added successfully" << endl;
		}
		else
		{
			cout << "Stack is Full" << endl;
			cout << "Stack OverFlow" << endl;
		}
	}

	string pop()
	{
		if (!isEmpty())
		{
			return number[top--];
		}
		else
		{
			cout << "Stack is Empty" << endl;
			cout << "Stack UnderFlow" << endl;
			return "";
		}
	}

	void peek()
	{
		if (!isEmpty())
		{
			cout << "Element at Top is: ";
			cout << number[top] << endl;
		}
		else
		{
			cout << "Stack is Empty" << endl;
		}
	}

	void display()
	{
		if (!isEmpty())
		{
			cout << endl;
			cout << "Current Parking Stack is: " << endl;
			for (int i = top; i >= 0; i--)
			{
				cout << number[i] << endl;
			}
		}
		else
		{
			cout << "Stack is Empty" << endl;
		}
	}
};

void menu()
{
	cout << endl;
	cout << "1. Display Stack" << endl;
	cout << "2. Push" << endl;
	cout << "3. Pop" << endl;
	cout << "4. Peek" << endl;
	cout << "5. Check isFull()" << endl;
	cout << "6. Check isEmpty()" << endl;
	cout << "0. Exit" << endl;
	cout << "Enter your Choice: ";
}

int main()
{
	int capacity;
	do
	{
		cout << "Enter Parking lot Capacity: ";
		cin >> capacity;
		if (cin.fail())
		{
			cout << "ERROR: Invalid Input" << endl;
			cout << endl;
			cin.clear();
			cin.ignore(1000, '\n');
		}
		if (capacity < 0)
		{
			cout << "ERROR: Invalid Input" << endl;
			cout << endl;
		}
	} while (cin.fail() || capacity < 0);

	ParkingStack p1(capacity);
	int choice = -1;

	while (choice != 0)
	{
		menu();
		do
		{
			cin >> choice;
			if (cin.fail())
			{
				cout << "ERROR: Invalid Input" << endl;
				cout << endl;
				cin.clear();
				cin.ignore(1000, '\n');
			}
			if (choice < 0 || choice > 6)
			{
				cout << "ERROR: Invalid Input" << endl;
				cout << endl;
			}
		} while (cin.fail() || (choice < 0 || choice > 6));

		switch (choice)
		{
		case 0: {
			cout << "Program Ended" << endl;
			return 0;
		}
		case 1:
		{
			p1.display();
			break;
		}
		case 2:
		{
			string value;
			cout << "Enter Car Number: ";
			cin >> value;
			p1.push(value);
			break;
		}
		case 3:
		{
			string carTemp = p1.pop();
			if (carTemp != "")
			{
				cout << "Popped Car: " << carTemp << endl;
			}
			break;
		}
		case 4:
		{
			p1.peek();
			break;
		}
		case 5:
		{
			if (p1.isFull())
			{
				cout << "Stack is Full" << endl;
			}
			else
			{
				cout << "Stack is Not Full" << endl;
			}
			break;
		}
		case 6:
		{
			if (p1.isEmpty())
			{
				cout << "Stack is Empty" << endl;
			}
			else
			{
				cout << "Stack is Not Empty" << endl;
			}
			break;
		}
		}
	}
	return 0;
}
