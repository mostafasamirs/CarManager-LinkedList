#ifndef LIST_CPP
#define LIST_CPP

template <class keyType, class dataType>
List<keyType, dataType>::List()
{
    head = nullptr;
    current = nullptr;
    previous = nullptr;
}

template <class keyType, class dataType>
List<keyType, dataType>::~List()
{
    makeListEmpty();
}
template <class keyType, class dataType>
bool List<keyType, dataType>::listIsEmpty()
{
    return (head == nullptr);
}
template <class keyType, class dataType>
bool List<keyType, dataType>::curIsEmpty()
{
    return (current == nullptr);
}
template <class keyType, class dataType>
void List<keyType, dataType>::toFirst()
{
    current = head;
    previous = nullptr;
}
template <class keyType, class dataType>
bool List<keyType, dataType>::atFirst()
{
    if (listIsEmpty() && curIsEmpty())
        return true;
    return (current == head);
}
template <class keyType, class dataType>
void List<keyType, dataType>::advance()
{
    previous = current;
    current = current ? current->next : nullptr;
}
template <class keyType, class dataType>
void List<keyType, dataType>::toEnd()
{
    toFirst();
    if (!listIsEmpty())
        while (current->next != nullptr)
            advance();
}
template <class keyType, class dataType>
bool List<keyType, dataType>::atEnd()
{
    if (listIsEmpty() && curIsEmpty())
        return true;
    if (current == nullptr)
        return false;
    return (current->next == nullptr);
}
template <class keyType, class dataType>
int List<keyType, dataType>::listSize()
{
    NodePointer iterator = head;
    int nodeCount = 0;
    while (iterator != nullptr)
    {
        nodeCount++;
        iterator = iterator->next;
    }
    return nodeCount;
}
template <class keyType, class dataType>
void List<keyType, dataType>::updateData(dataType data)
{
    current->data = data;
}
template <class keyType, class dataType>
void List<keyType, dataType>::retrieveData(dataType &data)
{
    data = current->data;
}
template <class keyType, class dataType>
keyType List<keyType, dataType>::retrieveKey()
{
    return current->key;
}
template <class keyType, class dataType>
void List<keyType, dataType>::insertFirst(keyType key, dataType data)
{
    NodePointer newNode = new node;
    newNode->key = key;
    newNode->data = data;
    newNode->next = head;
    head = newNode;
    current = head;
    previous = nullptr;
}
template <class keyType, class dataType>
void List<keyType, dataType>::insertAfter(keyType key, dataType data)
{
    NodePointer newNode = new node;
    newNode->key = key;
    newNode->data = data;
    newNode->next = current->next;
    current->next = newNode;
}
template <class keyType, class dataType>
void List<keyType, dataType>::insertBefore(keyType key, dataType data)
{
    NodePointer newNode = new node;
    newNode->key = key;
    newNode->data = data;
    if (current == head)
    {
        newNode->next = head;
        head = newNode;
        current = newNode;
        previous = nullptr;
    }
    else
    {
        newNode->next = current;
        previous->next = newNode;
        current = newNode;
    }
}
template <class keyType, class dataType>
void List<keyType, dataType>::insertEnd(keyType key, dataType data)
{
    NodePointer newNode = new node;
    newNode->key = key;
    newNode->data = data;
    newNode->next = nullptr;
    if (listIsEmpty())
    {
        head = newNode;
        current = head;
        previous = nullptr;
    }
    else
    {
        toEnd();
        current->next = newNode;
        previous = current;
        current = newNode;
    }
}
template <class keyType, class dataType>
void List<keyType, dataType>::deleteNode()
{
    NodePointer nodeToDelete = current;
    if (current == head)
    {
        head = head->next;
        current = head;
        previous = nullptr;
    }
    else
    {
        previous->next = current->next;
        current = current->next;
    }
    delete nodeToDelete;
}
template <class keyType, class dataType>
void List<keyType, dataType>::deleteFirst()
{
    if (!listIsEmpty())
    {
        NodePointer nodeToDelete = head;
        head = head->next;
        current = head;
        previous = nullptr;
        delete nodeToDelete;
    }
}
template <class keyType, class dataType>
void List<keyType, dataType>::deleteEnd()
{
    if (!listIsEmpty())
    {
        toEnd();
        if (current == head)
        {
            delete head;
            head = nullptr;
            current = nullptr;
            previous = nullptr;
        }
        else
        {
            delete current;
            previous->next = nullptr;
            current = nullptr;
        }
    }
}
template <class keyType, class dataType>
void List<keyType, dataType>::makeListEmpty()
{
    while (!listIsEmpty())
        deleteFirst();
}
template <class keyType, class dataType>
bool List<keyType, dataType>::search(keyType key)
{
    toFirst();
    while (current != nullptr)
    {
        if (current->key == key)
            return true;
        advance();
    }
    current = nullptr;
    return false;
}
template <class keyType, class dataType>
bool List<keyType, dataType>::searchByData(dataType data)
{
    toFirst();
    while (current != nullptr)
    {
        if (current->data == data)
            return true;
        advance();
    }
    current = nullptr;
    return false;
}
template <class keyType, class dataType>
bool List<keyType, dataType>::deleteByData(dataType data)
{
    if (searchByData(data))
    {
        deleteNode();
        return true;
    }
    return false;
}
template <class keyType, class dataType>
keyType List<keyType, dataType>::findMaxKey()
{
    if (listIsEmpty())
        return 0;
    toFirst();
    keyType maximumKey = current->key;
    while (current != nullptr)
    {
        if (current->key > maximumKey)
            maximumKey = current->key;
        advance();
    }
    return maximumKey;
}
template <class keyType, class dataType>
keyType List<keyType, dataType>::findMinKey()
{
    if (listIsEmpty())
        return 0;
    toFirst();
    keyType minimumKey = current->key;
    while (current != nullptr)
    {
        if (current->key < minimumKey)
            minimumKey = current->key;
        advance();
    }
    return minimumKey;
}
template <class keyType, class dataType>
void List<keyType, dataType>::traverseByRange(keyType minKey, keyType maxKey)
{
    NodePointer iterator = head;
    std::cout << "-------------------\n";
    bool found = false;
    while (iterator != nullptr)
    {
        if (iterator->key >= minKey && iterator->key <= maxKey)
        {
            std::cout << "[" << iterator->key << "] " << iterator->data << "\n";
            found = true;
        }
        iterator = iterator->next;
    }
    if (!found)
        std::cout << "no cars in this range\n";
    std::cout << "-------------------\n";
}
template <class keyType, class dataType>
void List<keyType, dataType>::orderInsert(keyType key, dataType data)
{
    NodePointer newNode = new node;
    newNode->key = key;
    newNode->data = data;
    newNode->next = nullptr;
    if (listIsEmpty() || key < head->key)
    {
        newNode->next = head;
        head = newNode;
        current = head;
        previous = nullptr;
        return;
    }
    toFirst();
    while (current->next != nullptr && current->next->key < key)
        advance();
    newNode->next = current->next;
    current->next = newNode;
    current = newNode;
}
template <class keyType, class dataType>
void List<keyType, dataType>::traverse()
{
    NodePointer iterator = head;
    std::cout << "-------------------\n";
    while (iterator != nullptr)
    {
        std::cout << iterator->data << "\n";
        iterator = iterator->next;
    }
    std::cout << "-------------------\n";
}
template <class keyType, class dataType>
void List<keyType, dataType>::traverseReverse()
{
    NodePointer iterator;
    int listLength = listSize();
    if (listLength == 0)
        return;
    std::cout << "-------------------\n";
    for (int reverseIndex = listLength - 1; reverseIndex >= 0; reverseIndex--)
    {
        iterator = head;
        for (int step = 0; step < reverseIndex; step++)
            iterator = iterator->next;
        std::cout << "[" << iterator->key << "] " << iterator->data << "\n";
    }
    std::cout << "-------------------\n";
}
template <class keyType, class dataType>
int List<keyType, dataType>::calculateTotalPrice()
{
    int total = 0;
    NodePointer iterator = head;
    while (iterator != nullptr)
    {
        std::size_t pos = iterator->data.find(" - ");
        if (pos != std::string::npos)
        {
            std::string priceStr = iterator->data.substr(pos + 3);
            total += std::stoi(priceStr);
        }
        iterator = iterator->next;
    }
    return total;
}
template <class keyType, class dataType>
std::string List<keyType, dataType>::getMostExpensiveCar()
{
    if (head == nullptr)
        return "";
    NodePointer iterator = head;
    std::string best = iterator->data;
    int highest = 0;
    std::size_t pos = iterator->data.find(" - ");
    if (pos != std::string::npos)
    {
        std::string priceStr = iterator->data.substr(pos + 3);
        highest = std::stoi(priceStr);
    }
    iterator = iterator->next;
    while (iterator != nullptr)
    {
        pos = iterator->data.find(" - ");
        if (pos != std::string::npos)
        {
            std::string priceStr = iterator->data.substr(pos + 3);
            int p = std::stoi(priceStr);
            if (p > highest)
            {
                highest = p;
                best = iterator->data;
            }
        }
        iterator = iterator->next;
    }
    return best;
}
template <class keyType, class dataType>
int List<keyType, dataType>::countCarsAbovePrice(int thresholdPrice)
{
    int count = 0;
    NodePointer iterator = head;
    while (iterator != nullptr)
    {
        std::size_t pos = iterator->data.find(" - ");
        if (pos != std::string::npos)
        {
            std::string priceStr = iterator->data.substr(pos + 3);
            int p = std::stoi(priceStr);
            if (p > thresholdPrice)
                count++;
        }
        iterator = iterator->next;
    }
    return count;
}
#endif
