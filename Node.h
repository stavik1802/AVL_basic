#ifndef NODE_H
#define NODE_H

#include <iostream>

template<class Key,class Value>
class Node
{
    public:
        Node<Key,Value>* Left;
        Node<Key,Value>* Right;
        Node<Key,Value>* Parent;
        Value Data;
        Key key;
        int m_height,m_BF;
        Node(const Key& key,const Value& data):Left(nullptr),Right(nullptr),Parent(nullptr),Data(data),
        key(key),m_height(0),m_BF(0){}
};

template<class Key,class Value> class LinkedList;
template<class Key,class Value>
class NodeOnList
{
    public:
        NodeOnList* next;
        NodeOnList* prev;
        Node<Key,Value>* element;
        NodeOnList(Node<Key,Value>* element):next(nullptr),prev(nullptr),
        element(element){}
};

template<class Key,class Value>
class LinkedList
{
    public:
        NodeOnList<Key,Value>* head;
        NodeOnList<Key,Value>* tail;
        LinkedList():head(nullptr),tail(nullptr){}
        ~LinkedList();
        NodeOnList<Key,Value>* insert(Node<Key,Value>* newElement);
        void remove(NodeOnList<Key,Value>* removeElement);
};

template<class Key,class Value>
LinkedList<Key,Value>::~LinkedList()
{
    if(!head)
    {
        return;
    }
    NodeOnList<Key,Value>* tmp=head;
    while (tmp!=nullptr)
    {
        head=head->next;
        tmp->element=nullptr;
        delete tmp;
        tmp=head;
    }
}

template<class Key,class Value>
NodeOnList<Key,Value>* LinkedList<Key,Value>::insert(Node<Key,Value>* newElement)
{
    NodeOnList<Key,Value>* newNode=new NodeOnList<Key,Value>(newElement);
    if(!head)
    {
        head=newNode;
        tail=newNode;
        return head;
    }
    else
    {
        tail->next=newNode;
        newNode->prev=tail;
        tail=tail->next;
        return tail;
    }
}

template<class Key,class Value>
void LinkedList<Key,Value>::remove(NodeOnList<Key,Value>* removeElement)
{
    NodeOnList<Key,Value>* tmp;
    if(!head)
    {
        return;
    }
    else if(removeElement==head)
    {
        tmp=head;
        head=head->next;
        tmp->element=nullptr;
        tmp->next=nullptr;
        delete tmp;
    }
    else if(removeElement==tail)
    {
        tmp=tail;
        tail=tail->prev;
        tail->next=nullptr;
        tmp->prev=nullptr;
        tmp->element=nullptr;
        delete tmp;
    }
    else
    {
        removeElement->prev->next=removeElement->next;
        removeElement->next->prev=removeElement->prev;
        removeElement->element=nullptr;
        removeElement->next=nullptr;
        removeElement->prev=nullptr;
        delete removeElement;
    }
}

#endif
