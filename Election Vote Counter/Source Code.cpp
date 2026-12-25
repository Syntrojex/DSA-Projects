#include <iostream>
#include <string>
using namespace std;

struct VoteNode {
    string name; // key: candidate name
    int votes;   // value: votes counted so far
    VoteNode* next;
    VoteNode(const string& n) : name(n), votes(1), next(nullptr) {}
};

class VoteCounter {
private:
    VoteNode** table;
    int tableSize;

    int hashFunc(const string& key) const
    {
       int h = 0;
        for (char c : key) 
        {
            h = h * 31 + c;
        }
        return h % tableSize;
    }

public:
    VoteCounter(int size) 
    {
        tableSize = size;
        table = new VoteNode * [tableSize];

        for (int i = 0; i < tableSize; i++) 
        {
            table[i] = nullptr;
        }
    }

    ~VoteCounter() {
        for (int i = 0; i < tableSize; i++)
        {
            VoteNode* current = table[i];
            while (current != nullptr)
            {
                VoteNode* temp = current;
                current = current->next;
                delete temp;
            }
        }
        delete[] table;
    }

    void addVote(const string& name) 
    {
        int index = hashFunc(name);
        VoteNode* current = table[index];

        while (current != nullptr) 
        {
            if (current->name == name)
            {
                current->votes += 1;
                return;
            }
            current = current->next;
        }

        VoteNode* newNode = new VoteNode(name);
        newNode->next = table[index];
        table[index] = newNode;
    }

    int getVotes(const string& name) const
    {
        int index = hashFunc(name);
        VoteNode* current = table[index];

        while (current != nullptr) 
        {
            if (current->name == name) 
            {
                return current->votes;
            }
            current = current->next;
        }

        return 0;
    }

    string winner() const 
    {
        string winName = "";
        int maxVotes = 0;

        for (int i = 0; i < tableSize; i++) 
        {
            VoteNode* current = table[i];
            while (current != nullptr) 
            {
                if (current->votes > maxVotes || (current->votes == maxVotes && current->name < winName))
                {
                    maxVotes = current->votes;
                    winName = current->name;
                }
                current = current->next;
            }
        }

        return winName;
    }

    // Given to you (use it for testing):
    void display() const
    {
        for (int i = 0; i < tableSize; i++)
        {
            cout << "Bucket " << i << ": ";
            VoteNode* current = table[i];
            while (current != nullptr) 
            {
                cout << "[" << current->name << ": " << current->votes << "] -> ";
                current = current->next;
            }
            cout << "NULL" << endl;
        }
    }
};
