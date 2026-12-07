#pragma once
#include <iostream>
#include "Business.h"
using namespace std;

struct PermitNode
{
    Business data;
    PermitNode* next;

};

class PermitQueue
{
private:
    PermitNode* front;
    PermitNode* rear;

public:
    PermitQueue()
    {
        front = NULL;
        rear = NULL;
    }

    bool isEmpty()
    {
        return front == NULL;
    }

    void enqueue(Business b)
    {
        PermitNode* newNode = new PermitNode;

        newNode->data = b;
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

        cout << "Application added successfully!" << endl;
    }

    bool dequeue(Business& b)
    {
        if (isEmpty())
        {
            cout << "No pending applications." << endl;
            return false;
        }

        PermitNode* temp = front;

        b = temp->data;

        front = front->next;

        if (front == NULL)
        {
            rear = NULL;
        }

        delete temp;

        return true;
    }

    void displayApplications()
    {
        if (isEmpty())
        {
            cout << "No pending applications." << endl;
            return;
        }

        PermitNode* temp = front;

        while (temp != NULL)
        {
            cout << "\nBusiness ID: " << temp->data.businessID;
            cout << "\nBusiness Name: " << temp->data.businessName;
            cout << "\nOwner Name: " << temp->data.ownerName;
            cout << "\nBusiness Type: " << temp->data.businessType;
            cout << "\nZone: " << temp->data.zone;
            cout << "\nMarket: " << temp->data.market;
            cout << "\n-----------------------------" << endl;

            temp = temp->next;
        }
    }

    ~PermitQueue()
    {
        while (front != NULL)
        {
            PermitNode* temp = front;
            front = front->next;
            delete temp;


        }

        rear = NULL;
    }
};

