
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;

    Node(int x) {
        data = x;
        prev = NULL;
        next = NULL;
    }
};

// FORWARD TRAVERSAL
void displayForward(Node* head) {
    Node* curr = head;

    while (curr != NULL) {
        cout << curr->data << " <-> ";
        curr = curr->next;
    }

    cout << "NULL\n";
}

// BACKWARD TRAVERSAL
void displayBackward(Node* head) {
    if (head == NULL)
        return;

    Node* curr = head;

    // Reach the last node.
    while (curr->next != NULL)
        curr = curr->next;

    // Traverse using prev pointers.
    while (curr != NULL) {
        cout << curr->data << " <-> ";
        curr = curr->prev;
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

    if (head != NULL)
        head->prev = temp;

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
    temp->prev = curr;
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
    temp->prev = curr;

    if (curr->next != NULL)
        curr->next->prev = temp;

    curr->next = temp;
}

// DELETE FROM BEGINNING
void deleteBeginning(Node*& head) {
    if (head == NULL)
        return;

    Node* temp = head;
    head = head->next;

    if (head != NULL)
        head->prev = NULL;

    delete temp;
}

// DELETE FROM END
void deleteEnd(Node*& head) {
    if (head == NULL)
        return;

    Node* curr = head;

    if (curr->next == NULL) {
        delete curr;
        head = NULL;
        return;
    }

    while (curr->next != NULL)
        curr = curr->next;

    curr->prev->next = NULL;

    delete curr;
}

// DELETE A GIVEN VALUE (FIRST OCCURRENCE)
void deleteValue(Node*& head, int x) {
    if (head == NULL)
        return;

    Node* curr = head;

    while (curr != NULL && curr->data != x)
        curr = curr->next;

    if (curr == NULL)
        return;

    if (curr == head)
        head = curr->next;
    else
        curr->prev->next = curr->next;

    if (curr->next != NULL)
        curr->next->prev = curr->prev;

    delete curr;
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

    for (int i = 0; i < pos; i++)
        curr = curr->next;

    curr->prev->next = curr->next;

    if (curr->next != NULL)
        curr->next->prev = curr->prev;

    delete curr;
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

// REVERSE DOUBLY LINKED LIST
void reverseList(Node*& head) {
    Node* curr = head;
    Node* temp = NULL;

    while (curr != NULL) {
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;

        curr = curr->prev;
    }

    if (temp != NULL)
        head = temp->prev;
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

    cout << "Forward: ";
    displayForward(head);

    cout << "Backward: ";
    displayBackward(head);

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
    displayForward(head);

    return 0;
}

/*
IMPORTANT DOUBLY LINKED LIST CONCEPTS:

1. Node:
   Contains data, prev pointer and next pointer.

2. Prev:
   Points to the previous node.

3. Next:
   Points to the next node.

4. Head:
   Points to the first node.
   head->prev is always NULL.

5. Last node:
   Its next pointer is NULL.

6. Insertion:
   Update both prev and next pointers.

7. Deletion:
   Connect the previous and next nodes before
   freeing the deleted node.

8. Forward traversal:
   Uses next pointer.

9. Backward traversal:
   First reach the last node, then use prev pointer.

10. Reverse:
    Swap prev and next pointers of every node.

11. Advantage:
    Supports traversal in both directions.
    Deletion is easier when the node pointer is known.

12. Disadvantage:
    Requires extra memory for the prev pointer.

TIME COMPLEXITY:
- Insert at beginning: O(1)
- Insert at end: O(n)
- Insert at position: O(n)
- Delete at beginning: O(1)
- Delete at end: O(n)
- Delete by value: O(n)
- Search: O(n)
- Count nodes: O(n)
- Forward traversal: O(n)
- Backward traversal: O(n)
- Reverse: O(n)
- Find middle: O(n)
*/
