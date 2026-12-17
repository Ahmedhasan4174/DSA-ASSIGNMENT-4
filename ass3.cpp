// DSA Assignment 3 - Hospital OPD Token System
// AHMED HASSAN (F24-0670): RR=70, T=7, U=0
#include <iostream>
#include <string>
#include <ctime>

using namespace std;

const string NAME = "AHMED HASSAN";
const string ROLL = "F24-0670";
const int RR = 70, T = RR / 10, U = RR % 10;
const int N = 8 + (RR % 5);                     // 8 records

struct Patient {
    string id, name, problem;
    int age, priority;
};
Patient records[N];

// ---------- helpers ----------
string makeID(int last) {                       // RR + two digits
    string s;
    s += char('0' + T);
    s += char('0' + U);
    s += char('0' + last / 10);
    s += char('0' + last % 10);
    return s;
}
void show(const Patient &p) {
    cout << "  ID: " << p.id << " | " << p.name << " | Age: " << p.age
         << " | " << p.problem << " | Priority: " << p.priority << endl;
}
int readInt(const string &prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) { cin.ignore(1000, '\n'); return x; }
        if (cin.eof()) return 0;
        cin.clear(); cin.ignore(1000, '\n');
        cout << "Enter a number.\n";
    }
}
string readText(const string &prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}
Patient readPatient() {
    Patient p;
    p.id = readText("Record ID: ");
    p.name = readText("Patient name: ");
    p.age = readInt("Age: ");
    p.problem = readText("Problem: ");
    do p.priority = readInt("Priority (1-3): ");
    while ((p.priority < 1 || p.priority > 3) && !cin.eof());
    return p;
}
void generate() {
    string names[] = {NAME, "Ali Raza", "Sana Bibi", "Usman Khan",
                      "Hina Shah", "Bilal Ahmed", "Ayesha Noor", "Imran Ali"};
    string problems[] = {"High Fever", "Skin Allergy", "Chest Infection", "Chest Pain",
                         "Headache", "Fractured Wrist", "Breathing Difficulty", "Sore Throat"};
    int ages[] = {21, 34, 45, 58, 27, 19, 63, 40};
    for (int k = 1; k <= N; k++) {
        Patient &p = records[k - 1];
        p.id = makeID(k);
        p.name = names[k - 1];
        p.problem = problems[k - 1];
        p.age = ages[k - 1];
        p.priority = ((k * (U + 2) + T) % 3) + 1;
    }
}
void banner() {
    time_t now = time(0);
    char d[20], t[20];
    strftime(d, sizeof(d), "%d-%m-%Y", localtime(&now));
    strftime(t, sizeof(t), "%H:%M:%S", localtime(&now));
    cout << "========================================================\n"
         << "DATA STRUCTURES AND ALGORITHMS\nASSIGNMENT 3\n"
         << "Student Name : " << NAME << "\nRoll Number  : " << ROLL
         << "\nDate         : " << d << "\nTime         : " << t
         << "\n========================================================\n"
         << "System: Hospital OPD Token System\n";
}

struct Node {
    Patient data;
    Node *prev, *next;
    Node(const Patient &p) : data(p), prev(NULL), next(NULL) {}
};

// ---------- Part 1: Queue (singly linked list) ----------
class Queue {
    Node *head, *tail;
    int count;
public:
    Queue() : head(NULL), tail(NULL), count(0) {}
    ~Queue() { Patient p; while (dequeue(p)) {} }
    bool isEmpty() const { return head == NULL; }
    void enqueue(const Patient &p) {
        Node *n = new Node(p);
        if (isEmpty()) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
    }
    bool dequeue(Patient &out) {
        if (isEmpty()) return false;
        Node *old = head;
        out = old->data;
        head = head->next;
        if (head == NULL) tail = NULL;
        delete old;
        count--;
        return true;
    }
    void front() const {
        if (isEmpty()) cout << "Front: queue is empty\n";
        else { cout << "Front:"; show(head->data); }
    }
    void status() const {
        front();
        if (isEmpty()) cout << "Rear : queue is empty\n";
        else { cout << "Rear :"; show(tail->data); }
        cout << "Size : " << count << endl;
    }
    void display() const {
        if (isEmpty()) { cout << "Queue is empty.\n"; return; }
        for (Node *c = head; c; c = c->next) show(c->data);
    }
};

// ---------- Part 2: Priority Queue (sorted singly linked list) ----------
class PriorityQueue {
    Node *head;
public:
    PriorityQueue() : head(NULL) {}
    ~PriorityQueue() { Patient p; while (serve(p)) {} }
    void insert(const Patient &p) {
        Node *n = new Node(p);
        if (!head || p.priority < head->data.priority) {
            n->next = head;
            head = n;
            return;
        }
        Node *c = head;
        // "<=" places a new record AFTER equal priorities (FIFO)
        while (c->next && c->next->data.priority <= p.priority) c = c->next;
        n->next = c->next;
        c->next = n;
    }
    bool serve(Patient &out) {
        if (!head) return false;
        Node *old = head;
        out = old->data;
        head = head->next;
        delete old;
        return true;
    }
    void display() const {
        if (!head) { cout << "Priority queue is empty.\n"; return; }
        for (Node *c = head; c; c = c->next) show(c->data);
    }
};

// ---------- Part 3: Deque (doubly linked list) ----------
class Deque {
    Node *head, *tail;
public:
    Deque() : head(NULL), tail(NULL) {}
    ~Deque() { Patient p; while (deleteFront(p)) {} }
    void insertFront(const Patient &p) {
        Node *n = new Node(p);
        if (!head) head = tail = n;
        else { n->next = head; head->prev = n; head = n; }
    }
    void insertRear(const Patient &p) {
        Node *n = new Node(p);
        if (!tail) head = tail = n;
        else { n->prev = tail; tail->next = n; tail = n; }
    }
    bool deleteFront(Patient &out) {
        if (!head) return false;
        Node *old = head;
        out = old->data;
        head = head->next;
        if (head) head->prev = NULL; else tail = NULL;
        delete old;
        return true;
    }
    bool deleteRear(Patient &out) {
        if (!tail) return false;
        Node *old = tail;
        out = old->data;
        tail = tail->prev;
        if (tail) tail->next = NULL; else head = NULL;
        delete old;
        return true;
    }
    void display() const {
        if (!head) { cout << "Deque is empty.\n"; return; }
        for (Node *c = head; c; c = c->next) show(c->data);
    }
};

// ---------- Part 4: Searching ----------
void linearSearch(const Patient a[], const string &key) {
    int comparisons = 0, found = -1;
    for (int i = 0; i < N && found == -1; i++) {
        comparisons++;
        if (a[i].id == key) found = i;
    }
    cout << "\nLinear search for " << key << ": ";
    if (found >= 0) { cout << "FOUND\n"; show(a[found]); }
    else cout << "NOT FOUND\n";
    cout << "Comparisons: " << comparisons << endl;
}
void sortByID(Patient a[]) {                    // bubble sort
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - 1 - i; j++)
            if (a[j].id > a[j + 1].id) {
                Patient t = a[j]; a[j] = a[j + 1]; a[j + 1] = t;
            }
}
void binarySearch(const Patient a[], const string &key) {
    int low = 0, high = N - 1, comparisons = 0, found = -1;
    cout << "\nBinary search for " << key << " (indexes start at 0)\n";
    while (low <= high && found == -1) {
        int mid = low + (high - low) / 2;
        cout << "  low=" << low << " (" << a[low].id << ")  mid=" << mid << " ("
             << a[mid].id << ")  high=" << high << " (" << a[high].id << ")\n";
        comparisons++;                          // one per record examined
        if (a[mid].id == key) found = mid;
        else if (a[mid].id < key) low = mid + 1;
        else high = mid - 1;
    }
    if (found >= 0) { cout << "FOUND\n"; show(a[found]); }
    else cout << "NOT FOUND\n";
    cout << "Comparisons: " << comparisons << endl;
}

// ---------- practical demonstrations ----------
void demoQueue() {
    Queue q;
    Patient p;
    cout << "\n--- Enqueue all " << N << " records ---\n";
    for (int i = 0; i < N; i++) q.enqueue(records[i]);
    q.display();
    for (int i = 1; i <= 3; i++) {
        q.dequeue(p);
        cout << "\n--- Dequeue " << i << " ---\nRemoved:"; show(p);
        q.status();
    }
    cout << "\n--- Empty the queue ---\n";
    while (q.dequeue(p)) { cout << "Removed:"; show(p); }
    q.status();
    cout << "\n--- Dequeue on empty queue ---\n";
    if (!q.dequeue(p)) cout << "Underflow: cannot dequeue, the queue is empty.\n";
}
void demoPriority() {
    PriorityQueue pq;
    Patient p;
    for (int i = 0; i < N; i++) {
        pq.insert(records[i]);
        cout << "\n--- After inserting " << records[i].id << " ---\n";
        pq.display();
    }
    cout << "\n--- Serving order ---\n";
    for (int i = 1; pq.serve(p); i++) { cout << i << "."; show(p); }
}
void demoDeque() {
    Deque d;
    Patient p;
    for (int i = 0; i < N; i++) {
        d.insertRear(records[i]);
        cout << "\n--- insertRear " << records[i].id << " ---\n";
        d.display();
    }
    Patient vip = {makeID(99), "Dr. Farhan Malik", "Emergency Cardiac Check", 52, 1};
    d.insertFront(vip);
    cout << "\n--- insertFront VIP " << vip.id << " ---\n";
    d.display();
    d.deleteRear(p);
    cout << "\n--- deleteRear removed " << p.id << " ---\n";
    d.display();
    d.deleteFront(p);
    cout << "\n--- deleteFront removed " << p.id << " ---\n";
    d.display();
}
void demoSearch() {
    Patient a[N];
    for (int i = 0; i < N; i++) a[i] = records[i];
    string existing = makeID((RR % N) + 1), missing = makeID(0);
    cout << "\n--- Array in arrival order ---\n";
    for (int i = 0; i < N; i++) show(a[i]);
    linearSearch(a, existing);
    linearSearch(a, missing);
    sortByID(a);
    cout << "\n--- Array sorted by Record ID ---\n";
    for (int i = 0; i < N; i++) show(a[i]);
    binarySearch(a, existing);
    binarySearch(a, missing);
}

// ---------- menus for user input ----------
void manualQueue(Queue &q) {
    int c;
    do {
        c = readInt("\n[Queue] 1.enqueue 2.dequeue 3.front 4.isEmpty 5.display 0.back: ");
        Patient p;
        if (c == 1) q.enqueue(readPatient());
        else if (c == 2) {
            if (q.dequeue(p)) { cout << "Removed:"; show(p); q.status(); }
            else cout << "Queue is empty.\n";
        }
        else if (c == 3) q.front();
        else if (c == 4) cout << (q.isEmpty() ? "Empty\n" : "Not empty\n");
        else if (c == 5) q.display();
    } while (c != 0);
}
void manualPriority(PriorityQueue &pq) {
    int c;
    do {
        c = readInt("\n[Priority Queue] 1.insert 2.serve 3.display 0.back: ");
        Patient p;
        if (c == 1) { pq.insert(readPatient()); pq.display(); }
        else if (c == 2) {
            if (pq.serve(p)) { cout << "Served:"; show(p); }
            else cout << "Priority queue is empty.\n";
        }
        else if (c == 3) pq.display();
    } while (c != 0);
}
void manualDeque(Deque &d) {
    int c;
    do {
        c = readInt("\n[Deque] 1.insertFront 2.insertRear 3.deleteFront 4.deleteRear 5.display 0.back: ");
        Patient p;
        if (c == 1) { d.insertFront(readPatient()); d.display(); }
        else if (c == 2) { d.insertRear(readPatient()); d.display(); }
        else if (c == 3 || c == 4) {
            bool ok = (c == 3) ? d.deleteFront(p) : d.deleteRear(p);
            if (ok) { cout << "Removed:"; show(p); d.display(); }
            else cout << "Deque is empty.\n";
        }
        else if (c == 5) d.display();
    } while (c != 0);
}

int main() {
    generate();
    banner();
    Queue q;
    PriorityQueue pq;
    Deque d;
    int c;
    do {
        c = readInt("\nMAIN MENU\n1. Part 1: Queue demo\n2. Part 2: Priority Queue demo\n"
                    "3. Part 3: Deque demo\n4. Part 4: Searching demo\n5. Manual queue\n"
                    "6. Manual priority queue\n7. Manual deque\n8. Search by entered ID\n"
                    "0. Exit\nChoice: ");
        if (c == 1) demoQueue();
        else if (c == 2) demoPriority();
        else if (c == 3) demoDeque();
        else if (c == 4) demoSearch();
        else if (c == 5) manualQueue(q);
        else if (c == 6) manualPriority(pq);
        else if (c == 7) manualDeque(d);
        else if (c == 8) {
            string key = readText("Enter Record ID: ");
            linearSearch(records, key);
            Patient a[N];
            for (int i = 0; i < N; i++) a[i] = records[i];
            sortByID(a);
            binarySearch(a, key);
        }
    } while (c != 0);
    return 0;
}