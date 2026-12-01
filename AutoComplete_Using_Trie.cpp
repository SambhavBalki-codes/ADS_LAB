
#include <bits/stdc++.h>
using namespace std;

struct Node {
    Node* child[26];
    bool end;

    Node() {
        for(int i = 0; i < 26; i++)
            child[i] = NULL;
        end = false;
    }
};

Node* root = new Node();

// Insert a word into Trie
void insert(string s) {
    Node* curr = root;

    for(char c : s) {
        int x = c - 'a';

        if(curr->child[x] == NULL)
            curr->child[x] = new Node();

        curr = curr->child[x];
    }

    curr->end = true;
}

// Search a complete word
bool search(string s) {
    Node* curr = root;

    for(char c : s) {
        int x = c - 'a';

        if(curr->child[x] == NULL)
            return false;

        curr = curr->child[x];
    }

    return curr->end;
}

// Find all words having the given prefix
void suggestions(Node* curr, string s, vector<string>& ans) {
    if(curr->end)
        ans.push_back(s);

    for(int i = 0; i < 26; i++) {
        if(curr->child[i] != NULL) {
            suggestions(curr->child[i], s + char('a' + i), ans);
        }
    }
}

// Autocomplete function
void autocomplete(string prefix) {
    Node* curr = root;

    for(char c : prefix) {
        int x = c - 'a';

        if(curr->child[x] == NULL) {
            cout << "No suggestions found\n";
            return;
        }

        curr = curr->child[x];
    }

    vector<string> ans;
    suggestions(curr, prefix, ans);

    if(ans.empty()) {
        cout << "No suggestions found\n";
        return;
    }

    for(string s : ans)
        cout << s << " ";

    cout << "\n";
}

int main() {
    int n;
    cin >> n;

    for(int i = 0; i < n; i++) {
        string s;
        cin >> s;
        insert(s);
    }

    int q;
    cin >> q;

    while(q--) {
        string prefix;
        cin >> prefix;

        cout << "Suggestions for " << prefix << ": ";
        autocomplete(prefix);
    }

    return 0;
}

// SAMPLE INPUT
// 6
// apple
// app
// application
// apply
// banana
// bat
// 3
// app
// ba
// cat


// SAMPLE OUTPUT
// Suggestions for app: app apple application apply
// Suggestions for ba: banana bat
// Suggestions for cat: No suggestions found