
//

#ifndef AVLTREE_H
#define AVLTREE_H

#include <iostream>
#include "Node.h"

template<class Key,class Value>
class AVLTree
{
    public:
        Node<Key,Value>* root;
        bool madeRotating;
        AVLTree():root(nullptr),madeRotating(false){}
        ~AVLTree();
        void freeTree(Node<Key,Value>* node);
        Node<Key,Value>* find(Key& key);
        Node<Key,Value>* findNodeOnTree(Node<Key,Value>* node,Key& key);
        Node<Key,Value>* find(Value& val);
        Node<Key,Value>* findNodeOnTree(Node<Key,Value>* node,Value& val);
        void rightRotating(Node<Key,Value>* node);
        void leftRotating(Node<Key,Value>* node);
        void leftRightRotating(Node<Key,Value>* node);
        void rightLeftRotating(Node<Key,Value>* node);
        void insert(Key& key,Value& data);
        Node<Key,Value>* insertNode(Node<Key,Value>* node,Node<Key,Value>* newNode);
        void updateValues(Node<Key,Value>* node);
        void removeNode(Node<Key,Value>* node);
        void remove(Key& key);
        void remove(Value& val);
        void fixTreeAfterRemove(Node<Key,Value>* node);
        Node<Key,Value>* findSequentNum(Node<Key,Value>* node);
        bool checkBalanceFactor(Node<Key,Value>* node);
        Node<Key,Value>* findLargest();
        Node<Key,Value>* findSmallest();
        Node<Key,Value>* findSecondLargest();
        Node<Key,Value>* findSecondSmallest();
        Node<Key,Value>* findThirdLargest();
        Node<Key,Value>* findThirdSmallest();
        void InOrder(Node<Key,Value>* first,Node<Key,Value>** teamArr,int& index);
        void PostOrderUpdateValue(Node<Key,Value>* node);

};

template<class Key,class Value>
void AVLTree<Key,Value>::freeTree(Node<Key,Value>* node)
{
    if(!node)
    {
        return;
    }
    freeTree(node->Left);
    freeTree(node->Right);
    delete node;
}

template<class Key,class Value>
AVLTree<Key,Value>::~AVLTree()
{
    freeTree(root);
    root=nullptr;
}

template<class Key,class Value>
Node<Key,Value>* AVLTree<Key,Value>::findNodeOnTree(Node<Key,Value>* node,Key& key)
{
    if(!node)
    {
        return nullptr;
    }
    if(key==node->key)
    {
        return node;
    }
    return key > node->key?findNodeOnTree(node->Right,key):findNodeOnTree(node->Left,key); 
}

template<class Key,class Value>
Node<Key,Value>* AVLTree<Key,Value>::find(Key& key)
{
    return findNodeOnTree(root,key);
}

template<class Key,class Value>
Node<Key,Value>* AVLTree<Key,Value>::findNodeOnTree(Node<Key,Value>* node,Value& val)
{
    if(!node)
    {
        return nullptr;
    }
    if(val==node->Data)
    {
        return node;
    }
    return val > node->Data?findNodeOnTree(node->Right,val):findNodeOnTree(node->Left,val); 
}

template<class Key,class Value>
Node<Key,Value>* AVLTree<Key,Value>::find(Value& val)
{
    return findNodeOnTree(root,val);
}

template<class Key,class Value>
Node<Key,Value>* AVLTree<Key,Value>::insertNode(Node<Key,Value>* node,Node<Key,Value>* newNode)
{
    if(!node)
    {
        return newNode;
    }
    else if(node->Data>newNode->Data)
    {
        node->Left=insertNode(node->Left,newNode);
        node->Left->Parent=node;
    }
    else
    {
        node->Right=insertNode(node->Right,newNode);
        node->Right->Parent=node;
    }
    int prevHeight=node->m_height;
    updateValues(node);
    if(prevHeight!=node->m_height)
    {
        madeRotating=checkBalanceFactor(node);
        if(madeRotating)
        {
            return node->Parent;
        }
    }
    return node;
}

template<class Key,class Value>
bool AVLTree<Key,Value>::checkBalanceFactor(Node<Key,Value>* node)
{
    if(node->m_BF==2)
    {
        if(node->Left->m_BF>=0)
        {
            leftRotating(node);
        }
        else
        {
            leftRightRotating(node);
        }
        return true;
    }
    else if(node->m_BF==-2)
    {
        if(node->Right->m_BF<=0)
        {
            rightRotating(node);
        }
        else
        {
            rightLeftRotating(node);
        }
        return true;
    }
    return false; 
}

template<class Key,class Value>
void AVLTree<Key,Value>::insert(Key& key,Value& data)
{
    Node<Key,Value>* node=find(data);
    if(node)
    {
        return;
    }
    if(!root)
    {
        root=new Node<Key,Value>(key,data);
        return;
    }
    Node<Key,Value>* newNode=new Node<Key,Value>(key,data);
    root=insertNode(root,newNode);
}

template<class Key,class Value>
void AVLTree<Key,Value>::leftRotating(Node<Key,Value>* node)
{
    Node<Key,Value>* tmp=node->Left;
    node->Left=tmp->Right;
    tmp->Right=node;
    if(node->Left)
    {
        node->Left->Parent=node;
    }
    tmp->Parent=node->Parent;
    if(node->Parent)
    {
        if(node->Parent->Left==node)
        {
            node->Parent->Left=tmp;
        }
        else
        {
            node->Parent->Right=tmp;
        }
    }
    node->Parent=tmp;
    if(node==root)
    {
        root=tmp;
        node=root->Right;
    }
    updateValues(node);
    updateValues(node->Parent);
}

template<class Key,class Value>
void AVLTree<Key,Value>::leftRightRotating(Node<Key,Value>* node)
{
    rightRotating(node->Left);
    leftRotating(node);
}

template<class Key,class Value>
void AVLTree<Key,Value>::rightLeftRotating(Node<Key,Value>* node)
{
    leftRotating(node->Right);
    rightRotating(node);
}

template<class Key,class Value>
void AVLTree<Key,Value>::rightRotating(Node<Key,Value>* node)
{
    Node<Key,Value>* tmp=node->Right;
    node->Right=tmp->Left;
    tmp->Left=node;
    if(node->Right)
    {
        node->Right->Parent=node;
    }
    tmp->Parent=node->Parent;
    if(node->Parent)
    {
        if(node->Parent->Left==node)
        {
            node->Parent->Left=tmp;
        }
        else
        {
            node->Parent->Right=tmp;
        }
    }
    node->Parent=tmp;
    if(root==node)
    {
        root=tmp;
        node=root->Left;
    }
    updateValues(node);
    updateValues(node->Parent);
}

template<class Key,class Value>
void AVLTree<Key,Value>::updateValues(Node<Key,Value>* node)
{
    if(!node->Left && !node->Right)
    {
        node->m_height=0;
        node->m_BF=0;
    }
    else if(!node->Left)
    {
        node->m_height=1+node->Right->m_height;
        node->m_BF=-1-node->Right->m_height;
    }
    else if(!node->Right)
    {
        node->m_height=1+node->Left->m_height;
        node->m_BF=1+node->Left->m_height;
    }
    else
    {
       node->m_height=1+std::max(node->Left->m_height,node->Right->m_height);
       node->m_BF=(node->Left->m_height)-(node->Right->m_height);
    }
}

template<class Key,class Value>
void AVLTree<Key,Value>::remove(Key& key)
{
    Node<Key,Value>* nodeToRemove=find(key);
    if(!nodeToRemove)
    {
        return;
    }
    removeNode(nodeToRemove);
}

template<class Key,class Value>
void AVLTree<Key,Value>::remove(Value& val)
{
    Node<Key,Value>* nodeToRemove=find(val);
    if(!nodeToRemove)
    {
        return;
    }
    removeNode(nodeToRemove);
}

template<class Key,class Value> 
void AVLTree<Key,Value>::removeNode(Node<Key,Value>* nodeToRemove)
{
    if(!nodeToRemove->Left && !nodeToRemove->Right)
    {
        if(!nodeToRemove->Parent)
        {
            delete nodeToRemove;
            root=nullptr;
            return;
        }
        else if(nodeToRemove->Parent->Left==nodeToRemove)
        {
            nodeToRemove->Parent->Left=nullptr;
        }
        else
        {
            nodeToRemove->Parent->Right=nullptr;
        }
        fixTreeAfterRemove(nodeToRemove->Parent);
        delete nodeToRemove;
    }
    else if(!nodeToRemove->Left)
    {
        if(!nodeToRemove->Parent)
        {
            Node<Key,Value>* tmp=root;
            root=root->Right;
            root->Parent=nullptr;
            tmp->Right=nullptr;
            delete tmp;
            return;
        }
        else if(nodeToRemove->Parent->Left==nodeToRemove)
        {
            nodeToRemove->Parent->Left=nodeToRemove->Right;
        }
        else
        {
            nodeToRemove->Parent->Right=nodeToRemove->Right;
        }
        nodeToRemove->Right->Parent=nodeToRemove->Parent;
        nodeToRemove->Right=nullptr;
        fixTreeAfterRemove(nodeToRemove->Parent);
        delete nodeToRemove;
    }
    else if(!nodeToRemove->Right)
    {
        if(!nodeToRemove->Parent)
        {
            Node<Key,Value>* tmp=root;
            root=root->Left;
            root->Parent=nullptr;
            tmp->Left=nullptr;
            delete tmp;
            return;
        }
        if(nodeToRemove->Parent->Left==nodeToRemove)
        {
            nodeToRemove->Parent->Left=nodeToRemove->Left;
        }
        else
        {
            nodeToRemove->Parent->Right=nodeToRemove->Left;
        }
        nodeToRemove->Left->Parent=nodeToRemove->Parent;
        nodeToRemove->Left=nullptr;
        fixTreeAfterRemove(nodeToRemove->Parent);
        delete nodeToRemove;
    }
    else 
    {
        Node<Key,Value>* nodeToSwap=findSequentNum(nodeToRemove->Right);
        if(!nodeToRemove->Parent)
        {
            if(nodeToSwap->Parent==nodeToRemove)
            {
                nodeToSwap->Left=nodeToRemove;
                nodeToRemove->Right=nullptr;
                nodeToRemove->Parent=nodeToSwap;
                nodeToSwap->Parent=nullptr;
            }
            else
            {
                nodeToSwap->Left=nodeToRemove->Left;
                nodeToRemove->Left=nullptr;
                nodeToSwap->Parent->Left=nodeToRemove;
                nodeToSwap->Left->Parent=nodeToSwap;
                nodeToRemove->Parent=nodeToSwap->Parent;
                nodeToSwap->Parent=nullptr;
                Node<Key,Value>* tmp=nodeToRemove->Right;
                nodeToRemove->Right=nodeToSwap->Right;
                nodeToSwap->Right=tmp;
                nodeToSwap->Right->Parent=nodeToSwap;
            }
        }
        else
        {
            if(nodeToRemove->Parent->Left==nodeToRemove)
            {
                nodeToRemove->Parent->Left=nodeToSwap;
            }
            else
            {
                nodeToRemove->Parent->Right=nodeToSwap;
            }
            if(nodeToSwap->Parent!=nodeToRemove)
            {
                nodeToSwap->Left=nodeToRemove->Left;
                nodeToRemove->Left->Parent=nodeToSwap;
                nodeToRemove->Left=nullptr;
                nodeToSwap->Parent->Left=nodeToRemove;
                if(!nodeToSwap->Right)
                {
                    nodeToSwap->Right=nodeToRemove->Right;
                    nodeToSwap->Right->Parent=nodeToSwap;
                    nodeToRemove->Right=nullptr;
                }
                else
                {
                    Node<Key,Value>* tmp=nodeToRemove->Right;
                    nodeToRemove->Right=nodeToSwap->Right;
                    nodeToSwap->Right->Parent=nodeToRemove;
                    nodeToSwap->Right=tmp;
                    nodeToSwap->Right->Parent=nodeToSwap;
                }
                Node<Key,Value>* newTmp=nodeToSwap->Parent;
                nodeToSwap->Parent=nodeToRemove->Parent;
                nodeToRemove->Parent=newTmp;
            }
            else
            {
                nodeToSwap->Left=nodeToRemove;
                nodeToSwap->Parent=nodeToRemove->Parent;
                nodeToRemove->Parent=nodeToSwap;
                nodeToRemove->Right=nullptr;
            }
        }
        removeNode(nodeToRemove);
    } 
}

template<class Key,class Value>
void AVLTree<Key,Value>::fixTreeAfterRemove(Node<Key,Value>* node)
{
    if(!node->Parent)
    {
        updateValues(node);
        checkBalanceFactor(node);
        if(!node->Parent)
        {
            root=node;
        }
        else
        {
            fixTreeAfterRemove(node->Parent);
        }
        return;
    }
    updateValues(node);
    checkBalanceFactor(node);
    fixTreeAfterRemove(node->Parent);
}

template<class Key,class Value>
Node<Key,Value>* AVLTree<Key,Value>::findSequentNum(Node<Key,Value>* node)
{
    if(!node->Left)
    {
        return node;
    }
    return findSequentNum(node->Left);
}

template<class Key,class Value>//find the Largest Node
Node<Key,Value>* AVLTree<Key,Value>::findLargest(){
    if(root == nullptr){return nullptr;}
    Node<Key,Value>* temp=root;
    while(temp->Right!= nullptr)
    {
        temp=temp->Right;
    }
    return temp;
}

template<class Key,class Value>//find the smallest node
Node<Key,Value>* AVLTree<Key,Value>::findSmallest() {
    if(root == nullptr){return nullptr;}
    Node<Key,Value>* temp=root;
    while(temp->Left!= nullptr)
    {
        temp=temp->Left;
    }
    return temp;
}

template<class Key,class Value>//find second largest node
Node<Key,Value>* AVLTree<Key,Value>::findSecondLargest() {
    if(root == nullptr){return nullptr;}
    if(root->Left== nullptr && root->Right== nullptr){return root;}
    Node<Key,Value>* temp=findLargest();
    if(temp->Left!=nullptr)
    {
        temp=temp->Left;
        while(temp->Right!=nullptr)
        {
            temp=temp->Right;
        }
        return temp;  
    }
    return temp->Parent;
}

template<class Key,class Value>//find second smallest node
Node<Key,Value>* AVLTree<Key,Value>::findSecondSmallest() {
    if(root == nullptr){return nullptr;}
    if(root->Left== nullptr && root->Right== nullptr){return root;}
    Node<Key,Value>* temp = findSmallest();
    if (temp->Right!=nullptr)
    {
        temp=temp->Right;
        while (temp->Left!= nullptr)
        {
            temp=temp->Left;
        }
        return temp;
    }
    return temp->Parent;
}

template<class Key,class Value>
Node<Key,Value>* AVLTree<Key,Value>::findThirdLargest() {
    if(root == nullptr){return nullptr;}
    if(root->Left== nullptr && root->Right== nullptr){return root;}
    Node<Key,Value>* temp=findSecondLargest();
    if(temp->Left!=nullptr)
    {
        temp=temp->Left;
        while(temp->Right!=nullptr)
        {
            temp=temp->Right;
        }
        return temp;  
    }
    if(temp->Parent==findLargest()&&temp->Parent->Parent!= nullptr) {return temp->Parent->Parent;}
    return temp->Parent;
}

template<class Key,class Value>//find second smallest node
Node<Key,Value>* AVLTree<Key,Value>::findThirdSmallest() {
    if(root == nullptr){return nullptr;}
    if(root->Left== nullptr && root->Right== nullptr){return root;}
    Node<Key,Value>* temp = findSecondSmallest();
    if (temp->Right!=nullptr)
    {
        temp=temp->Right;
        while (temp->Left!= nullptr)
        {
            temp=temp->Left;
        }
        return temp;
    }
    return temp->Parent;
}

template<class Key,class Value>//put all the items in array in the order of the numbers
void AVLTree<Key,Value>::InOrder(Node<Key,Value>* node,Node<Key,Value>** teamArr,int& index)
{
    if(node== nullptr){
        return;
    }
    InOrder(node->Left,teamArr,index);
    teamArr[index++]=node;
    InOrder(node->Right,teamArr,index);
}

template<class Key,class Value>//put all the items in array in the order of the numbers
void AVLTree<Key,Value>::PostOrderUpdateValue(Node<Key,Value>* node)
{
    if(node== nullptr){
        return;
    }
    PostOrderUpdateValue(node->Left);
    PostOrderUpdateValue(node->Right);
    updateValues(node);
    if(node->Left!=nullptr)
    {
        node->Left->Parent=node;
    }
    if(node->Right!=nullptr)
    {
        node->Right->Parent=node;
    }
}
#endif
