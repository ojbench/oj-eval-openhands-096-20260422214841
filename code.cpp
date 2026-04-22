#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int v): val(v), left(nullptr), right(nullptr) {}
};

Node* build(const vector<int>& pre, int& idx) {
    if (idx >= (int)pre.size()) return nullptr;
    int v = pre[idx++];
    if (v == -1) return nullptr;
    Node* root = new Node(v);
    root->left = build(pre, idx);
    root->right = build(pre, idx);
    return root;
}

void dfs(Node* node, int parentVal, int depthVal, vector<int>& depth, vector<int>& parent) {
    if (!node) return;
    if (node->val >= 0 && node->val < (int)depth.size()) {
        depth[node->val] = depthVal;
        parent[node->val] = parentVal;
    }
    dfs(node->left, node->val, depthVal + 1, depth, parent);
    dfs(node->right, node->val, depthVal + 1, depth, parent);
}

void destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    if (!(cin >> q)) return 0;
    vector<pair<int,int>> queries;
    queries.reserve(q);
    for (int i = 0; i < q; ++i) {
        int x, y;
        cin >> x >> y;
        queries.emplace_back(x, y);
    }
    vector<int> pre;
    int x;
    while (cin >> x) pre.push_back(x);

    int idx = 0;
    Node* root = build(pre, idx);

    vector<int> depth(1001, -1), parent(1001, -1);
    dfs(root, -1, 0, depth, parent);

    for (auto [a,b] : queries) {
        bool ok = false;
        if (a >= 0 && a < (int)depth.size() && b >= 0 && b < (int)depth.size()) {
            if (depth[a] != -1 && depth[b] != -1) {
                ok = (depth[a] == depth[b]) && (parent[a] != -1) && (parent[b] != -1) && (parent[a] != parent[b]);
            }
        }
        cout << (ok ? 1 : 0) << "\n";
    }

    destroy(root);
    return 0;
}
