#include "avl_tree.hpp"

#include <algorithm>

void AVLTree::update(Node* n) {
    n->height = 1 + std::max(height(n->left), height(n->right));
}

AVLTree::Node* AVLTree::rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    update(x);
    update(y);
    return y;
}

AVLTree::Node* AVLTree::rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    update(y);
    update(x);
    return x;
}

AVLTree::Node* AVLTree::insert(Node* n, const Post& post) {
    if (!n) return new Node(post);

    if (post.timestamp < n->post.timestamp)
        n->left = insert(n->left, post);
    else
        n->right = insert(n->right, post);

    update(n);

    if (balance(n) > 1) {
        if (balance(n->left) < 0) n->left = rotateLeft(n->left);  // left-right case
        return rotateRight(n);
    }
    if (balance(n) < -1) {
        if (balance(n->right) > 0) n->right = rotateRight(n->right);  // right-left case
        return rotateLeft(n);
    }
    return n;
}

// Reverse in-order walk that stops once `limit` posts are collected.
void AVLTree::collect(const Node* n, int limit, std::vector<std::string>& out) {
    if (!n) return;
    collect(n->right, limit, out);
    if (limit >= 0 && static_cast<int>(out.size()) >= limit) return;
    out.push_back(n->post.content);
    collect(n->left, limit, out);
}

std::vector<std::string> AVLTree::latest(int limit) const {
    std::vector<std::string> out;
    if (limit != 0) collect(root, limit, out);
    return out;
}

void AVLTree::destroy(Node* n) {
    if (!n) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}
