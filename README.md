# Barber Salon Appointment Desk

A menu-driven C++ console application that manages customer bookings for a barber salon. It handles booking creation, editing, cancellation and deletion, a first-come-first-served waiting line for walk-in or checked-in customers, an undo history for recent changes, and simple reports such as revenue and sorting by price.

This project is a **CS212 – Data Structures** course project (Misr University for Science & Technology, College of Information Technology, Fall 2026–2027). All data structures are implemented manually. The only library used is `<iostream>`; `std::string`, `std::vector`, `std::stack`, `std::queue`, `std::list` and `std::map` are not used.

---

## Table of Contents

1. [Features](#features)
2. [Data Structures and Their Roles](#data-structures-and-their-roles)
3. [Project Structure](#project-structure)
4. [Requirements](#requirements)
5. [How to Compile and Run](#how-to-compile-and-run)
6. [Menu Reference](#menu-reference)
7. [Example Workflow](#example-workflow)
8. [Validation and Edge Cases](#validation-and-edge-cases)
9. [Complexity Analysis](#complexity-analysis)
10. [Limitations](#limitations)
11. [Authors](#authors)

---

## Features

- **Add booking**: create a booking with a unique numeric ID, customer name, phone number and service.
- **Edit booking**: change the name, phone or service of a booking that is not finished.
- **Delete booking**: permanently remove a booking from all four data structures.
- **Cancel booking**: mark a booking as cancelled and remove it from the waiting line, keeping the record.
- **Search by ID** using the BST (fast lookup).
- **Search by name** using a linear scan of the linked list (exact match, all matches are shown).
- **Display all bookings** from the linked list.
- **BST traversals**: inorder (sorted by ID) and preorder (shows the tree shape).
- **Sort by price** using bubble sort on a temporary array of pointers (the list itself is not changed).
- **Check-in** a customer into the waiting line (FIFO).
- **Serve next customer** from the front of the waiting line.
- **Show waiting line** with positions.
- **Undo last change** (LIFO) for edit, check-in, serve and cancel actions. Undo restores both the booking data and its position in the waiting line.
- **Show history** of recent changes.
- **Statistics**: counts by status, total revenue from finished services, queue size and history size.
- **Load sample data** for quick testing.

Services and prices (in EGP):

| # | Service       | Price |
|---|---------------|-------|
| 1 | Haircut       | 100   |
| 2 | Beard Trim    | 50    |
| 3 | Hair + Beard  | 130   |
| 4 | Hair Dye      | 200   |

---

## Data Structures and Their Roles

The four structures are connected in one integrated application. They are not isolated demonstrations: every booking lives in the linked list, is indexed by the BST, can wait in the queue, and can be undone through the stack.

| Structure | Implementation | Role in the system | Why it fits |
|-----------|----------------|--------------------|-------------|
| **Singly Linked List** (`BookingList`) | Node-based, with head and tail pointers | Master storage of all booking records | Records can grow without a fixed limit. The tail pointer makes appending O(1). Traversal supports display, name search, statistics and sorting. |
| **Binary Search Tree** (`BookingBST`) | Node-based; each node stores the booking ID and a pointer into the linked list | Index for finding a booking by its unique ID | Keys are unique integers, so a BST gives average O(log n) search, insert and delete. Inorder traversal gives IDs in sorted order. |
| **Queue** (`WaitingQueue`) | Circular array of 50 booking IDs | Waiting line for customers who checked in (FIFO) | First-come-first-served order is exactly what a queue provides. The circular array reuses freed slots without shifting items. |
| **Stack** (`ChangeStack`) | Array of 50 `Change` records | Undo history for recent changes (LIFO) | The most recent change must be undone first. Each record stores a copy of the booking before the change and its queue position. |

### Integration between the structures

- **Linked list + BST**: the BST node stores a pointer to the list node. Searching by ID goes through the BST and then reads the record directly, without scanning the list.
- **Queue + linked list**: the queue stores only IDs. The actual customer details are looked up through the BST when the queue is displayed or served.
- **Stack + queue**: each undo record stores the queue position of the booking at the time of the change. Undoing a check-in, serve or cancel puts the customer back at the same position.
- **Deletion** removes the booking from the queue, the history, the BST and the linked list, in that order, so all indexes stay consistent.

---

## Project Structure

```
CS212_Salon_Appointment/
├── README.md                 (this file)
├── Source_Code/
│   └── main.cpp              (the whole application)
├── Report/
│   └── project_report.pdf    (to be added by the team)
├── Screenshots/              (labeled screenshots of execution)
└── Tests/                    (test cases and optional sample input)
```

The source is currently in a single file, `main.cpp`. All classes (`BookingList`, `BookingBST`, `WaitingQueue`, `ChangeStack`, `SalonSystem`) and the menu are defined in that file.

---

## Requirements

- A C++ compiler with C++11 support or newer, for example:
  - `g++` (GCC 4.8 or newer) on Linux or macOS
  - MinGW-w64 `g++` or Visual Studio (Developer Command Prompt) on Windows
- No external libraries are needed.

---

## How to Compile and Run

### Linux / macOS

```bash
cd Source_Code
g++ -std=c++11 -Wall -Wextra -o salon main.cpp
./salon
```

### Windows (MinGW)

```bat
cd Source_Code
g++ -std=c++11 -Wall -Wextra -o salon.exe main.cpp
salon.exe
```

### Windows (Visual Studio Developer Command Prompt)

```bat
cd Source_Code
cl /EHsc /std:c++14 main.cpp
main.exe
```

To try the program quickly, choose option **15** (Load sample data) from the menu. It adds five bookings with IDs 20, 30, 40, 50 and 70.

---

## Menu Reference

```
============== Barber Salon System ==============
 Bookings (Linked List + BST)
   1) Add booking              2) Edit booking
   3) Delete booking           4) Search by ID (BST)
   5) Search by name           6) Display all (List)
   7) BST traversals           8) Sort by price
 Waiting line (Queue)
   9) Customer check-in       10) Serve next customer
  11) Show waiting line       16) Cancel booking
 Changes (Stack)
  12) Undo last change        13) Show history
 Other
  14) Statistics              15) Load sample data
   0) Exit
```

Invalid menu choices and invalid numbers are rejected with a message, and the menu is shown again. The program never crashes on bad input.

---

## Example Workflow

1. Choose **15** to load sample data.
2. Choose **9** and enter ID `50` (Mahmoud) to check him in. He is added to the waiting line.
3. Choose **9** and enter ID `30` (Ali) to check him in. He is second in line.
4. Choose **11** to see the waiting line.
5. Choose **10** to serve the next customer. Mahmoud becomes **Done**.
6. Choose **12** to undo the last change. Mahmoud is back in the waiting line at position 1 and his status returns to **Waiting**.
7. Choose **14** to see statistics and revenue.

This workflow crosses all four structures: the linked list stores the status, the BST finds the booking, the queue keeps the order, and the stack records each change for undo.

---

## Validation and Edge Cases

| Situation | Behavior |
|-----------|----------|
| Non-numeric or out-of-range menu input | "Invalid input" message, input is requested again |
| Empty name or phone | "This field cannot be empty" message |
| Text longer than 60 characters | "Text is too long" message |
| Duplicate booking ID | "Error: ID already exists" message |
| Search for a non-existent ID | "No booking with ID ..." message |
| Operations on an empty list or BST | "No bookings yet" message |
| Serve when the waiting line is empty | "No customers are waiting" message |
| Check-in when the waiting line is full (50) | "The waiting line is full" message |
| Check-in of a customer already waiting | "This customer is already waiting" message |
| Edit of a finished booking | Rejected with a message |
| Cancel of a finished or cancelled booking | Rejected with a message |
| Undo with empty history | "Nothing to undo" message |
| Undo that would re-queue a customer when the line is full | "Cannot undo now" message, the change stays in history (defensive check; it cannot be reached through normal steps, because the newest change is always the one undone) |
| Undo history full (50 entries) | The oldest entry is dropped to make room |
| Deleting a booking | Its queue entry and history entries are removed too, so no dangling references remain |

---

## Complexity Analysis

Let `n` be the number of bookings and `q` the number of customers in the waiting line (`q ≤ 50`). `h` is the number of undo records (`h ≤ 50`).

### Linked list (`BookingList`)

| Operation | Time | Notes |
|-----------|------|-------|
| Insert at end | O(1) | Tail pointer |
| Remove by ID | O(n) | Need to find the previous node |
| Search by name | O(n) | Linear scan; all matches printed |
| Display / statistics / revenue | O(n) | Full traversal |

### Binary search tree (`BookingBST`)

| Operation | Average | Worst | Notes |
|-----------|---------|-------|-------|
| Insert | O(log n) | O(n) | Worst case when IDs are inserted in sorted order |
| Search by ID | O(log n) | O(n) | Iterative search |
| Remove by ID | O(log n) | O(n) | Uses the inorder successor for two-child nodes |
| Inorder / preorder traversal | O(n) | O(n) | Visits every node |

### Waiting queue (`WaitingQueue`)

| Operation | Time |
|-----------|------|
| Enqueue / dequeue / front / isEmpty / size | O(1) |
| Position of an ID, remove by ID, insert at position | O(q) |

### Undo stack (`ChangeStack`)

| Operation | Time | Notes |
|-----------|------|-------|
| Push | O(1) | O(h) only when full, because the oldest entry is shifted out |
| Pop / top / isEmpty / size | O(1) | |
| Remove history of one booking | O(h) | |

### Sorting by price (bubble sort)

- Time: O(n²) in the worst case; O(n) when the array is already sorted, because the early-exit flag stops the loop.
- Extra space: O(n) for the array of pointers. The linked list is not modified.
- Bubble sort was chosen because it is one of the course algorithms and is simple to explain. For the small number of bookings in a single salon, its cost is acceptable. Merge sort or quicksort would be better for large data sets.

### Major user operations

| Action | Cost |
|--------|------|
| Add booking | O(log n) for the duplicate check and BST insert, O(1) for the list append |
| Search by ID | O(log n) average |
| Delete booking | O(log n) for BST, O(n) for the list, O(q + h) for queue and history cleanup |
| Check-in / serve | O(log n) to find the booking, O(1) for queue operations |
| Undo | O(log n) to find the booking, O(q) if the queue position must be restored |

---

## Limitations

1. **No persistence**: all data is kept in memory. Everything is lost when the program exits. Saving to and loading from a file would be a natural improvement.
2. **Unbalanced BST**: the BST is not balanced (no AVL or Red-Black rotations). If IDs are inserted in increasing order, the tree becomes a linked chain and operations degrade to O(n). An AVL tree would fix this.
3. **Fixed capacities**: the waiting line holds at most 50 customers and the undo history keeps at most 50 changes. Older undo records are silently dropped when the stack is full.
4. **Undo does not cover adding or deleting bookings**: only edit, check-in, serve and cancel can be undone. Deleting a booking also removes its undo history.
5. **Exact-match name search**: searching by name only finds exact matches (case-sensitive), not partial matches.
6. **Single-user console**: there is no concurrency control and no login.
7. **Bubble sort** is O(n²) and would not scale to very large data sets.
8. **Fixed service list**: services and prices are constants in the source code and cannot be changed at run time.
9. **Cancelled bookings can be checked in**: the check-in function does not block bookings whose status is Cancelled, so a cancelled booking can return to the waiting line.

### Possible improvements

- Save and load bookings from a text or binary file.
- Replace the BST with an AVL tree to guarantee O(log n) operations.
- Use a dynamic (linked-node) queue to remove the 50-customer limit.
- Add undo for add and delete operations.
- Add partial and case-insensitive name search.
- Use merge sort or quicksort for sorting by price.

---

## Authors

| Member | University ID | Responsibilities |
|--------|---------------|------------------|
| Youmna Hamdy Abdelazeem | 200069064 | Queue |
| Malak Ahmed Rabie | 200069001 | Linked List |
| Toqa Ayman Zinihom | 200067797 | Stack |
| Ziad Tamer Abdullatif | 200069204 | Menu, sorting, testing, integration |
| Zakarai Hamza Zakarai | 200078212 | BST |

Registered CS212 practical section: 7234

---

*Course: CS212 – Data Structures. Project title: Barber Salon Appointment Desk (Project Idea 27).*
