#pragma once
#include <iostream>
#include "Business.h"
using namespace std;
struct Application
{
    int applicationType;
    Business business;
    Branch branch;
};
struct PermitNode
{
    Application data;
    PermitNode* next;
};
class PermitQueue
{
private:
    PermitNode* front;
    PermitNode* rear;
public:
    PermitQueue();
    bool isEmpty();
    void enqueueBusiness(Business b);
    void enqueueBranch(Branch b);
    bool peek(Application& app);
    bool dequeue(Application& app);
    void displayApplications();
    ~PermitQueue();
};
PermitQueue::PermitQueue()
{
    front = NULL;
    rear = NULL;
}
bool PermitQueue::isEmpty()
{
    return front == NULL;
}
void PermitQueue::enqueueBusiness(Business b)
{
    Application app{};
    app.applicationType = 1;
    app.business = b;
    PermitNode* newNode = new PermitNode;
    newNode->data = app;
    newNode->next = NULL;
    if (rear == NULL)
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
    cout << "Business application added successfully!" << endl;
}
void PermitQueue::enqueueBranch(Branch b)
{
    Application app{};
    app.applicationType = 2;
    app.branch = b;
    PermitNode* newNode = new PermitNode;
    newNode->data = app;
    newNode->next = NULL;
    if (rear == NULL)
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
    }
    cout << "Branch application added successfully!" << endl;
}
bool PermitQueue::peek(Application& app)
{
    if (isEmpty())
    {
        return false;
    }
    app = front->data;
    return true;
}
bool PermitQueue::dequeue(Application& app)
{
    if (isEmpty())
    {
        cout << "No pending applications." << endl;
        return false;
    }
    PermitNode* temp = front;
    app = temp->data;
    front = front->next;
    if (front == NULL)
    {
        rear = NULL;
    }
    delete temp;
    return true;
}
void PermitQueue::displayApplications()
{
    if (isEmpty())
    {
        cout << "No pending applications." << endl;
        return;
    }
    PermitNode* temp = front;
    while (temp != NULL)
    {
        if (temp->data.applicationType == 1)
        {
            cout << "\nApplication Type: New Business";
            cout << "\nBusiness ID: " << temp->data.business.businessID;
            cout << "\nBusiness Name: " << temp->data.business.businessName;
            cout << "\nOwner Name: " << temp->data.business.ownerName;
            cout << "\nBusiness Type: " << temp->data.business.businessType;
        }
        else
        {
            cout << "\nApplication Type: New Branch";
            cout << "\nBranch ID: " << temp->data.branch.branchID;
            cout << "\nBusiness ID: " << temp->data.branch.businessID;
            cout << "\nZone: " << temp->data.branch.zone;
            cout << "\nMarket: " << temp->data.branch.market;
            cout << "\nTotal Tax: " << temp->data.branch.totalTax;
        }
        cout << "\n-----------------------------" << endl;
        temp = temp->next;
    }
}
PermitQueue::~PermitQueue()
{
    while (front != NULL)
    {
        PermitNode* temp = front;
        front = front->next;
        delete temp;
    }
    rear = NULL;
}