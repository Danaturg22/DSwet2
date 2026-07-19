
#pragma once
#ifndef UNIONFIND_H
#define UNIONFIND_H
#include "hashTable.h"

template <typename T> class UnionFind {
    struct Node {
        Node* parent;
        T val;
        int treeSize;
        Node(T val):val(val), parent(this), treeSize(1){}
        ~Node() = default;
        int getKey() {//we use the unionFind just for teams, their key is int
            return val->getKey();
        }
    };
    HashTable<Node> hash;
    int size{};
    Node* privateFind(Node* curr);
    Node* prePrivateFind(T val);
public:
    UnionFind() {
        size = 0;
    }
    StatusType init(int size) {
        this->size = size;
        return hash.init(size);
    }
    ~UnionFind() = default; //all the nodes saved in hash, no need to delete every one sepertly
    StatusType makeSet(T val) {
        Node tmp = Node(val);
        return hash.insert(tmp);
    }
    void unions(T val1, T val2);
    void orderdUnion(T val1, T val2);
    T find(T val);
};

template<typename T>
typename UnionFind<T>::Node* UnionFind<T>::privateFind(Node* curr) {
    if(curr->parent != curr) {
        curr->parent = privateFind(curr->parent);
    }
    return curr->parent;
}

template<typename T>
typename UnionFind<T>::Node * UnionFind<T>::prePrivateFind(T val) {
    Node* curr = hash.find(Node(val));
    if(curr == nullptr) {
        return nullptr;
    }
    if(curr->parent != curr) {
        curr->parent = privateFind(curr->parent);
    }
    return curr->parent;
}

template<typename T>
void UnionFind<T>::unions(T val1, T val2) {
    Node* base1 = this->prePrivateFind(val1);
    Node* base2 = this->prePrivateFind(val2);
    if(base1 != base2) {
        if(base1->treeSize >= base2->treeSize) {
            base2->parent = base1;
            base1->treeSize += base2->treeSize;
        }
        else{
            base1->parent = base2;
            base2->treeSize += base1->treeSize;
        }
    }
}

template<typename T>
void UnionFind<T>::orderdUnion(T val1, T val2) {
    Node* base1 = this->prePrivateFind(val1);
    Node* base2 = this->prePrivateFind(val2);
    if(base1 != base2) {
        base2->parent = base1;
        base1->treeSize += base2->treeSize;
    }
}

template<typename T>
T UnionFind<T>::find(T val) {
    return this->prePrivateFind(val)->val;
}

#endif //UNIONFIND_H
