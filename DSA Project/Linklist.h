#pragma once

#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include "Business.h"
using namespace std;

struct Node
{
    Business data;
    Node* next;
};

class LinkedList
{
private:
    Node* head;

public:
    LinkedList()
    {
        head = NULL;
    }

    void insertBusiness(Business b)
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

        cout << "Business added successfully!" << endl;
    }

    void displayBusinesses()
    {
        if (head == NULL)
        {
            cout << "No businesses found." << endl;
            return;
        }

        Node* temp = head;

        while (temp != NULL)
        {
            cout << "\nBusiness ID: " << temp->data.businessID;
            cout << "\nBusiness Name: " << temp->data.businessName;
            cout << "\nOwner Name: " << temp->data.ownerName;
            cout << "\nBusiness Type: " << temp->data.businessType;
            cout << "\nZone: " << temp->data.zone;
            cout << "\nMarket: " << temp->data.market;
            cout << "\nTotal Tax: " << temp->data.totalTax;
            cout << "\nPaid Tax: " << temp->data.paidTax;
            cout << "\nRemaining Tax: " << temp->data.getRemainingTax();
            cout << "\n-----------------------------" << endl;

            temp = temp->next;
        }
    }

    bool searchBusiness(int id)
    {
        Node* temp = head;

        while (temp != NULL)
        {
            if (temp->data.businessID == id)
            {
                cout << "\nBusiness Found!";
                cout << "\nBusiness Name: " << temp->data.businessName;
                cout << "\nOwner Name: " << temp->data.ownerName << endl;
                return true;
            }

            temp = temp->next;
        }

        cout << "Business not found." << endl;
        return false;
    }

    void deleteBusiness(int id)
    {
        if (head == NULL)
        {
            cout << "No businesses available." << endl;
            return;
        }

        if (head->data.businessID == id)
        {
            Node* temp = head;
            head = head->next;
            delete temp;

            cout << "Business deleted successfully!" << endl;
            return;
        }

        Node* temp = head;

        while (temp->next != NULL)
        {
            if (temp->next->data.businessID == id)
            {
                Node* deleteNode = temp->next;
                temp->next = deleteNode->next;
                delete deleteNode;

                cout << "Business deleted successfully!" << endl;
                return;
            }

            temp = temp->next;
        }

        cout << "Business not found." << endl;
    }

    ~LinkedList()
    {
        Node* temp;

        while (head != NULL)
        {
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};

#endif
