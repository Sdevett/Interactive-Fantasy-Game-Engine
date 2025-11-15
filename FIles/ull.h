#ifndef H_ull
#define H_ull
#include <cassert>
#include <iostream>
#include <iterator>
#include <memory>

#include "Item.h"

template <class Type>
struct nodeType
{
    Type info;
    std::shared_ptr<nodeType<Type>> link;
};

//---------------------------------------------------------------------------
/*
 *
 * Public Methods:
 */
template <class Type>
class uLListIterator
{
   public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = Type;
    using difference_type = std::ptrdiff_t;
    using pointer = std::shared_ptr<Type>;
    using reference = Type&;

    uLListIterator(std::shared_ptr<nodeType<Type>> ptr)
    {
        currPtr = ptr;
    }

    reference operator*() const
    {
        return (*currPtr).info;
    }
    pointer operator->() const
    {
        return currPtr;
    }

    uLListIterator& operator++()
    {
        currPtr = (*currPtr).link;
        return *this;
    }
    uLListIterator operator++(int)
    {
        uLListIterator<Type> temp = *this;
        ++(*this);
        return temp;
    }

    bool operator==(const uLListIterator& other) const
    {
        return currPtr == other.currPtr;
    }
    bool operator!=(const uLListIterator& other) const
    {
        return !(*this == other);
    }

   private:
    std::shared_ptr<nodeType<Type>> currPtr;
};

//---------------------------------------------------------------------------
/* uLList
 * The uLList is a templated class that implements a unordered link list
 * data structure.
 * This class is semi-specialized for handling items specifically, and
 * contains several additional helper methods for them.
 * Public Methods:
 *  void initializeList()
 *  bool isEmptyList() const
 *  void print() const
 *  void printNames() const
 *  void printNamesMore() const
 *  int length() const
 *  void destroyList()
 *  Type front() const
 *  Type back() const
 *  bool search(const Type&)
 *  void insertFirst(const Type&)
 *  void insertLast(const Type&)
 *  uLList()
 *  nodeType<Type>* getFirst()
 */
template <class Type>
class uLList
{
   public:
    void initializeList();
    bool isEmptyList() const;
    void print() const;
    void printNames() const;
    void printNamesMore() const;
    int length() const;
    void destroyList();
    Type front() const;
    Type back() const;
    bool search(const Type& searchItem) const;
    void insertFirst(const Type& newItem);
    void insertLast(const Type& newItem);
    void deleteNode(const Type& deleteItem);
    uLList();
    std::shared_ptr<nodeType<Type>> getFirst();

    uLListIterator<Type> begin() const;
    uLListIterator<Type> end() const;

   protected:
    int count;                              // variable to store the number of list elements
    std::shared_ptr<nodeType<Type>> first;  // pointer to the first node of the list
    std::shared_ptr<nodeType<Type>> last;   // pointer to the last node of the list

   private:
    // void copyList(const uLList<Type>& otherList);
};

//---------------------------------------------------------------------------
/* The initializeList method deletes any existing nodes, initializing a
 * clean list.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
template <typename Type>
void uLList<Type>::initializeList()
{
    destroyList();  // if the list has any nodes, delete them
}

//---------------------------------------------------------------------------
/* The isEmptyList returns whether the list is empty.
 * INCOMING DATA: None
 * OUTGOING DATA: bool whether the list is currently empty.
 */
template <typename Type>
bool uLList<Type>::isEmptyList() const
{
    return (first == NULL);
}

//---------------------------------------------------------------------------
/* The print method is a helper method for printing Item objects. If the list
 * is empty, it prints "No items in list." Otherwise, it prints each item in
 * the list using their overriden << operator, seperated by a space.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
template <typename Type>
void uLList<Type>::print() const
{
    std::shared_ptr<nodeType<Type>> current;  // pointer to traverse the list
    current = first;                          // set current so that it points to

    // the first node
    if (first == NULL)
    {
        std::cout << "No items in list." << std::endl;
    }
    while (current != NULL)  // while more data to print
    {
        std::cout << current->info << " ";
        current = current->link;
    }

}  // end print

//---------------------------------------------------------------------------
/* The printNames method is a helper method for printing Item objects. If the
 * list is empty, it prints "No items in list." Otherwise, it prints out each
 * items name using their displayName method. Each name is preceded by a tab.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
template <typename Type>
void uLList<Type>::printNames() const
{
    std::shared_ptr<nodeType<Type>> current;  // pointer to traverse the list
    current = first;                          // set current so that it points to

    // the first node
    if (first == NULL)
    {
        std::cout << "No items in list." << std::endl;
    }
    while (current != NULL)  // while more data to print
    {
        std::cout << "\t";
        current->info->displayName();
        current = current->link;
    }

}  // end print

//---------------------------------------------------------------------------
/* The printNamesMore method is a helper method for printing Item objects.
 * If there are no items in the list, it prints "No itmes in list." Otherwise, it
 * prints each items name, type, and active message following a tab character.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
template <typename Type>
void uLList<Type>::printNamesMore() const
{
    std::shared_ptr<nodeType<Type>> current;  // pointer to traverse the list
    current = first;                          // set current so that it points to

    // the first node
    if (first == NULL)
    {
        std::cout << "No items in list." << std::endl;
    }
    while (current != NULL)  // while more data to print
    {
        std::cout << "\t";
        current->info->displayName();
        std::cout << "Item type is: " << current->info->getType() << std::endl;
        std::cout << "Item active message: " << current->info->getActiveMessage() << std::endl;
        current = current->link;
    }
}

//---------------------------------------------------------------------------
/* The length method returns the length of the list.
 * INCOMING DATA: None
 * OUTGOING DATA: int number of elements in list.
 */
template <typename Type>
int uLList<Type>::length() const
{
    return count;
}  // end length

//---------------------------------------------------------------------------
/* The destroyList method is used to clear the list by deleting all its
 * elements.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
template <typename Type>
void uLList<Type>::destroyList()
{
    first = NULL;
    count = 0;
    last = NULL;
    /* std::shared_ptr<nodeType<Type>> temp;  // pointer to deallocate the memory
                                           // occupied by the node
    while (first != NULL)                  // while there are nodes in the list
    {
        temp = first;         // set temp to the current node
        first = first->link;  // advance first to the next node
        delete temp;          // deallocate the memory occupied by temp
    }
    last = NULL;  // initialize last to NULL; first has already
                  // been set to NULL by the while loop
    count = 0; */
}

//---------------------------------------------------------------------------
/* The front method returns the object at the front of the list.
 * INCOMING DATA: None
 * OUTGOING DATA: Type object at front of list.
 */
template <typename Type>
Type uLList<Type>::front() const
{
    assert(first != NULL);

    return first->info;  // return the info of the first node
}  // end front

//---------------------------------------------------------------------------
/* The back method returns the item at the back of the list.
 * INCOMING DATA: None
 * OUTGOING DATA: Type item at back of list.
 */
template <typename Type>
Type uLList<Type>::back() const
{
    assert(last != NULL);

    return last->info;  // return the info of the last node
}  // end back

//---------------------------------------------------------------------------
/* The search method checks if the given item is curently in the list.
 * INCOMING DATA: Type element being searched for.
 * OUTGOING DATA: bool if the specified item is in the list.
 */
template <typename Type>
bool uLList<Type>::search(const Type& searchItem) const
{
    std::shared_ptr<nodeType<Type>> current;  // pointer to traverse the list
    bool found = false;

    current = first;                      // set current to point to the first
                                          // node in the list
    while (current != NULL && !found)     // search the list
        if (current->info == searchItem)  // searchItem is found
            found = true;
        else
            current = current->link;  // make current point to
                                      // the next node
    return found;
}

//---------------------------------------------------------------------------
/* The insertFirst method inserts a given item at the front of the list.
 * INCOMING DATA: Type object being inserted in front.
 * OUTGOING DATA: None
 */
template <typename Type>
void uLList<Type>::insertFirst(const Type& newItem)
{
    std::shared_ptr<nodeType<Type>> newNode;  // pointer to create the new node

    newNode = std::make_shared<nodeType<Type>>();  // create the new node

    newNode->info = newItem;  // store the new item in the node
    newNode->link = first;    // insert newNode before first
    first = newNode;          // make first point to the
                              // actual first node
    count++;                  // increment count

    if (last == NULL)  // if the list was empty, newNode is also
                       // the last node in the list
        last = newNode;
}  // end insertFirst

//---------------------------------------------------------------------------
/* The insertLast method inserts a given object at the back of the list.
 * INCOMING DATA: Type object being inserted.
 * OUTGOING DATA: None
 */
template <typename Type>
void uLList<Type>::insertLast(const Type& newItem)
{
    std::shared_ptr<nodeType<Type>> newNode;  // pointer to create the new node

    newNode = std::make_shared<nodeType<Type>>();  // create the new node

    newNode->info = newItem;  // store the new item in the node
    newNode->link = NULL;     // set the link field of newNode
                              // to NULL

    if (first == NULL)  // if the list is empty, newNode is
                        // both the first and last node
    {
        first = newNode;
        last = newNode;
        count++;  // increment count
    }
    else  // the list is not empty, insert newNode after last
    {
        last->link = newNode;  // insert newNode after last
        last = newNode;        // make last point to the actual
                               // last node in the list
        count++;               // increment count
    }
}  // end insertLast

//---------------------------------------------------------------------------
/* The deleteNode method deletes the given object from the list.
 * INCOMING DATA: Type object being deleted.
 * OUTGOING DATA: None
 */
template <typename Type>
void uLList<Type>::deleteNode(const Type& deleteItem)
{
    std::shared_ptr<nodeType<Type>> current;       // pointer to traverse the list
    std::shared_ptr<nodeType<Type>> trailCurrent;  // pointer just before current
    bool found;

    if (first == NULL)  // Case 1; the list is empty.
        std::cout << "Cannot delete from an empty list." << std::endl;
    else
    {
        if (first->info == deleteItem)  // Case 2
        {
            current = first;
            first = first->link;
            count--;
            if (first == NULL)  // the list has only one node
                last = NULL;
        }
        else  // search the list for the node with the given info
        {
            found = false;
            trailCurrent = first;   // set trailCurrent to point
                                    // to the first node
            current = first->link;  // set current to point to
                                    // the second node

            while (current != NULL && !found)
            {
                if (current->info != deleteItem)
                {
                    trailCurrent = current;
                    current = current->link;
                }
                else
                    found = true;
            }  // end while

            if (found)  // Case 3; if found, delete the node
            {
                trailCurrent->link = current->link;
                count--;

                if (last == current)      // node to be deleted
                                          // was the last node
                    last = trailCurrent;  // update the value
                // of last
            }
            else
                std::cout << "The item to be deleted is not in the list." << std::endl;
        }  // end else
    }  // end else
}  // end deleteNode

//---------------------------------------------------------------------------
/* This is the main constructor for the uLList class.
 * INCOMING DATA: None
 * OUTGOING DATA: None
 */
template <typename Type>
uLList<Type>::uLList()
{
    first = NULL;
    last = NULL;
    count = 0;
}

//---------------------------------------------------------------------------
/* The getFirst method returns a nodeType pointer that contains the first
 * element in the list.
 * INCOMING DATA: None
 * OUTGOING DATA: nodeType<Type>* first element in the list.
 */
template <typename Type>
std::shared_ptr<nodeType<Type>> uLList<Type>::getFirst()
{
    return first;
}

template <typename Type>
uLListIterator<Type> uLList<Type>::begin() const
{
    return uLListIterator<Type>(first);
}

template <typename Type>
uLListIterator<Type> uLList<Type>::end() const
{
    return uLListIterator<Type>(nullptr);
}

#endif
