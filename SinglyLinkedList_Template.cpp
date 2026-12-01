
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int x) {
        data = x;
        next = NULL;
    }
};

// DISPLAY LINKED LIST
void display(Node* head) {
    Node* curr = head;

    while (curr != NULL) {
        cout << curr->data << " -> ";
        curr = curr->next;
    }

    cout << "NULL\n";
}

// COUNT NODES
int countNodes(Node* head) {
    int cnt = 0;

    while (head != NULL) {
        cnt++;
        head = head->next;
    }

    return cnt;
}

// INSERT AT BEGINNING
void insertBeginning(Node*& head, int x) {
    Node* temp = new Node(x);

    temp->next = head;
    head = temp;
}

// INSERT AT END
void insertEnd(Node*& head, int x) {
    Node* temp = new Node(x);

    if (head == NULL) {
        head = temp;
        return;
    }

    Node* curr = head;

    while (curr->next != NULL)
        curr = curr->next;

    curr->next = temp;
}

// INSERT AT GIVEN POSITION (0-BASED)
void insertPosition(Node*& head, int x, int pos) {
    if (pos < 0 || pos > countNodes(head))
        return;

    if (pos == 0) {
        insertBeginning(head, x);
        return;
    }

    Node* curr = head;

    for (int i = 0; i < pos - 1; i++)
        curr = curr->next;

    Node* temp = new Node(x);

    temp->next = curr->next;
    curr->next = temp;
}

// DELETE FROM BEGINNING
void deleteBeginning(Node*& head) {
    if (head == NULL)
        return;

    Node* temp = head;
    head = head->next;

    delete temp;
}

// DELETE FROM END
void deleteEnd(Node*& head) {
    if (head == NULL)
        return;

    if (head->next == NULL) {
        delete head;
        head = NULL;
        return;
    }

    Node* curr = head;

    while (curr->next->next != NULL)
        curr = curr->next;

    delete curr->next;
    curr->next = NULL;
}

// DELETE A GIVEN VALUE (FIRST OCCURRENCE)
void deleteValue(Node*& head, int x) {
    if (head == NULL)
        return;

    if (head->data == x) {
        deleteBeginning(head);
        return;
    }

    Node* curr = head;

    while (curr->next != NULL && curr->next->data != x)
        curr = curr->next;

    if (curr->next == NULL)
        return;

    Node* temp = curr->next;
    curr->next = temp->next;

    delete temp;
}

// DELETE AT GIVEN POSITION (0-BASED)
void deletePosition(Node*& head, int pos) {
    if (pos < 0 || pos >= countNodes(head))
        return;

    if (pos == 0) {
        deleteBeginning(head);
        return;
    }

    Node* curr = head;

    for (int i = 0; i < pos - 1; i++)
        curr = curr->next;

    Node* temp = curr->next;
    curr->next = temp->next;

    delete temp;
}

// SEARCH AN ELEMENT
int search(Node* head, int x) {
    int pos = 0;

    while (head != NULL) {
        if (head->data == x)
            return pos;

        head = head->next;
        pos++;
    }

    return -1;
}

// REVERSE LINKED LIST
void reverseList(Node*& head) {
    Node* prev = NULL;
    Node* curr = head;

    while (curr != NULL) {
        Node* nextNode = curr->next;

        curr->next = prev;
        prev = curr;
        curr = nextNode;
    }

    head = prev;
}

// FIND MIDDLE NODE
Node* findMiddle(Node* head) {
    if (head == NULL)
        return NULL;

    Node* slow = head;
    Node* fast = head;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

// FIND NTH NODE FROM END (1-BASED)
Node* nthFromEnd(Node* head, int n) {
    Node* first = head;
    Node* second = head;

    for (int i = 0; i < n; i++) {
        if (first == NULL)
            return NULL;

        first = first->next;
    }

    while (first != NULL) {
        first = first->next;
        second = second->next;
    }

    return second;
}

// DETECT CYCLE USING FLOYD'S ALGORITHM
bool detectCycle(Node* head) {
    Node* slow = head;
    Node* fast = head;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
            return true;
    }

    return false;
}

// MAIN FUNCTION
int main() {
    Node* head = NULL;

    int n;
    cin >> n;

    // Create linked list by inserting at end.
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        insertEnd(head, x);
    }

    cout << "Linked List: ";
    display(head);

    cout << "Total Nodes: " << countNodes(head) << "\n";

    // Search example
    int x;
    cin >> x;

    int pos = search(head, x);

    if (pos == -1)
        cout << "Not Found\n";
    else
        cout << "Found at position: " << pos << "\n";

    // Reverse example
    reverseList(head);

    cout << "Reversed List: ";
    display(head);

    // Middle node
    Node* mid = findMiddle(head);

    if (mid != NULL)
        cout << "Middle Node: " << mid->data << "\n";

    return 0;
}

/*
IMPORTANT LINKED LIST CONCEPTS:

1. Node:
   Contains data and a pointer to the next node.

2. Head:
   Pointer to the first node.
   NULL means the list is empty.

3. Insert at beginning:
   New node points to the old head.
   Update head to the new node.

4. Insert at end:
   Traverse to the last node and attach the new node.

5. Delete:
   Change links to remove a node and free its memory.

6. Reverse:
   Uses three pointers: prev, curr and nextNode.

7. Middle node:
   Slow moves one step; fast moves two steps.
   When fast reaches the end, slow is at the middle.
   For an even number of nodes, returns the second middle.

8. Nth from end:
   Uses two pointers with a gap of n nodes.

9. Cycle detection:
   Floyd's slow and fast pointer algorithm.
   If both pointers meet, a cycle exists.

TIME COMPLEXITY:
- Insert at beginning: O(1)
- Insert at end: O(n)
- Insert at position: O(n)
- Delete at beginning: O(1)
- Delete at end: O(n)
- Delete by value: O(n)
- Search: O(n)
- Count nodes: O(n)
- Reverse: O(n)
- Find middle: O(n)
- Nth from end: O(n)
- Detect cycle: O(n)
*/
