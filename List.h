#ifndef LIST_H
#define LIST_H
#include <iostream>
#include <string>

template <class keyType, class dataType>
class List {
public:
    List();
    ~List();
    bool listIsEmpty();
    bool curIsEmpty();
    void toFirst();
    bool atFirst();
    void advance();
    void toEnd();
    bool atEnd();
    int listSize();
    void updateData(dataType data);
    void retrieveData(dataType &data);
    keyType retrieveKey();
    void insertFirst(keyType key, dataType data);
    void insertAfter(keyType key, dataType data);
    void insertBefore(keyType key, dataType data);
    void insertEnd(keyType key, dataType data);
    void deleteNode();
    void deleteFirst();
    void deleteEnd();
    void makeListEmpty();
    bool search(keyType key);
    bool searchByData(dataType data);
    bool deleteByData(dataType data);
    keyType findMaxKey();
    keyType findMinKey();
    void traverseByRange(keyType minKey, keyType maxKey);
    void orderInsert(keyType key, dataType data);
    void traverse();
    void traverseReverse();
    int calculateTotalPrice();
    std::string getMostExpensiveCar();
    int countCarsAbovePrice(int thresholdPrice);

private:
    class node {
    public:
        keyType key;
        dataType data;
        node* next;
    };
    typedef node* NodePointer;
    NodePointer head, current, previous;
};
#include "List.cpp"
#endif
