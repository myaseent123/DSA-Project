#pragma once
#include <iostream>
#include "Business.h"
using namespace std;
struct Node
{
    Branch data;
    Node* next;
};
class LinkedList
{
private:
    Node* head;
public:
    LinkedList();
    void insertBranch(Branch b);
    void displayBranches();
    void displayBranchesOfBusiness(int id);
    bool searchBranch(int id);
    void deleteBranch(int id);
    ~LinkedList();
};
LinkedList::LinkedList()
{
    head = NULL;
}
void LinkedList::insertBranch(Branch b)
{
    Node* newNode = new Node;
    newNode->data = b;
    newNode->next = NULL;
    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        Node* temp = head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    cout << "Branch added successfully!" << endl;
}
void LinkedList::displayBranches()
{
    if (head == NULL)
    {
        cout << "No branches found." << endl;
        return;
    }
    Node* temp = head;
    while (temp != NULL)
    {
        cout << "\nBranch ID: " << temp->data.branchID;
        cout << "\nBusiness ID: " << temp->data.businessID;
        cout << "\nZone: " << temp->data.zone;
        cout << "\nMarket: " << temp->data.market;
        cout << "\nTotal Tax: " << temp->data.totalTax;
        cout << "\n-----------------------------" << endl;
        temp = temp->next;
    }
}
void LinkedList::displayBranchesOfBusiness(int id)
{
    Node* temp = head;
    bool found = false;
    while (temp != NULL)
    {
        if (temp->data.businessID == id)
        {
            cout << "\nBranch ID: " << temp->data.branchID;
            cout << "\nZone: " << temp->data.zone;
            cout << "\nMarket: " << temp->data.market;
            cout << "\nTotal Tax: " << temp->data.totalTax;
            cout << "\n-----------------------------" << endl;
            found = true;
        }
        temp = temp->next;
    }
    if (!found)
    {
        cout << "No branches found for this business." << endl;
    }
}
bool LinkedList::searchBranch(int id)
{
    Node* temp = head;
    while (temp != NULL)
    {
        if (temp->data.branchID == id)
        {
            cout << "\nBranch Found!";
            cout << "\nBranch ID: " << temp->data.branchID;
            cout << "\nBusiness ID: " << temp->data.businessID;
            cout << "\nZone: " << temp->data.zone;
            cout << "\nMarket: " << temp->data.market;
            cout << "\nTotal Tax: " << temp->data.totalTax << endl;
            return true;
        }
        temp = temp->next;
    }
    cout << "Branch not found." << endl;
    return false;
}
void LinkedList::deleteBranch(int id)
{
    if (head == NULL)
    {
        cout << "No branches available." << endl;
        return;
    }
    if (head->data.branchID == id)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
        cout << "Branch deleted successfully!" << endl;
        return;
    }
    Node* temp = head;
    while (temp->next != NULL)
    {
        if (temp->next->data.branchID == id)
        {
            Node* deleteNode = temp->next;
            temp->next = deleteNode->next;
            delete deleteNode;
            cout << "Branch deleted successfully!" << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "Branch not found." << endl;
}
LinkedList::~LinkedList()
{
    Node* temp;
    while (head != NULL)
    {
        temp = head;
        head = head->next;
        delete temp;
    }
}