// CS212 - Data Structures - Barber Salon Management System
// The only library used is <iostream>. All data structures are written manually.
//
//   Linked List : all booking records (the master data)
//   BST         : index to find a booking by its ID
//   Queue       : customers waiting for the barber (FIFO)
//   Stack       : recent changes, used for Undo (LIFO)

#include <iostream>
using namespace std;

const int TEXT_SIZE = 61;    // 60 characters + '\0'
const int QUEUE_SIZE = 50;   // maximum customers in the waiting line
const int STACK_SIZE = 50;   // maximum changes that can be undone
const int MAX_ID = 999999;

// ===================== Text helpers (instead of <string>) =====================

void copyText(char destination[], const char source[]) {
    int i = 0;
    while (source[i] != '\0' && i < TEXT_SIZE - 1) {
        destination[i] = source[i];
        i++;
    }
    destination[i] = '\0';
}

// ===================== Input helpers =====================

// Reads one full line. Returns false if the input ended.
// tooLong becomes true if the line does not fit in the buffer.
bool readLine(char buffer[], int size, bool &tooLong) {
    int length = 0;
    char c;
    bool gotAnything = false;
    tooLong = false;

    while (cin.get(c)) {
        gotAnything = true;
        if (c == '\n')
            break;
        if (c == '\r')
            continue;
        if (length < size - 1)
            buffer[length++] = c;
        else
            tooLong = true;
    }
    buffer[length] = '\0';
    return gotAnything;
}

// Keeps asking until the user enters a whole number in [low, high].
// Returns false only if the input ended.
bool readNumber(const char message[], int low, int high, int &result) {
    char buffer[TEXT_SIZE];
    bool tooLong;

    while (true) {
        cout << message;
        if (!readLine(buffer, TEXT_SIZE, tooLong))
            return false;

        long long value = 0;
        int i = 0;
        bool valid = (buffer[0] != '\0') && !tooLong;

        while (valid && buffer[i] != '\0') {
            if (buffer[i] < '0' || buffer[i] > '9')
                valid = false;
            else {
                value = value * 10 + (buffer[i] - '0');
                if (value > high)
                    valid = false;
                i++;
            }
        }

        if (valid && value >= low) {
            result = (int)value;
            return true;
        }
        cout << "  Invalid input. Enter a number from " << low << " to " << high << ".\n";
    }
}

// Keeps asking until the user enters a non-empty text that fits.
bool readText(const char message[], char result[]) {
    bool tooLong;

    while (true) {
        cout << message;
        if (!readLine(result, TEXT_SIZE, tooLong))
            return false;

        bool onlySpaces = true;
        for (int i = 0; result[i] != '\0'; i++)
            if (result[i] != ' ' && result[i] != '\t')
                onlySpaces = false;

        if (tooLong)
            cout << "  Text is too long (maximum " << TEXT_SIZE - 1 << " characters).\n";
        else if (onlySpaces)
            cout << "  This field cannot be empty.\n";
        else
            return true;
    }
}

// ===================== The booking record =====================

enum Status { BOOKED, WAITING, DONE, CANCELLED };

const char* statusName(Status s) {
    if (s == BOOKED)  return "Booked";
    if (s == WAITING) return "Waiting";
    if (s == DONE)    return "Done";
    return "Cancelled";
}

const int SERVICE_COUNT = 4;
const char* const SERVICE_NAMES[SERVICE_COUNT] = {"Haircut", "Beard Trim", "Hair + Beard", "Hair Dye"};
const int SERVICE_PRICES[SERVICE_COUNT] = {100, 50, 130, 200};   // EGP

struct Booking {
    int id;
    char name[TEXT_SIZE];
    char phone[TEXT_SIZE];
    int service;           // index in SERVICE_NAMES
    Status status;
};

void printBooking(const Booking &b) {
    cout << "  ID: " << b.id << " | Status: " << statusName(b.status) << "\n"
         << "    Customer: " << b.name << "\n"
         << "    Phone   : " << b.phone << "\n"
         << "    Service : " << SERVICE_NAMES[b.service] << " (" << SERVICE_PRICES[b.service] << " EGP)\n";
}

bool readService(int &service) {
    for (int i = 0; i < SERVICE_COUNT; i++)
        cout << "    " << i + 1 << ") " << SERVICE_NAMES[i] << " - " << SERVICE_PRICES[i] << " EGP\n";
    if (!readNumber("  Service: ", 1, SERVICE_COUNT, service))
        return false;
    service--;
    return true;
}

// ===================== 1) Linked List: booking records =====================

struct ListNode {
    Booking data;
    ListNode *next;
};

class BookingList {
    ListNode *head;
    ListNode *tail;
    int count;

public:
    BookingList() : head(nullptr), tail(nullptr), count(0) {}

    ~BookingList() {
        while (head != nullptr) {
            ListNode *temp = head;
            head = head->next;
            delete temp;
        }
    }

    // O(1) because we keep a tail pointer.
    // Returns the new node so the BST can point to it.
    ListNode* insertAtEnd(const Booking &a) {
        ListNode *node = new ListNode;
        node->data = a;
        node->next = nullptr;

        if (head == nullptr)
            head = tail = node;
        else {
            tail->next = node;
            tail = node;
        }
        count++;
        return node;
    }

    // O(n): we need the previous node.
    bool remove(int id) {
        ListNode *previous = nullptr;
        ListNode *current = head;

        while (current != nullptr && current->data.id != id) {
            previous = current;
            current = current->next;
        }
        if (current == nullptr)
            return false;

        if (previous == nullptr)
            head = current->next;
        else
            previous->next = current->next;

        if (current == tail)
            tail = previous;

        delete current;
        count--;
        return true;
    }

    // Traversal: O(n)
    void display() const {
        if (head == nullptr) {
            cout << "  No bookings yet.\n";
            return;
        }
        for (ListNode *p = head; p != nullptr; p = p->next)
            printBooking(p->data);
        cout << "  Total bookings: " << count << "\n";
    }

    // Linear search by customer name: O(n). Returns the number of matches.
    int searchByName(const char name[]) const {
        int found = 0;
        for (ListNode *p = head; p != nullptr; p = p->next) {
            int i = 0;
            while (name[i] != '\0' && p->data.name[i] == name[i])
                i++;
            if (name[i] == '\0' && p->data.name[i] == '\0') {
                printBooking(p->data);
                found++;
            }
        }
        return found;
    }

    int countStatus(Status s) const {
        int total = 0;
        for (ListNode *p = head; p != nullptr; p = p->next)
            if (p->data.status == s)
                total++;
        return total;
    }

    int revenue() const {
        int total = 0;
        for (ListNode *p = head; p != nullptr; p = p->next)
            if (p->data.status == DONE)
                total += SERVICE_PRICES[p->data.service];
        return total;
    }

    ListNode* getHead() const { return head; }
    int size() const { return count; }
};

// ===================== 2) BST: lookup by booking ID =====================

struct TreeNode {
    int id;
    ListNode *record;    // points to the booking inside the linked list
    TreeNode *left;
    TreeNode *right;
};

class BookingBST {
    TreeNode *root;

    TreeNode* insert(TreeNode *node, int id, ListNode *record, bool &inserted) {
        if (node == nullptr) {
            inserted = true;
            return new TreeNode{id, record, nullptr, nullptr};
        }
        if (id < node->id)
            node->left = insert(node->left, id, record, inserted);
        else if (id > node->id)
            node->right = insert(node->right, id, record, inserted);
        // equal ID: duplicate, nothing is inserted
        return node;
    }

    TreeNode* remove(TreeNode *node, int id) {
        if (node == nullptr)
            return nullptr;

        if (id < node->id)
            node->left = remove(node->left, id);
        else if (id > node->id)
            node->right = remove(node->right, id);
        else {
            // Case 1 and 2: no child or one child
            if (node->left == nullptr) {
                TreeNode *child = node->right;
                delete node;
                return child;
            }
            if (node->right == nullptr) {
                TreeNode *child = node->left;
                delete node;
                return child;
            }
            // Case 3: two children -> use the inorder successor
            TreeNode *successor = node->right;
            while (successor->left != nullptr)
                successor = successor->left;
            node->id = successor->id;
            node->record = successor->record;
            node->right = remove(node->right, successor->id);
        }
        return node;
    }

    void inorder(TreeNode *node) const {
        if (node == nullptr)
            return;
        inorder(node->left);
        cout << "  " << node->id << " - " << node->record->data.name
             << " [" << statusName(node->record->data.status) << "]\n";
        inorder(node->right);
    }

    void preorder(TreeNode *node) const {
        if (node == nullptr)
            return;
        cout << node->id << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void destroy(TreeNode *node) {
        if (node == nullptr)
            return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BookingBST() : root(nullptr) {}
    ~BookingBST() { destroy(root); }

    // Average O(log n), worst O(n)
    bool insert(int id, ListNode *record) {
        bool inserted = false;
        root = insert(root, id, record, inserted);
        return inserted;
    }

    // Average O(log n), worst O(n)
    ListNode* search(int id) const {
        TreeNode *p = root;
        while (p != nullptr) {
            if (id == p->id)
                return p->record;
            p = (id < p->id) ? p->left : p->right;
        }
        return nullptr;
    }

    void remove(int id) { root = remove(root, id); }

    bool isEmpty() const { return root == nullptr; }

    void printInorder() const { inorder(root); }

    void printPreorder() const {
        preorder(root);
        cout << "\n";
    }
};

// ===================== 3) Queue: customers waiting =====================
// Circular array, so the freed places are used again.

class WaitingQueue {
    int items[QUEUE_SIZE];   // booking IDs
    int frontIndex;
    int count;

public:
    WaitingQueue() : frontIndex(0), count(0) {}

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == QUEUE_SIZE; }
    int size() const { return count; }

    bool enqueue(int id) {                         // O(1)
        if (isFull())
            return false;
        items[(frontIndex + count) % QUEUE_SIZE] = id;
        count++;
        return true;
    }

    bool dequeue(int &id) {                        // O(1)
        if (isEmpty())
            return false;
        id = items[frontIndex];
        frontIndex = (frontIndex + 1) % QUEUE_SIZE;
        count--;
        return true;
    }

    bool front(int &id) const {                    // O(1)
        if (isEmpty())
            return false;
        id = items[frontIndex];
        return true;
    }

    // Position of an ID counted from the front (0-based), or -1.  O(n)
    int positionOf(int id) const {
        for (int i = 0; i < count; i++)
            if (items[(frontIndex + i) % QUEUE_SIZE] == id)
                return i;
        return -1;
    }

    // Removes an ID from any position and keeps the order of the others.  O(n)
    void removeId(int id) {
        int original = count;
        for (int i = 0; i < original; i++) {
            int current;
            dequeue(current);
            if (current != id)
                enqueue(current);
        }
    }

    // Puts an ID back at a given position (used by Undo).  O(n)
    bool insertAt(int position, int id) {
        if (isFull())
            return false;
        int original = count;
        if (position > original)
            position = original;
        for (int i = 0; i <= original; i++) {
            if (i == position)
                enqueue(id);
            if (i < original) {
                int current;
                dequeue(current);
                enqueue(current);
            }
        }
        return true;
    }

    int itemAt(int i) const { return items[(frontIndex + i) % QUEUE_SIZE]; }
};

// ===================== 4) Stack: recent changes =====================

enum ActionType { EDIT, CHECK_IN, SERVE, CANCEL };

const char* actionName(ActionType t) {
    if (t == EDIT)     return "Edit";
    if (t == CHECK_IN) return "Check-in";
    if (t == SERVE)    return "Serve";
    return "Cancel";
}

struct Change {
    ActionType type;
    Booking before;       // copy of the booking before the change
    int queuePosition;    // where it was in the queue (-1 if it was not there)
};

class ChangeStack {
    Change items[STACK_SIZE];
    int topIndex;

public:
    ChangeStack() : topIndex(-1) {}

    bool isEmpty() const { return topIndex == -1; }
    bool isFull() const { return topIndex == STACK_SIZE - 1; }
    int size() const { return topIndex + 1; }

    // If the stack is full, the OLDEST revision is dropped.
    void push(const Change &r) {
        if (isFull()) {
            for (int i = 0; i < topIndex; i++)     // O(n) only when full
                items[i] = items[i + 1];
            topIndex--;
        }
        items[++topIndex] = r;                     // O(1)
    }

    bool pop(Change &r) {                        // O(1)
        if (isEmpty())
            return false;
        r = items[topIndex--];
        return true;
    }

    bool top(Change &r) const {                  // O(1)
        if (isEmpty())
            return false;
        r = items[topIndex];
        return true;
    }

    // Removes the history of a deleted booking.  O(n)
    void removeBooking(int id) {
        int kept = 0;
        for (int i = 0; i <= topIndex; i++)
            if (items[i].before.id != id)
                items[kept++] = items[i];
        topIndex = kept - 1;
    }

    void display() const {
        if (isEmpty()) {
            cout << "  No changes in history.\n";
            return;
        }
        for (int i = topIndex; i >= 0; i--)
            cout << "  " << actionName(items[i].type) << " on booking " << items[i].before.id
                 << " (status before: " << statusName(items[i].before.status) << ")\n";
    }
};

// ===================== The system: connects the four structures =====================

class SalonSystem {
    BookingList bookings;
    BookingBST index;
    WaitingQueue pending;
    ChangeStack history;

    // Asks for an ID and finds the booking using the BST.
    ListNode* askForBooking() {
        if (index.isEmpty()) {
            cout << "  No bookings yet.\n";
            return nullptr;
        }
        int id;
        if (!readNumber("  Booking ID: ", 1, MAX_ID, id))
            return nullptr;
        ListNode *node = index.search(id);
        if (node == nullptr)
            cout << "  No booking with ID " << id << ".\n";
        return node;
    }

    void saveRevision(ActionType type, const Booking &before) {
        Change r;
        r.type = type;
        r.before = before;
        r.queuePosition = pending.positionOf(before.id);
        history.push(r);
    }

    // Used by the menu and by the sample data.
    bool store(const Booking &a) {
        if (index.search(a.id) != nullptr)
            return false;
        ListNode *node = bookings.insertAtEnd(a);
        index.insert(a.id, node);
        return true;
    }

public:
    void addBooking() {
        Booking b;
        if (!readNumber("  New booking ID: ", 1, MAX_ID, b.id))
            return;
        if (index.search(b.id) != nullptr) {
            cout << "  Error: ID " << b.id << " already exists.\n";
            return;
        }
        if (!readText("  Customer name: ", b.name)) return;
        if (!readText("  Phone        : ", b.phone)) return;
        if (!readService(b.service)) return;
        b.status = BOOKED;
        store(b);
        cout << "  Booking added.\n";
    }

    void editBooking() {
        ListNode *node = askForBooking();
        if (node == nullptr)
            return;
        printBooking(node->data);
        if (node->data.status == DONE) {
            cout << "  A finished booking cannot be edited.\n";
            return;
        }

        int field;
        if (!readNumber("  Edit 1) Name  2) Phone  3) Service  0) Cancel: ", 0, 3, field) || field == 0)
            return;
        Booking updated = node->data;
        if (field == 1 && !readText("  New name: ", updated.name)) return;
        if (field == 2 && !readText("  New phone: ", updated.phone)) return;
        if (field == 3 && !readService(updated.service)) return;

        saveRevision(EDIT, node->data);
        node->data = updated;
        cout << "  Booking updated.\n";
    }

    void deleteBooking() {
        ListNode *node = askForBooking();
        if (node == nullptr)
            return;
        int id = node->data.id;
        int confirm;
        if (!readNumber("  Delete permanently? 1) Yes  0) No: ", 0, 1, confirm) || confirm == 0) {
            cout << "  Nothing deleted.\n";
            return;
        }
        // Keep all four structures consistent.
        pending.removeId(id);
        history.removeBooking(id);
        index.remove(id);        // BST first, it points into the list
        bookings.remove(id);
        cout << "  Booking " << id << " deleted from list, BST, queue and history.\n";
    }

    void cancelBooking() {
        ListNode *node = askForBooking();
        if (node == nullptr)
            return;
        Booking &b = node->data;
        if (b.status == DONE || b.status == CANCELLED) {
            cout << "  This booking is already " << statusName(b.status) << ".\n";
            return;
        }
        saveRevision(CANCEL, b);
        pending.removeId(b.id);      // leaves the waiting line if he was in it
        b.status = CANCELLED;
        cout << "  Booking cancelled.\n";
    }

    void searchById() {
        ListNode *node = askForBooking();
        if (node != nullptr)
            printBooking(node->data);
    }

    void searchByName() {
        if (bookings.size() == 0) {
            cout << "  No bookings yet.\n";
            return;
        }
        char name[TEXT_SIZE];
        if (!readText("  Customer name (exact): ", name))
            return;
        int found = bookings.searchByName(name);
        cout << "  " << found << " booking(s) found.\n";
    }

    void displayAll() { bookings.display(); }

    void displaySortedByID() {
        if (index.isEmpty()) {
            cout << "  No bookings yet.\n";
            return;
        }
        cout << "  --- Inorder (sorted by ID) ---\n";
        index.printInorder();
        cout << "  --- Preorder (tree shape) ---\n  ";
        index.printPreorder();
    }

    void checkIn() {
        ListNode *node = askForBooking();
        if (node == nullptr)
            return;
        Booking &b = node->data;

        if (b.status == WAITING)
            cout << "  This customer is already waiting.\n";
        else if (b.status == DONE)
            cout << "  This booking is already done.\n";
        else if (pending.isFull())
            cout << "  The waiting line is full.\n";
        else {
            saveRevision(CHECK_IN, b);
            pending.enqueue(b.id);
            b.status = WAITING;
            cout << "  Checked in. Position in line: " << pending.size() << "\n";
        }
    }

    void serveNext() {
        int id;
        if (!pending.front(id)) {
            cout << "  No customers are waiting.\n";
            return;
        }
        ListNode *node = index.search(id);
        saveRevision(SERVE, node->data);
        pending.dequeue(id);
        node->data.status = DONE;
        cout << "  Served:\n";
        printBooking(node->data);
    }

    void showQueue() {
        if (pending.isEmpty()) {
            cout << "  The waiting line is empty.\n";
            return;
        }
        for (int i = 0; i < pending.size(); i++) {
            int id = pending.itemAt(i);
            cout << "  " << i + 1 << ") ID " << id << " - " << index.search(id)->data.name << "\n";
        }
        cout << "  Waiting: " << pending.size() << " / " << QUEUE_SIZE << "\n";
    }

    void undoLast() {
        Change r;
        if (!history.top(r)) {
            cout << "  Nothing to undo.\n";
            return;
        }
        ListNode *node = index.search(r.before.id);
        bool wasQueued = (r.queuePosition != -1);
        bool isQueued = (pending.positionOf(r.before.id) != -1);

        if (wasQueued && !isQueued && pending.isFull()) {
            cout << "  Cannot undo now: the waiting line is full.\n";
            return;
        }
        history.pop(r);
        node->data = r.before;    // restore the old version

        // Restore the queue too, so it matches the status.
        if (wasQueued && !isQueued)
            pending.insertAt(r.queuePosition, r.before.id);
        else if (!wasQueued && isQueued)
            pending.removeId(r.before.id);

        cout << "  Undone: " << actionName(r.type) << " on booking " << r.before.id << ".\n";
        printBooking(node->data);
    }

    void showHistory() { history.display(); }

    // Bubble sort by price on a temporary array of pointers: O(n^2) time, O(n) space.
    // The linked list itself is not changed.
    void sortedByPrice() {
        int n = bookings.size();
        if (n == 0) {
            cout << "  No bookings yet.\n";
            return;
        }
        ListNode **array = new ListNode*[n];
        int i = 0;
        for (ListNode *p = bookings.getHead(); p != nullptr; p = p->next)
            array[i++] = p;

        // Bubble sort: swap neighbours that are in the wrong order.
        for (i = 0; i < n - 1; i++) {
            bool swapped = false;
            for (int j = 0; j < n - 1 - i; j++)
                if (comesBefore(array[j + 1]->data, array[j]->data)) {
                    ListNode *temp = array[j];
                    array[j] = array[j + 1];
                    array[j + 1] = temp;
                    swapped = true;
                }
            if (!swapped)      // already sorted
                break;
        }

        cout << "  --- Bookings sorted by price ---\n";
        for (i = 0; i < n; i++)
            cout << "  " << SERVICE_PRICES[array[i]->data.service] << " EGP - " << array[i]->data.name
                 << " (ID " << array[i]->data.id << ", " << SERVICE_NAMES[array[i]->data.service] << ")\n";
        delete[] array;
    }

    void statistics() {
        cout << "  Total bookings : " << bookings.size() << "\n"
             << "  Booked         : " << bookings.countStatus(BOOKED) << "\n"
             << "  Waiting        : " << bookings.countStatus(WAITING) << "\n"
             << "  Done           : " << bookings.countStatus(DONE) << "\n"
             << "  Cancelled      : " << bookings.countStatus(CANCELLED) << "\n"
             << "  Revenue        : " << bookings.revenue() << " EGP\n"
             << "  Queue size     : " << pending.size() << "\n"
             << "  History size   : " << history.size() << "\n";
    }

    void loadSampleData() {
        Booking samples[5] = {
            {50, "Mahmoud", "01000000050", 0, BOOKED},
            {30, "Ali",     "01000000030", 2, BOOKED},
            {70, "Hassan",  "01000000070", 1, BOOKED},
            {20, "Youssef", "01000000020", 3, BOOKED},
            {40, "Karim",   "01000000040", 0, BOOKED}
        };
        int added = 0;
        for (int i = 0; i < 5; i++)
            if (store(samples[i]))
                added++;
        cout << "  " << added << " sample booking(s) added, " << 5 - added << " skipped (ID exists).\n";
    }

private:
    // cheaper first; equal prices are ordered by ID
    static bool comesBefore(const Booking &a, const Booking &b) {
        int x = SERVICE_PRICES[a.service], y = SERVICE_PRICES[b.service];
        return x != y ? x < y : a.id < b.id;
    }
};

// ===================== Menu =====================

void showMenu() {
    cout << "\n============== Barber Salon System ==============\n"
         << " Bookings (Linked List + BST)\n"
         << "   1) Add booking              2) Edit booking\n"
         << "   3) Delete booking           4) Search by ID (BST)\n"
         << "   5) Search by name           6) Display all (List)\n"
         << "   7) BST traversals           8) Sort by price\n"
         << " Waiting line (Queue)\n"
         << "   9) Customer check-in       10) Serve next customer\n"
         << "  11) Show waiting line       16) Cancel booking\n"
         << " Changes (Stack)\n"
         << "  12) Undo last change        13) Show history\n"
         << " Other\n"
         << "  14) Statistics              15) Load sample data\n"
         << "   0) Exit\n";
}

int main() {
    // "static" keeps the big arrays out of the function call stack.
    static SalonSystem cms;
    int choice;

    while (true) {
        showMenu();
        if (!readNumber("Choice: ", 0, 16, choice) || choice == 0)
            break;

        switch (choice) {
            case 1:  cms.addBooking();        break;
            case 2:  cms.editBooking();       break;
            case 3:  cms.deleteBooking();     break;
            case 4:  cms.searchById();        break;
            case 5:  cms.searchByName();    break;
            case 6:  cms.displayAll();        break;
            case 7:  cms.displaySortedByID(); break;
            case 8:  cms.sortedByPrice();     break;
            case 9:  cms.checkIn(); break;
            case 10: cms.serveNext();        break;
            case 11: cms.showQueue();         break;
            case 12: cms.undoLast();          break;
            case 13: cms.showHistory();       break;
            case 14: cms.statistics();        break;
            case 15: cms.loadSampleData();    break;
            case 16: cms.cancelBooking();     break;
        }
    }
    cout << "Goodbye!\n";
    return 0;
}
