#include <iostream>
#include <string>

using namespace std;

struct Node {
    int vertex;
    Node* next;
    Node(int v, Node* nxt = nullptr) : vertex(v), next(nxt) {}
};

class CampusMap {
private:
    Node** head;
    int n;
    string* places;

    void insertSorted(int u, int v) {
        Node* newNode = new Node(v);
        if (!head[u] || head[u]->vertex > v) {
            newNode->next = head[u];
            head[u] = newNode;
            return;
        }
        Node* curr = head[u];
        while (curr->next && curr->next->vertex < v) {
            curr = curr->next;
        }
        if (curr->vertex == v || (curr->next && curr->next->vertex == v)) {
            delete newNode;
            return;
        }
        newNode->next = curr->next;
        curr->next = newNode;
    }

    void bfsFrom(int src, int dist[], int parent[]) const {
        for (int i = 0; i < n; i++) {
            dist[i] = -1;
            parent[i] = -1;
        }
        if (src < 0 || src >= n) return;

        int* queue = new int[n];
        int front = 0, rear = 0;

        dist[src] = 0;
        queue[rear++] = src;

        while (front < rear) {
            int u = queue[front++];
            Node* curr = head[u];
            while (curr) {
                int v = curr->vertex;
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    parent[v] = u;
                    queue[rear++] = v;
                }
                curr = curr->next;
            }
        }
        delete[] queue;
    }

public:
    CampusMap(int n, const string nm[]) {
        this->n = n;
        head = new Node*[n];
        places = new string[n];
        for (int i = 0; i < n; i++) {
            head[i] = nullptr;
            places[i] = nm[i];
        }
    }

    ~CampusMap() {
        for (int i = 0; i < n; i++) {
            Node* curr = head[i];
            while (curr) {
                Node* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
        delete[] head;
        delete[] places;
    }

    void addPath(int u, int v) {
        if (u >= 0 && u < n && v >= 0 && v < n && u != v) {
            insertSorted(u, v);
            insertSorted(v, u);
        }
    }

    void bfs(int src) const {
        if (src < 0 || src >= n) return;

        bool* visited = new bool[n];
        for (int i = 0; i < n; i++) visited[i] = false;

        int* queue = new int[n];
        int front = 0, rear = 0;

        visited[src] = true;
        queue[rear++] = src;

        bool first = true;
        while (front < rear) {
            int u = queue[front++];
            if (!first) cout << ", ";
            cout << places[u];
            first = false;

            Node* curr = head[u];
            while (curr) {
                int v = curr->vertex;
                if (!visited[v]) {
                    visited[v] = true;
                    queue[rear++] = v;
                }
                curr = curr->next;
            }
        }
        cout << endl;

        delete[] visited;
        delete[] queue;
    }

    int minSteps(int src, int dst) const {
        if (src < 0 || src >= n || dst < 0 || dst >= n) return -1;
        int* dist = new int[n];
        int* parent = new int[n];

        bfsFrom(src, dist, parent);
        int result = dist[dst];

        delete[] dist;
        delete[] parent;
        return result;
    }

    void printPath(int src, int dst) const {
        if (src < 0 || src >= n || dst < 0 || dst >= n) return;
        int* dist = new int[n];
        int* parent = new int[n];

        bfsFrom(src, dist, parent);

        if (dist[dst] == -1) {
            cout << "No path from " << places[src] << " to " << places[dst] << endl;
        }
        else {
            int* path = new int[n];
            int count = 0;
            for (int v = dst; v != -1; v = parent[v]) {
                path[count++] = v;
            }
            for (int i = count - 1; i >= 0; i--) {
                cout << places[path[i]];
                if (i > 0) cout << " -> ";
            }
            cout << endl;
            delete[] path;
        }

        delete[] dist;
        delete[] parent;
    }

    void placesWithin(int src, int k) const {
        if (src < 0 || src >= n) return;
        int* dist = new int[n];
        int* parent = new int[n];

        bfsFrom(src, dist, parent);

        cout << "Within " << k << " steps of " << places[src] << ":" << endl;
        for (int i = 0; i < n; i++) {
            if (dist[i] > 0 && dist[i] <= k) {
                cout << " " << places[i] << "(" << dist[i] << ")" << endl;
            }
        }

        delete[] dist;
        delete[] parent;
    }
};

int main() {
    string nm[] = {
        "Main Gate", "Admin Block", "Parking", "CS Block", "Library",
        "Cafeteria", "Mosque", "Sports Complex", "Hostel", "Observatory"
    };

    CampusMap c(10, nm);
    c.addPath(0, 1);
    c.addPath(0, 2);
    c.addPath(1, 3);
    c.addPath(1, 4);
    c.addPath(2, 5);
    c.addPath(4, 5);
    c.addPath(3, 6);
    c.addPath(5, 7);
    c.addPath(7, 8);
    c.addPath(6, 8);

    cout << "bfs(0):\n";
    c.bfs(0);

    cout << "\nminSteps(0,8): " << c.minSteps(0, 8) << endl;

    cout << "\nprintPath(0,8):\n";
    c.printPath(0, 8);

    cout << "\nminSteps(3,2): " << c.minSteps(3, 2) << endl;

    cout << "\nprintPath(3,2):\n";
    c.printPath(3, 2);

    cout << "\nplacesWithin(0,2):\n";
    c.placesWithin(0, 2);

    cout << "\nminSteps(0,9): " << c.minSteps(0, 9) << endl;

    cout << "\nprintPath(0,9):\n";
    c.printPath(0, 9);

    cout << "\nbfs(8):\n";
    c.bfs(8);

    return 0;
}
