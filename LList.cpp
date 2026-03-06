/*
Daniel Nguyen
dal653718

Worked on searchNode and insertNode (given valid index pos for insert)

Anna Lattanzi
dal012711

Worked on deleteNodePos which deletes a node at valid index pos
*/

#include <iostream>
using namespace std;

struct node
{
    int num;
    node *next;
};

void addNode(node *&);
void deleteNode(node *&, int);
void printList(node *);
int searchNode(node *, int);
void insertNode(node *&, int, int);
void deleteNodePos(node *&, int);

int main()
{
    int menu;
    node *head = nullptr;

    do
    {
        cout << "1. Add Node\n"
            << "2. Delete Node\n"
            << "3. Print List\n"
            << "4. Delete Node at Pos\n"
            << "5. Quit\n\n"
            << "Please pick an operation for the linked list: ";
        cin >> menu;

        if (menu == 1){
            addNode(head);
        }
        else if (menu == 2){
            int num2del;
            cout << "What number would you like to delete";
            cin >> num2del;
            deleteNode(head, num2del);
        }
        else if (menu == 3){
            printList(head);
        }
        else if(menu == 4){
            int p;
            cout << "What position would you like to delete at?";
            cin >> p;
            deleteNodePos(head, p);
        }

    } while (menu != 5);

    // testing
    cout << "12 @ index... " << searchNode(head, 12) << endl;

    insertNode(head, 9, 0);
    printList(head);
    //insertNode(head, 7, 5);
    //printList(head);
    //insertNode(head, 911, 2);
    //printList(head);

    //deleteNodePos(head);
    //printList(head);

}

// remove node at index
void deleteNodePos(node *&head, int pos)
{
    if(head == nullptr)
    {
        cout << "Empty list, nothing to remove";
        return;
    }
    
    node *ptr = head;
    if(pos == 0)
    {
        head = head -> next;
        ptr -> next = nullptr;
        delete ptr;
        return;
    }
    int i = 0;
    while(ptr -> next != nullptr)
    {
        if(i + 1 == pos)
        {
            node* hold = ptr -> next;
            ptr -> next = hold -> next;
            hold -> next = nullptr;
            delete hold;
            return;
        }
        i++;
        ptr = ptr -> next;
    }
    cout << "Invalid position";
}

// assuming valid index
void insertNode(node *&head, int num, int index) {

    // previous node
    node *prev = nullptr;

    // create new node with number
    node *data = new node;
    data->num = num;
    data->next = nullptr;

    node *curr = head;
    for (int i = 0; i < index; i++) {
        // store prev
        prev = curr;
        // since we assuming the index is valid, im not checking for nullptr's
        curr = curr->next;
    }

    data->next = curr;

    if (prev != nullptr) {
        prev->next = data;
    } else {
        head = data;
    }
}

int searchNode(node *head, int num) {
    node *curr = head;
    int index = 0;

    if (curr == nullptr) {
        return -1;
    }

    if (curr->num == num) return 0;

    // if current node does not have num
    while (curr->num != num) {
        // go next
        //cout << index << endl;
        index++;
        curr = curr->next;

        // if next doesn't exist, return -1
        if (curr == nullptr) return -1;
        // if it does return index
        if (curr->num == num) return index;
    }

    return -1;
}


void printList(node *head)
{
    node *ptr = head;
    while (ptr != nullptr)
    {
        cout << ptr->num << " ";
        ptr = ptr->next;
    }
    cout << endl;
}
void addNode(node *&head)
{
    node *A = new node, *ptr = head;

    cout << "Enter the value for the node: ";
    cin >> A->num;
    A->next = nullptr;

    ptr = head;
    if (head == nullptr)
    {
         head = A;
         return;
    }
    else if (A->num < head->num)
    {
        A->next = head;
        head = A;
        return;
    }
    else
    {
        while (ptr->next != nullptr)
        {
            if (ptr->next->num > A->num)
            {
                A->next = ptr->next;
                ptr->next = A;
                return;
            }
            ptr = ptr->next;
        }
    }

    //if (ptr->next == nullptr)
        ptr->next = A;
}

void deleteNode(node *&head, int del)
{
    node *ptr = head;

    if (head == nullptr)
    {
        cout << "Nothing to delete";
        return;
    }
    else if (del == head->num)
    {
        head = head->next;
        ptr->next = nullptr;
        delete ptr;
        return;
    }
    else
    {
        while (ptr->next != nullptr)
        {
            if (ptr->next->num == del)
            {
                node *hold = ptr->next;
                ptr->next = ptr->next->next;
                hold->next = nullptr;
                delete hold;
                return;
            }
            ptr = ptr->next;
        }

    }
    cout << "Number is not in list";
}