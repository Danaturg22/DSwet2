//
// Created by User on 13/07/2026.
//
#pragma once
#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <functional>

#include "wet2util.h"

#endif //HASHTABLE_H

template <typename T> class HashTable {
private:
    T* arr = nullptr;
    int factor = 97;//guess we won't have more contestents
    int arrSize;
    int arrCount;
    int privateHash(T key){return std::hash(key)%factor;}
    void incSize();
    void decSize();
    void copyArr();
    int refactor();

public:
    HashTable() {
        arr = null;
        arrSize = factor;
        arrCount = 0;
    }
    ~HashTable() {
        delete arr;
    }
    StatusType init(int size);
    void insert(T& val);
    void remove(T& val);
    T* find(int index);
};


template<typename T>
StatusType HashTable<T>::init(int size) {
    try {
        arrSize = size;
        arr = new T[arrSize];
    }
    catch(std::bad_alloc) {
        return StatusType::ALLOCATION_ERROR;
    }
}

template<typename T>
void HashTable<T>::insert(T &val) {
    int index = T.getKey()%factor;


    if(arrCount >= arrSize) {
        incSize();
    }
}
