
#include <bits/stdc++.h>
using namespace std;

struct Node {
    Node* child[26];
    bool end;
    int pass;

    Node() {
        for (int i = 0; i < 26; i++)
            child[i] = NULL;

        end = false;
        pass = 0;
    }
};

// Inserts a Word into Trie
void insert(Node* root, string s) {
    Node* curr = root;

    for (int i = 0; i < s.length(); i++) {
        int x = s[i] - 'a';

        if (curr->child[x] == NULL)
            curr->child[x] = new Node();

        curr = curr->child[x];
        curr->pass++;
    }

    curr->end = true;
}

// Searches for a Complete Word
bool search(Node* root, string s) {
    Node* curr = root;

    for (int i = 0; i < s.length(); i++) {
        int x = s[i] - 'a';

        if (curr->child[x] == NULL)
            return false;

        curr = curr->child[x];
    }

    return curr->end;
}

// Checks Whether a Prefix Exists
bool startsWith(Node* root, string s) {
    Node* curr = root;

    for (int i = 0; i < s.length(); i++) {
        int x = s[i] - 'a';

        if (curr->child[x] == NULL)
            return false;

        curr = curr->child[x];
    }

    return curr->pass > 0;
}

// Counts Words Having a Given Prefix
int countPrefix(Node* root, string s) {
    Node* curr = root;

    for (int i = 0; i < s.length(); i++) {
        int x = s[i] - 'a';

        if (curr->child[x] == NULL)
            return 0;

        curr = curr->child[x];
    }

    return curr->pass;
}

// Counts Total Trie Nodes Excluding Root
int countNodes(Node* root) {
    if (root == NULL) return 0;

    int ans = 0;

    for (int i = 0; i < 26; i++) {
        if (root->child[i] != NULL)
            ans += 1 + countNodes(root->child[i]);
    }

    return ans;
}

// Deletes a Word and Frees Unshared Nodes
bool deleteWord(Node* root, string s, int i = 0) {
    if (i == s.length()) {
        if (!root->end)
            return false;

        root->end = false;
        root->pass--;
        return true;
    }

    int x = s[i] - 'a';

    if (root->child[x] == NULL)
        return false;

    bool deleted = deleteWord(root->child[x], s, i + 1);

    if (!deleted)
        return false;

    root->child[x]->pass--;

    if (root->child[x]->pass == 0) {
        delete root->child[x];
        root->child[x] = NULL;
    }

    return true;
}

// Finds Longest Common Prefix
string longestCommonPrefix(Node* root) {
    string ans = "";
    Node* curr = root;

    while (!curr->end) {
        int count = 0;
        int index = -1;

        for (int i = 0; i < 26; i++) {
            if (curr->child[i] != NULL) {
                count++;
                index = i;
            }
        }

        if (count != 1)
            break;

        ans += char('a' + index);
        curr = curr->child[index];
    }

    return ans;
}

// Main Function
int main() {
    int n;
    cin >> n;

    Node* root = new Node();

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(root, s);
    }

    int q;
    cin >> q;

    while (q--) {
        string s;
        cin >> s;

        cout << s << ": "
             << (search(root, s) ? "Found" : "Not Found")
             << endl;
    }

    return 0;
}
