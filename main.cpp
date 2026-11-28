
//Day1 - LinkedList:
//
//	// 1- insert node after given node
//        void InsertAfter(int data, int afterData);
//        // 2- insert node before given node
//	void InsertBefore(int data, int beforeData);
//	// 3- get number of nodes
//        int GetCount();
//        // 4- get data in the given
//        4.a- int GetDataByIndex(int index);
//        //mylist.GetDataByIndex(0)
//        //mylist.GetDataByIndex(1)
//        //mylist.GetDataByIndex(2)
//        4.b- Overloading Operator for []
//        mylist[0]
//        mylist[1]


#include <iostream>
using namespace std;

class Node
{
public:
    Node* prev;
    Node* next;
    int data;
    Node(int data)
    {
        this->data = data;
        this->next = NULL;
        this->prev = NULL;
    }
};

class LinkedList
{
    Node* head;
    Node* tail;
    int index;

public:
    //Parameterless Constructor
    LinkedList()
    {
        head = tail = NULL;
        index = -1;
    }

    //  Destructor
    ~LinkedList()
    {
        Node* current = head;
        Node* currentold = NULL;
        while (current != NULL)
        {
            currentold = current;
            current = current->next;
            removeNode(currentold->data);
        }
        head = tail = NULL;
    }

    void add(int data)
    {
        Node* node = new Node(data);
        index = index + 1;
        if (head == NULL)
        {
            head = tail = node;
        }
        else
        {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
    }

    void display()
    {
        Node* current = head;
        if (current == NULL)
        {
            cout << "Linked list Empty" << endl;
            return;
        }
        while (current != NULL)
        {
            cout << current->data << "\t";
            current = current->next;
        }
        cout << endl;
    }

    bool searchNodeBydata(int data)
    {
        Node* node = getNodeUsingData(data);
        return node != NULL;
    }

    void removeNode(int data)
    {
        Node* node = getNodeUsingData(data);
        if (node == NULL)
        {
            cout << "Element Not found to delete" << endl;
            return;
        }
        index = index - 1;
        if (node == head)
        {
            if (tail == node)
            {
                tail = head = NULL;
            }
            else
            {
                head = head->next;
                head->prev = NULL;
            }
        }
        else if (node == tail)
        {
            tail = node->prev;
            tail->next = NULL;
        }
        else
        {
            Node* C = node->next;
            Node* B = node->prev;
            C->prev = B;
            B->next = C;
        }
        delete node;
    }


    //1- insert node after given node
//        void InsertAfter(int data, int afterData);
    void InsertAfter(int data, int afterData)
    {
        Node* target = getNodeUsingData(afterData);
        if (target == NULL)
        {
            cout << "Node " << afterData << " not found, cannot insert after it" << endl;
            return;
        }


        if (target == tail)
        {
            add(data);
            return;
        }

        Node* newNode = new Node(data);
        Node* nextNode = target->next;

        newNode->prev = target;
        newNode->next = nextNode;
        target->next = newNode;
        nextNode->prev = newNode;

        index = index + 1;
    }

    // 2- insert node before given node
//	void InsertBefore(int data, int beforeData);
    void InsertBefore(int data, int beforeData)
    {
        Node* target = getNodeUsingData(beforeData);
        if (target == NULL)
        {
            cout << "Node " << beforeData << " not found, cannot insert before it" << endl;
            return;
        }

        Node* newNode = new Node(data);


        if (target == head)
        {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }


        else
        {
            Node* previousNode = target->prev;

            newNode->next = target;
            newNode->prev = previousNode;
            previousNode->next = newNode;
            target->prev = newNode;
        }

        index = index + 1;
    }

    //3- get number of nodes
//        int GetCount();
    int GetCount()
    {
        return index + 1;
    }

    // 4- get data in the given
//        4.a- int GetDataByIndex(int index);
    int GetDataByIndex(int i)
    {
        if (i < 0 || i > index)
        {
            cout << "Index " << i << " out of range" << endl;
            return -1;
        }
        Node* current = head;
        for (int k = 0; k < i; k++)
        {
            current = current->next;
        }
        return current->data;
    }

    //4.b- Overloading Operator for []
    int operator[](int i)
    {
        return GetDataByIndex(i);
    }



private:
    Node* getNodeUsingData(int data)
    {
        Node* current = head;
        while (current != NULL)
        {
            if (current->data == data)
                return current;
            current = current->next;
        }
        return NULL;
    }
};

int main()
{
    LinkedList mylist;
    mylist.add(10);
    mylist.add(50);
    mylist.add(80);
    mylist.display();


    mylist.InsertAfter(60, 50);    // 10 50 60 80
    mylist.InsertAfter(99, 80);    // 10 50 60 80 99
    mylist.InsertBefore(5, 10);    // 5 10 50 60 80 99
    mylist.InsertBefore(55, 60);   // 5 10 50 55 60 80 99
    mylist.display();

    cout << "Count = " << mylist.GetCount() << endl;       // 7

    cout << "GetDataByIndex(0) = " << mylist.GetDataByIndex(0) << endl;               // 5
    cout << "GetDataByIndex(3) = " << mylist.GetDataByIndex(3) << endl;               // 55


    cout << mylist[0] << endl;                              // 5
    cout << mylist[6] << endl;                              // 99
    cout << mylist[10] << endl;                             // out of range

    return 0;
}
