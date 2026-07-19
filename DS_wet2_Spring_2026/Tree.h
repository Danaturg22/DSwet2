#pragma once
#ifndef AVL_BST_H
#define AVL_BST_H
#include "wet2util.h"

template<typename T>
class AVL_BST {
    struct Node{
        T key;
        Node* left;
        Node* right;
        Node* parent;
        int height;
        int rank;       //extensions to rank tree

        Node(const T& key) :key(key), left(nullptr),
                            right(nullptr), parent(nullptr), height(1), rank(1) {}
    };
    Node* root;
    int treeSize;
    /*
    bool isExistPrivate(Node* runner, const T& key);
    Node* insertNoLimits(Node* runner, const T& key);
    void deleteTree(Node* node);
    void updateHeight(Node* node);
    int getHeight(Node* node);
    int balanceFactor(Node* node);
    Node* leftRotation(Node* node);
    Node* rightRotation(Node* node);
    Node* balance(Node* node);
    void swapNodeData(Node* source, Node* dest);
    bool removePrivate(Node* runner, const T& key);
    */

public:
    AVL_BST() : root(nullptr), treeSize(0) {
    }

    ~AVL_BST(){
        deleteTree(root);
    }

    bool isExist(const T& key) const {
        return find(key) != nullptr;
    }

    T* find(const T& key) const {
        Node* node =  findPrivate(root, key);
        if(node == nullptr) {
            return nullptr;
        }
        return &(node->key); //return the found key address (pointer)
    }

    bool insert(const T& key){
        if (isExist(key)){
            return false;     //already exists
        }
        root = insertNoLimits(root, key);
        treeSize++;
        return true;
    }

    bool remove(const T& key){
        if (!isExist(key)){
            return false;     //doesn't exist
        }
        root = removePrivate(root, key);
        treeSize--;
        return true;
    }
    int getSize() {
        return treeSize;
    }

    Node* getRoot() const { return root; }
    T* getSuccessor(const T& key) const {
        Node* current = root;
        Node* successor = nullptr;
        while(current!= nullptr) {
            if(key < current->key) {
                successor = current;
                current = current->left;
            }
            else {
                current= current->right;
            }
        }
        if(successor != nullptr) {
            return &(successor->key);
        }
        return nullptr;
    }

    T* getPrev(const T& key) const {
        Node* current = root;
        Node* prev = nullptr;
        while(current!= nullptr) {
            if(key > current->key) {
                prev = current;
                current = current->right;
            }
            else {
                current= current->left;
            }
        }
        if(prev != nullptr) {
            return &(prev->key);
        }
        return nullptr;
    }
    void treeToArray(Node* node, T* arr, int& index) {
        if(node == nullptr) {
            return;
        }
        treeToArray(node->left, arr, index);
        arr[index++] = node->key;
        treeToArray(node->right, arr, index);
    }
void deleteAll() {
        deleteTree(root);
        root = nullptr;
    }
void setSize(int size) {
    this->treeSize = size;
}

void setRoot(Node* newRoot) {
    this->root = newRoot;
}

//whoever calls need to delete[] mergedArrays
    static  T* mergeArrays(T* fArr, int fSize, T* sArr, int sSize ) {
        T* mergedArray = new T[fSize+sSize];
        if(fSize == 0 && sSize == 0) {
            return nullptr;
        }
        int i=0; //runner for first array
        int j=0; //runner for second array
        int k=0; //runner for merged array
        while(i<fSize && j<sSize) {
            if(fArr[i] < sArr[j]) {
                mergedArray[k] = fArr[i];
                i++;
            }
            else {
                mergedArray[k] = sArr[j];
                j++;
            }
            k++;
        }
        while(i<fSize) {
            mergedArray[k] = fArr[i];
            i++;
            k++;
        }
        while(j<sSize) {
            mergedArray[k] = sArr[j];
            j++;
            k++;
        }
        return mergedArray;
    }

Node* buildFromArray(T* arr, int startIndex, int endIndex, Node* parent) {
        if(startIndex > endIndex) {
            return nullptr;
        }
        int newRootIndex = (startIndex+endIndex)/2;
        Node* newRoot = new Node(arr[newRootIndex]);
        newRoot->parent = parent;
        newRoot->left = buildFromArray(arr, startIndex, newRootIndex-1, newRoot);
        newRoot->right = buildFromArray(arr, newRootIndex+1, endIndex, newRoot);
        updateHeight(newRoot);
        updateRank(newRoot);
        return newRoot;
    }


StatusType mergeTree(AVL_BST<T>* other) {
        if(other == nullptr || other->getSize() == 0) {
            return StatusType::SUCCESS;
        }
        int thisSize = this->getSize();
        int otherSize = other->getSize();
        T* arrThis = nullptr;
        T* arrOther = nullptr;
        T* merged = nullptr;
        try {
            arrThis = new T[thisSize];
            arrOther = new T[otherSize];
            int thisIndex = 0;
            int otherIndex = 0;
            this->treeToArray(this->root,arrThis, thisIndex);
            other->treeToArray(other->root,arrOther, otherIndex);
            merged = mergeArrays(arrThis, thisSize, arrOther, otherSize);
            Node* tempRoot = this->buildFromArray(merged, 0, thisSize+otherSize-1, nullptr);
            this->deleteAll();             //maybe add check for null
            this->setRoot(tempRoot);
            this->setSize(thisSize + otherSize);

            delete[] arrThis;
            delete[] arrOther;
            delete[] merged;
            return StatusType::SUCCESS;
        }
        catch (const std::bad_alloc&){
            delete[] arrThis;
            delete[] arrOther;
            delete[] merged;
            return StatusType::ALLOCATION_ERROR;
        }
    }

    Node* keyByRank(int index) {
        return keyByRankPrivate(index, root);
    }






private:
    //private functions
    int getRank(Node* node) {
        if(node == nullptr) {
            return 0;
        }
        return node->rank;
    }

    Node* keyByRankPrivate(int index, Node* runner) {
        if (runner == nullptr) {
            return nullptr;
        }
        if (getRank(runner->left)+1 == index) {
            return runner;
        }
        if (getRank(runner->left) >= index) {     //if index is smaller than one of the nodes in the left subTree have the requested rank
            return keyByRankPrivate(index, runner->left);
        }
        else {
            return keyByRankPrivate(index - (getRank(runner->left) + 1), runner->right);
        }
    }



    Node* findPrivate(Node* runner, const T& key) const {
        if(runner == nullptr){
            return nullptr;
        }
        if(runner->key == key){
            return runner;
        }
        if(runner->key > key){
            return findPrivate(runner->left, key);
        }else{
            return findPrivate(runner->right, key);
        }
    }
    Node* insertNoLimits(Node* runner, const T& key){
        if(runner == nullptr){
            return new Node(key);
        }
        if(runner->key > key){
            runner->left = insertNoLimits(runner->left, key);
            runner->left->parent = runner;
        }else{
            runner->right = insertNoLimits(runner->right, key);
            runner->right->parent = runner;
        }
        Node* newRoot = balance(runner);
        updateRank(newRoot);
        return newRoot;
    }
    /*       for now, we will copy the key in remove func, because swapping is more
     *       complicated than that (we need to think about parents
     *       pointers swaps and so....)
    void swapNodeData(Node* source, Node* dest){
        T temp = source->key;
        source->key = dest->key;
        dest->key = temp;
    }
    */

    Node* removePrivate(Node* runner, const T& key){
        if(runner == nullptr){
            return runner;
        }
        if(key < runner->key){
            runner->left = removePrivate(runner->left, key);
        }
        else if(key > runner->key){
            runner->right = removePrivate(runner->right, key);
        }
        else{                       //key is equal to current node
            Node* parent = runner->parent;
            if(runner->left == nullptr || runner->right == nullptr){            //max one child
                Node* temp = runner->left;
                if(temp == nullptr){            //temp points to the existing child
                    temp = runner->right;
                }
                if(temp == nullptr){            //no existing child
                    if(parent != nullptr){          //if there is a father we link him
                        if(parent->left == runner){
                            parent-> left = nullptr;
                        }
                        else{
                            parent-> right = nullptr;
                        }
                    }
                    delete runner;
                    runner = nullptr;  //runner points to null to return at the end
                }
                else{
                    if(parent != nullptr){          //if there is a father we link him to temp
                        if(parent->left == runner){
                            parent-> left = temp;
                        }
                        else{
                            parent-> right = temp;
                        }
                        temp->parent = parent;
                    }
                    else{                           //if there is no father, temp will be the new root
                        temp->parent = nullptr;
                    }
                    delete runner;
                    runner = temp;          //runner points to temp to return at the end
                }
            }
            else{                        //two children, we will find lowest node in right subtree and replace runner with it
                Node* temp = runner->right;
                while(temp->left != nullptr) {
                    temp = temp->left;
                }                        //at this point temp holds the smallest node that is bigger than runner
                bool isRunnerParent = (temp->parent == runner);  //if runner is temp's parent
                Node* tempParent = temp->parent;
                Node* tempRight = temp->right;
                Node* parentNode = runner->parent;

                if(!isRunnerParent){        //we need to disconnect first
                    tempParent->left = tempRight;
                    if(tempRight != nullptr){
                        tempRight->parent = tempParent;
                    }
                    temp->right = runner->right;
                    if(temp->right != nullptr){
                        temp->right->parent = temp;
                    }
                }
                temp->left = runner->left;      //temp doesnt have left child
                if(temp->left != nullptr){
                    temp->left->parent = temp;
                }
                temp->parent = parentNode;          //linking temp instead of runner
                if(parentNode != nullptr){
                    if(parentNode->left == runner){
                        parentNode->left = temp;
                    }
                    else{
                        parentNode->right = temp;
                    }
                }

                delete runner;      //free memory

                if(!isRunnerParent){        //we have lost child where temp used to be
                    Node* node = tempParent;
                    while(node != nullptr && node != temp){
                        Node* nextUp = node->parent;
                        balance(node);
                        updateRank(node);
                        node = nextUp;
                    }
                }

                runner = balance(temp);
            }
        }
        if(runner == nullptr){
            return runner;
        }
        updateHeight(runner);
        updateRank(runner);
        return balance(runner); //if we deleted node we need to balance the tree.
    }


    void deleteTree(Node* node){
        if(node == nullptr){
            return;
        }
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }



    int getHeight(Node* node) const{
        if(node == nullptr){
            return 0;
        }
        return node->height;
    }

    void updateHeight(Node* node){
        if(node == nullptr){
            return;
        }
        if(getHeight(node->left) > getHeight(node->right)){
            node->height= 1+ getHeight(node->left) ;
        } else{
            node->height= 1+ getHeight(node->right);
        }
    }

    int balanceFactor(Node* node) const {
        if(node == nullptr){
            return 0;
        }
        return getHeight(node->left)-getHeight(node->right);
    }

    Node* leftRotation(Node* node){ //when the tree is heavy on the right side
        Node* newRoot = node->right;  //right node will be the new root
        node->right= newRoot->left;  //linking the newroot left to old root right
        if(newRoot->left != nullptr){
            newRoot->left->parent = node;  //if newroot used to have left kids, we give the kids node as a new parent
        }
        newRoot->parent=node->parent; //saving node parent as the new root parent
        if(newRoot->parent != nullptr){ //if there is a parent, we will link it to point newroot
            if(newRoot->parent->left == node){
                newRoot->parent->left = newRoot;
            }else{
                newRoot->parent->right = newRoot;
            }
        }
        node->parent=newRoot;   //newroot will now be node parent
        newRoot->left=node;  //linking node to newroot's left
        updateHeight(node);
        updateHeight(newRoot);
        updateRank(node);
        updateRank(newRoot);

        return newRoot;
    }

    Node* rightRotation(Node* node){
        Node* newRoot = node->left;
        node->left = newRoot->right;
        if(newRoot->right != nullptr){
            newRoot->right->parent = node;
        }
        newRoot-> right = node;
        newRoot->parent=node->parent;
        if(newRoot->parent != nullptr){
            if(newRoot->parent->left == node){
                newRoot->parent->left = newRoot;
            }else{
                newRoot->parent->right = newRoot;
            }
        }
        node->parent = newRoot;
        updateHeight(node);
        updateHeight(newRoot);
        updateRank(node);
        updateRank(newRoot);

        return newRoot;
    }

    Node* balance(Node* node){
        updateHeight(node); //makes sure we balance according to right data
        int bFactor = balanceFactor(node);
        if(bFactor>1){ //left is longer and we need right rotation
            if(balanceFactor(node->left)<0){ //we need left-right fix
                node->left = leftRotation(node->left); //we rotate the left subtree - left
            }
            return rightRotation(node);          //in this point we are left with left left tree, so we rotate right
        }

        if(bFactor< -1){ //right is longer and we need left rotation
            if(balanceFactor(node->right)>0){ //we need right-left fix
                node->right = rightRotation(node->right); //we rotate the right subtree - right
            }
            return leftRotation(node);          //in this point we are left with a right right tree, so we rotate left
        }
        return node; //else - balanced
    }

    void updateRank(Node* node) {           //complexity = O(1)
        if(node == nullptr) {
            return;
        }
        int leftRank = (node->left == nullptr) ? 0 : node->left->rank;
        int rightRank = (node->right == nullptr) ? 0 : node->right->rank;
        int nodeRank = leftRank + rightRank + 1;
        node->rank = nodeRank;
    }

};


#endif // AVL_BST_H