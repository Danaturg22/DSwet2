
#pragma once
#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <functional>

#include "wet2util.h"

template <typename T> class HashTable {
private:
    T* arr = nullptr;
    int* statusArr = nullptr;//to know the status of every cell in arr. 1=full, 0=empty, -1= deleted
    float lfactor;
    int arrSize;
    int arrCount;
    unsigned int privateHash(T key, int factor){return std::hash<int>{}(key.getKey()) % factor;}
    StatusType incSize();
    StatusType decSize();
    StatusType copyArr(T* newArr, int newArrSize);

public:
    HashTable() {
        arr = nullptr;
        statusArr = nullptr;
        arrSize = 0;
        arrCount = 0;
        lfactor = 0;
    }
    ~HashTable() {
        delete []arr;
        delete []statusArr;
    }
    int getSize(){return arrSize;}
    StatusType init(int size);
    StatusType insert(T& val);
    StatusType remove(T& val);
    StatusType joinTables(HashTable &other);
    T* find(T key);
};

template<typename T>
StatusType HashTable<T>::incSize() {
    T* tmpArr = nullptr;
    int tmpArrSize = arrSize*2;
    try {
        tmpArr = new T[tmpArrSize];
    }
    catch(std::bad_alloc) {
        return StatusType::ALLOCATION_ERROR;
    }
    return copyArr(tmpArr, tmpArrSize);
}

template<typename T>
StatusType HashTable<T>::decSize() {
    T* tmpArr = nullptr;
    int tmpArrSize = arrSize/2;
    if(tmpArrSize >= 1){
        try {
            tmpArr = new T[tmpArrSize];
        }
        catch(std::bad_alloc) {
            return StatusType::ALLOCATION_ERROR;
        }
        return copyArr(tmpArr, tmpArrSize);
    }
    return StatusType::SUCCESS;
}

template<typename T>
StatusType HashTable<T>::copyArr(T *newArr, int newArrSize) {
    int *newStatusArr = nullptr;
    try {
        newStatusArr = new int[newArrSize];
    }
    catch (std::bad_alloc) {
        return StatusType::ALLOCATION_ERROR;
    }
    for(int i = 0; i < newArrSize; i++) {
        newStatusArr[i] = 0;
    }
    int tmp = 0;
    for(int i = 0; i < arrSize; i++) {
        if(statusArr[i]==1) {
            tmp = privateHash(arr[i],newArrSize);
            while(newStatusArr[tmp] == 1) {
                tmp++;
                if(tmp >= newArrSize) {
                    tmp = 0;
                }
            }
            newArr[tmp] = arr[i];
            newStatusArr[tmp] = 1;
        }
    }
    delete []arr;
    delete []statusArr;
    arr = newArr;
    statusArr = newStatusArr;
    arrSize = newArrSize;
    lfactor = (float) arrCount/arrSize;
    return StatusType::SUCCESS;
}

template<typename T>
StatusType HashTable<T>::init(int size) {
    try {
        arrSize = size;
        arr = new T[arrSize];
        statusArr = new int[arrSize];
    }
    catch(std::bad_alloc) {
        return StatusType::ALLOCATION_ERROR;
    }
    for(int i = 0; i < arrSize; i++) {
        statusArr[i] = 0;
    }
    return StatusType::SUCCESS;
}

template<typename T>
StatusType HashTable<T>::insert(T& val) {
    if(find(val) == nullptr) {//verify no duplications
        int index = privateHash(val,arrSize);
        while (statusArr[index] == 1 && index < arrSize) {
            index++;
            if(index == arrSize) {
                index = 0;
            }
        }
        arr[index] = val;
        statusArr[index] = 1;
        arrCount++;
        lfactor = (float) arrCount/arrSize;
        if(lfactor >= 0.75) {
            return incSize();
        }
        return StatusType::SUCCESS;
    }
    return StatusType::FAILURE;
}

template<typename T>
StatusType HashTable<T>::remove(T& val) {
    T* tmp = find(val);
    if(tmp == nullptr) {
        return StatusType::FAILURE;
    }
    statusArr[tmp-arr] = -1;
    arrCount--;
    lfactor = (float) arrCount/arrSize;
    if(lfactor <= 0.25) {
        return decSize();
    }
    return StatusType::SUCCESS;
}

template<typename T>
StatusType HashTable<T>::joinTables(HashTable& other) {
    T tmp;
    StatusType status;
    for(int i = 0; i < other.getSize(); i++) {
        if(other.statusArr[i] == 1) {
            tmp = other.arr[i];
            status = this->insert(tmp);
            if(status != StatusType::SUCCESS) {
                return status;
            }
        }
    }
    return StatusType::SUCCESS;
}

template<typename T>
T* HashTable<T>::find(T key) {
    int index = privateHash(key, arrSize);
    int saveIndex = index;
    bool circle = false;
    while(statusArr[index] != 0) {
        if(statusArr[index] == 1 && arr[index].getKey() == key.getKey()) {
            return arr + index;
        }
        index++;
        if(index >= arrSize) {
            index = 0;
        }
        if(index == saveIndex) {
            circle = true;
            break;
        }
    }
    return nullptr;
}

#endif //HASHTABLE_H