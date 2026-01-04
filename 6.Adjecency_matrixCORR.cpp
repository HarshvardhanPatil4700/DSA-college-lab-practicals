#include <iostream>
#include <string>
using namespace std;

struct node {
    string vertex;
    int time;
    node *next;
};

class adjmatlist {
    int m[10][10], n;
    string v[20];
    node *head[20];
    node *temp = NULL;

public:
    adjmatlist() {
        for (int i = 0; i < 20; i++) {
            head[i] = NULL;
        }
    }

    void getgraph();
    void adjlist();
    void displaym();
    void displaya();
};

void adjmatlist::getgraph() {
    cout << "\nEnter the number of cities (max. 20): ";
    cin >> n;

    cout << "\nEnter the names of the cities: ";
    for (int i = 0; i < n; i++)
        cin >> v[i];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            char ch;
            cout << "\nIs there a path between city " << v[i] << " and " << v[j]
                 << "? (y/n): ";
            cin >> ch;
            if (ch == 'y') {
                cout << "Enter time required to reach city " << v[j]
                     << " from " << v[i] << " in minutes: ";
                cin >> m[i][j];
            } else if (ch == 'n') {
                m[i][j] = 0;
            } else {
                cout << "\nInvalid input. Defaulting to no path.";
                m[i][j] = 0;
            }
        }
    }

    adjlist();
}

void adjmatlist::adjlist() {
    for (int i = 0; i < n; i++) {
        node *p = new node();
        p->next = NULL;
        p->vertex = v[i];
        head[i] = p;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (m[i][j] != 0) {
                node *p = new node();
                p->vertex = v[j];
                p->time = m[i][j];
                p->next = NULL;

                if (head[i]->next == NULL) {
                    head[i]->next = p;
                } else {
                    temp = head[i];
                    while (temp->next != NULL)
                        temp = temp->next;
                    temp->next = p;
                }
            }
        }
    }
}

void adjmatlist::displaym() {
    cout << "\nAdjacency Matrix:\n";
    for (int j = 0; j < n; j++)
        cout << "\t" << v[j];
    cout << endl;

    for (int i = 0; i < n; i++) {
        cout << v[i];
        for (int j = 0; j < n; j++) {
            cout << "\t" << m[i][j];
        }
        cout << endl;
    }
}

void adjmatlist::displaya() {
    cout << "\nAdjacency List:\n";
    for (int i = 0; i < n; i++) {
        cout << head[i]->vertex;
        temp = head[i]->next;
        while (temp != NULL) {
            cout << " -> " << temp->vertex;
            temp = temp->next;
        }
        cout << endl;
    }

    cout << "\nPath and time required to reach cities:\n";
    for (int i = 0; i < n; i++) {
        temp = head[i]->next;
        while (temp != NULL) {
            cout << head[i]->vertex << " -> " << temp->vertex
                 << " [time: " << temp->time << " min]\n";
            temp = temp->next;
        }
    }
}

int main() {
    adjmatlist a;
    int choice;

    while (true) {
        cout << "\n\tGRAPH MENU:";
        cout << "\n1. Enter Graph";
        cout << "\n2. Display Adjacency Matrix for Cities";
        cout << "\n3. Display Adjacency List for Cities";
        cout << "\n4. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                a.getgraph();
                break;
            case 2:
                a.displaym();
                break;
            case 3:
                a.displaya();
                break;
            case 4:
                cout << "Exiting program...\n";
                return 0;
            default:
                cout << "\nInvalid choice. Please try again.";
        }
    }

    return 0;
}
