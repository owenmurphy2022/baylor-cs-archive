/**
 * file: proj10-List.h
 * author: Owen Murphy
 * course: CSI 1440
 * assignment: project 10
 * due date: 04/27/2020
 *
 * date modified: 04/18/2020
 *      - file created
 * date modified: 04/19/2020
 *      - more functionality implemented
 *      - test functionality
 * date modified: 04/20/2020
 *      - functionality pushBack, popFront, popBack, getSize, isEmpty, front,
 *        back, operator[], and erase implemented
 * date modified: 04/22/2020
 *      - popBack function logic error corrected
 */

#ifndef PROJECT_10_PROJ10_LIST_H
#define PROJECT_10_PROJ10_LIST_H


#include "proj10-Node.h"
#include "proj10-ContainerIfc.h"
#include <iostream>

template <class T>
class List : public ContainerIfc <T> {
public:

    /**
     * List
     *
     * default constructor assigns NULL to head
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: nothing
     *      reference parameters: none
     *      stream: none
     */
    List();

    /**
     * ~List
     *
     * destructor that deletes memory
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: nothing
     *      reference parameters: none
     *      stream: none
     */
    ~List();

    /**
     * List
     *
     * copy constructor that makes a copy of the object
     *
     * parameters:
     *      that: reference to object so default does not continuously fire off
     *
     * Output:
     *      return: nothing
     *      reference parameters: reference to templated List object
     *      stream: none
     */
    List(const List &that);

    /**
     * operator=
     *
     * overloaded assignment operator
     *
     * parameters:
     *      that: reference to object so default does not continuously fire off
     *
     * Output:
     *      return: reference to the newly assigned object
     *      reference parameters: a reference of the object so default does not fire off
     *      stream: none
     */
    List <T>& operator=(const List &);

    /**
     * pushFront
     *
     * function places data passed in to the front
     *
     * parameters:
     *      data: stores value to be placed in list
     *
     * Output:
     *      return: reference to itself
     *      reference parameters: none
     *      stream: none
     */
    List <T>& pushFront(T);

    /**
     * pushBack
     *
     * function stores data element data in a new Node and adds the Node to the end of the list
     *
     * parameters:
     *      data: stores value to be placed in list
     *
     * Output:
     *      return: reference to itself
     *      reference parameters: none
     *      stream: none
     */
    List <T>& pushBack(T);

    /**
     * pushFront
     *
     * function removes data element from the front of the data structure
     *
     * parameters:
     *      data: stores value to be placed in list
     *
     * Output:
     *      return: reference to itself
     *      reference parameters: none
     *      stream: none
     */
    List <T>& popFront(T&);

    /**
     * pushBack
     *
     * function removes data element from the rear of list
     *
     * parameters:
     *      data: stores value to be placed in list
     *
     * Output:
     *      return: reference to itself
     *      reference parameters: none
     *      stream: none
     */
    List <T>& popBack(T&);

    /**
     * getSize
     *
     * function returns the number of Nodes currently in the List
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: an integer value representing the number of elements in the List
     *      reference parameters: none
     *      stream: none
     */
    int getSize();

    /**
     * isEmpty
     *
     * function returns true if empty, else returns false
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: bool value representing the state of the list empty or not
     *      reference parameters: none
     *      stream: none
     */
    bool isEmpty();

    /**
     * front
     *
     * function returns a copy of the first data item in the list
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: returns the data element at front of list
     *      reference parameters: none
     *      stream: none
     */
    T front();

    /**
     * back
     *
     * function returns a copy of the last data item in the list
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: value of type T representing the last element in list
     *      reference parameters: none
     *      stream: none
     */
    T back();

    /**
     * operator[]
     *
     * function returns a reference to data element n in the list
     *
     * parameters:
     *      n: represents the index to retrieve data from
     *
     * Output:
     *      return: value of type T representing the element in the n position
     *      reference parameters: none
     *      stream: none
     */
    T& operator [](int);

    /**
     * erase
     *
     * function removes all nodes from the list
     *
     * parameters:
     *      none
     *
     * Output:
     *      return: nothing
     *      reference parameters: none
     *      stream: none
     */
    void erase();

protected:
    Node<T> *head;
};

template<class T>
List<T>::List() {
    this->head = NULL;
}

template<class T>
List<T>::~List() {
    Node<T> *temp;

    while (this->head) {
        temp = this->head->next;
        delete this->head;
        this->head = temp;
    }
}

template<class T>
List<T>::List(const List<T> &that) {
    Node<T> *temp, *thatHead = that.head;

    if (thatHead) {
        temp = new Node<T>(thatHead->data);
        this->head = temp;
        thatHead = thatHead->next;
    }

    while (thatHead) {
        temp->next = new Node<T>(thatHead->data);
        temp = temp->next;
        thatHead = thatHead->next;
    }
}

template<class T>
List<T> &List<T>::operator=(const List<T> &that) {
    Node<T> *temp, *thatHead = that.head;

    if (this->head != that.head && that.head) {
        temp = new Node<T>(thatHead->data);
        this->head = temp;
        thatHead = thatHead->next;

        while (thatHead) {
            temp->next = new Node<T>(thatHead->data);
            temp = temp->next;
            thatHead = thatHead->next;
        }
    }

    return *this;
}

template<class T>
List<T> &List<T>::pushFront(T data) {
    Node<T> *temp = new Node<T>(data);
    temp->next = this->head;
    this->head = temp;
    temp = NULL;

    return *this;
}

template<class T>
List<T> &List<T>::pushBack(T data) {

    /* if head is not null go to end and then store, else store head */
    if (isEmpty()) {
        this->head = new Node<T>(data);
    } else {
        Node<T> *temp = this->head;

        /* find last node in list and set its next to new node with data */
        while (temp->next) {
            temp = temp->next;
        }
        temp->next = new Node<T>(data);
    }

    return *this;
}

template<class T>
List<T> &List<T>::popFront(T &data) {

    /* if head is not null then delete first element and set head to next element in list
     * else throw BADINDEX when the list is empty */
    if (isEmpty()) {
        throw BADINDEX();
    } else {
        Node<T> *temp = this->head->next;
        this->head->next = NULL;
        data = this->head->data;
        delete this->head;
        this->head = temp;
    }

    return *this;
}

template<class T>
List<T> &List<T>::popBack(T &data) {  /* TWO CASES  */

    /* Remove end node if head is not null, else throw bad index if list is emtpy */
    if (isEmpty()) {
        throw BADINDEX();
    } else if (this->head->next == NULL) {

        /* Delete the only node in the list */
        data = this->head->data;
        delete this->head;
    } else {
        Node<T> *temp = this->head, *prev = temp;

        /* Find the last node in the list */
        while (temp->next) {
            prev = temp;
            temp = temp->next;
        }

        /* Set pointer pointing to next to null before deleting temp */
        data = temp->data;
        prev->next = NULL;
        delete temp;
        temp = NULL;
    }

    return *this;
}

template<class T>
int List<T>::getSize() {
    int size = 0;

    /* if list is not empty then count number of elements' next not null */
    if (this->head) {
        Node<T> *temp = this->head;
        size++;
        while (temp->next) {
            temp = temp->next;
            size++;
        }
    }

    return size;
}

template<class T>
bool List<T>::isEmpty() {

    /* set empty to true if null, else false for not null */
    bool empty = this->head == NULL;

    return empty;
}

template<class T>
T List<T>::front() {

    /* if empty then throw bad index, else return first data element in list */
    if (isEmpty()) {
        throw BADINDEX();
    } else {
        return this->head->data;
    }
}

template<class T>
T List<T>::back() {

    /* if empty throw badindex, else traverse list and return last element */
    if (isEmpty()) {
        throw BADINDEX();
    } else {
        Node<T> *temp = this->head;

        while (temp->next) {
            temp = temp->next;
        }

        return temp->data;
    }

}

template<class T>
T &List<T>::operator[](int n) {
    int i = 1;

    /* if empty throw bad index else traverse the list the returns data
     * element at the n index*/
    if (!isEmpty() && n >= i) {
        Node<T> *temp = this->head;
        while (i < n) {
            temp = temp->next;
            i++;
            if (temp == NULL) {
                throw BADINDEX();
            }
        }
        return temp->data;
    } else {
        throw BADINDEX();
    }
}

template<class T>
void List<T>::erase() {
    Node<T> *temp = this->head;

    /* Delete all the nodes in the list */
    while (temp) {
        this->head = temp->next;
        delete temp;
        temp = this->head;
    }
}

#endif //PROJECT_10_PROJ10_LIST_H
