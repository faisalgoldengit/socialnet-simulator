#ifndef AVL_TREE_HPP
#define AVL_TREE_HPP

#include <string>
#include <vector>

struct Post {
    std::string content;
    long long timestamp;
};

// AVL tree of posts, keyed by creation time.
class AVLTree {
public:
    AVLTree() : root(nullptr) {}
    ~AVLTree() { destroy(root); }
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    void insert(const Post& post) { root = insert(root, post); }

    // Contents of the latest `limit` posts, newest first. -1 means all.
    std::vector<std::string> latest(int limit) const;

private:
    struct Node {
        Post post;
        Node* left;
        Node* right;
        int height;
        explicit Node(const Post& p) : post(p), left(nullptr), right(nullptr), height(1) {}
    };

    Node* root;

    static int height(const Node* n) { return n ? n->height : 0; }
    static int balance(const Node* n) { return height(n->left) - height(n->right); }
    static void update(Node* n);
    static Node* rotateLeft(Node* x);
    static Node* rotateRight(Node* y);
    static Node* insert(Node* n, const Post& post);
    static void collect(const Node* n, int limit, std::vector<std::string>& out);
    static void destroy(Node* n);
};

#endif
