#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

struct Item {
    int id;
    string name;
    double price;
    int qty;
};

struct Node {
    Item item;
    Node* next;
};

class StoreHash {
private:
    static const int SIZE = 10;
    Node* arr[SIZE];

    int getHash(int id) {
        return id % SIZE;
    }

public:
    StoreHash() {
        for (int i = 0; i < SIZE; i++) {
            arr[i] = NULL;
        }
    }

    ~StoreHash() {
        for (int i = 0; i < SIZE; i++) {
            Node* temp = arr[i];
            while (temp != NULL) {
                Node* del = temp;
                temp = temp->next;
                delete del;
            }
        }
    }

    void addItem(Item newItem) {
        int index = getHash(newItem.id);
        Node* temp = arr[index];
        while (temp != NULL) {
            if (temp->item.id == newItem.id) {
                temp->item = newItem;
                return;
            }
            temp = temp->next;
        }
        Node* n = new Node;
        n->item = newItem;
        n->next = arr[index];
        arr[index] = n;
    }

    Item* findItem(int id) {
        int index = getHash(id);
        Node* temp = arr[index];
        while (temp != NULL) {
            if (temp->item.id == id) {
                return &(temp->item);
            }
            temp = temp->next;
        }
        return NULL;
    }

    void showAll() {
        cout << "\n--- Store Items ---\n";
        for (int i = 0; i < SIZE; i++) {
            Node* temp = arr[i];
            while (temp != NULL) {
                cout << "ID: " << temp->item.id
                     << " | Name: " << temp->item.name
                     << " | Price: " << temp->item.price
                     << " | Qty: " << temp->item.qty << endl;
                temp = temp->next;
            }
        }
    }

    void saveFile(string fileName) {
        ofstream out(fileName.c_str());
        for (int i = 0; i < SIZE; i++) {
            Node* temp = arr[i];
            while (temp != NULL) {
                out << temp->item.id << ","
                    << temp->item.name << ","
                    << temp->item.price << ","
                    << temp->item.qty << "\n";
                temp = temp->next;
            }
        }
        out.close();
    }
};

struct SaleNode {
    string info;
    SaleNode* next;
};

class SalesList {
private:
    SaleNode* head;

public:
    SalesList() {
        head = NULL;
    }

    ~SalesList() {
        while (head != NULL) {
            SaleNode* del = head;
            head = head->next;
            delete del;
        }
    }

    void insertSale(string text) {
        SaleNode* n = new SaleNode;
        n->info = text;
        n->next = head;
        head = n;
    }

    void displaySales() {
        cout << "\n--- Sales Log ---\n";
        if (head == NULL) {
            cout << "Empty.\n";
            return;
        }
        SaleNode* temp = head;
        while (temp != NULL) {
            cout << "* " << temp->info << endl;
            temp = temp->next;
        }
    }
};

struct QNode {
    int itemId;
    QNode* next;
};

class OrderQueue {
private:
    QNode* front;
    QNode* rear;

public:
    OrderQueue() {
        front = NULL;
        rear = NULL;
    }

    ~OrderQueue() {
        while (front != NULL) {
            QNode* del = front;
            front = front->next;
            delete del;
        }
    }

    void push(int id) {
        QNode* n = new QNode;
        n->itemId = id;
        n->next = NULL;
        if (rear == NULL) {
            front = rear = n;
            return;
        }
        rear->next = n;
        rear = n;
    }

    void runOrders(StoreHash& store) {
        cout << "\n--- Processing Orders ---\n";
        if (front == NULL) {
            cout << "No pending orders.\n";
            return;
        }
        while (front != NULL) {
            int id = front->itemId;
            Item* p = store.findItem(id);
            if (p != NULL) {
                p->qty += 10;
                cout << "Added +10 to " << p->name << " (Total: " << p->qty << ")\n";
            }
            QNode* del = front;
            front = front->next;
            delete del;
        }
        rear = NULL;
    }
};

void readData(string fileName, StoreHash& store) {
    ifstream in(fileName.c_str());
    if (!in.is_open()) {
        Item i1 = {101, "Milk", 5.5, 20};
        Item i2 = {102, "Bread", 2.0, 15};
        Item i3 = {103, "Coffee", 35.0, 5};
        store.addItem(i1);
        store.addItem(i2);
        store.addItem(i3);
        store.saveFile(fileName);
        return;
    }
    string line;
    while (getline(in, line)) {
        if (line == "") continue;
        stringstream ss(line);
        string s1, s2, s3, s4;
        getline(ss, s1, ',');
        getline(ss, s2, ',');
        getline(ss, s3, ',');
        getline(ss, s4, ',');
        Item temp;
        temp.id = stoi(s1);
        temp.name = s2;
        temp.price = stod(s3);
        temp.qty = stoi(s4);
        store.addItem(temp);
    }
    in.close();
}

int main() {
    string file = "inventory.csv";
    StoreHash store;
    SalesList sales;
    OrderQueue orders;

    readData(file, store);

    int ch;
    while (true) {
        cout << "\n1. View Items\n2. Add Item\n3. Sell Item\n4. Request Restock\n5. Process Restock\n6. View Sales\n0. Save & Exit\nEnter choice: ";
        if (!(cin >> ch)) break;

        if (ch == 0) {
            store.saveFile(file);
            cout << "Data saved.\n";
            break;
        } else if (ch == 1) {
            store.showAll();
        } else if (ch == 2) {
            Item x;
            cout << "Enter ID Name Price Qty: ";
            cin >> x.id >> x.name >> x.price >> x.qty;
            store.addItem(x);
            cout << "Done.\n";
        } else if (ch == 3) {
            int id, q;
            cout << "Enter ID and Qty: ";
            cin >> id >> q;
            Item* p = store.findItem(id);
            if (p != NULL && p->qty >= q) {
                p->qty -= q;
                sales.insertSale("Sold " + to_string(q) + " of " + p->name);
                cout << "Sold successfully.\n";
            } else {
                cout << "Error: not enough stock or wrong ID.\n";
            }
        } else if (ch == 4) {
            int id;
            cout << "Enter ID to restock: ";
            cin >> id;
            if (store.findItem(id) != NULL) {
                orders.push(id);
                cout << "Added to queue.\n";
            } else {
                cout << "ID not found.\n";
            }
        } else if (ch == 5) {
            orders.runOrders(store);
        } else if (ch == 6) {
            sales.displaySales();
        }
    }
    return 0;
}