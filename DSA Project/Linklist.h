#pragma once
#include <iostream>
#include "Business.h"
using namespace std;
struct BusinessNode
{
    Business data;
    BusinessNode* next;
};
struct BranchNode
{
    Branch data;
    BranchNode* next;
};
struct PaymentNode
{
    Payment data;
    PaymentNode* next;
};
class BusinessLinkedList
{
private:
    BusinessNode* head;
public:
    BusinessLinkedList()
    {
        head = NULL;
    }
    void insertBusiness(Business b)
    {
        BusinessNode* newNode = new BusinessNode;
        newNode->data = b;
        newNode->next = NULL;
        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            BusinessNode* temp = head;
            while (temp->next != NULL)
            {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
    Business* searchBusiness(int id)
    {
        BusinessNode* temp = head;
        while (temp != NULL)
        {
            if (temp->data.businessID == id)
            {
                return &temp->data;
            }
            temp = temp->next;
        }
        return NULL;
    }
    void displayBusinesses()
    {
        BusinessNode* temp = head;
        while (temp != NULL)
        {
            cout << "\nBusiness ID: " << temp->data.businessID;
            cout << "\nName: " << temp->data.businessName;
            cout << "\nOwner: " << temp->data.ownerName;
            cout << "\nType: " << temp->data.businessType;
            cout << "\n----------------------";
            temp = temp->next;
        }
    }
    BusinessNode* getHead()
    {
        return head;
    }
    ~BusinessLinkedList()
    {
        BusinessNode* temp;
        while (head != NULL)
        {
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};
class BranchLinkedList
{
private:
    BranchNode* head;
public:
    BranchLinkedList()
    {
        head = NULL;
    }
    void insertBranch(Branch b)
    {
        BranchNode* newNode = new BranchNode;
        newNode->data = b;
        newNode->next = NULL;
        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            BranchNode* temp = head;
            while (temp->next != NULL)
            {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
    Branch* searchBranch(int id)
    {
        BranchNode* temp = head;
        while (temp != NULL)
        {
            if (temp->data.branchID == id)
            {
                return &temp->data;
            }
            temp = temp->next;
        }
        return NULL;
    }
    void displayBranches()
    {
        BranchNode* temp = head;
        while (temp != NULL)
        {
            cout << "\nBranch ID: " << temp->data.branchID;
            cout << "\nBusiness ID: " << temp->data.businessID;
            cout << "\nZone: " << temp->data.zone;
            cout << "\nMarket: " << temp->data.market;
            cout << "\nTotal Tax: " << temp->data.totalTax;
            cout << "\n----------------------";
            temp = temp->next;
        }
    }
    void displayBranchesOfBusiness(int id)
    {
        BranchNode* temp = head;
        while (temp != NULL)
        {
            if (temp->data.businessID == id)
            {
                cout << "\nBranch ID: " << temp->data.branchID;
                cout << "\nZone: " << temp->data.zone;
                cout << "\nMarket: " << temp->data.market;
                cout << "\nTotal Tax: " << temp->data.totalTax;
                cout << "\n----------------------";
            }
            temp = temp->next;
        }
    }
    BranchNode* getHead()
    {
        return head;
    }
    ~BranchLinkedList()
    {
        BranchNode* temp;
        while (head != NULL)
        {
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};
class PaymentLinkedList
{
private:
    PaymentNode* head;
public:
    PaymentLinkedList()
    {
        head = NULL;
    }
    void insertPayment(Payment p)
    {
        PaymentNode* newNode = new PaymentNode;
        newNode->data = p;
        newNode->next = NULL;
        if (head == NULL)
        {
            head = newNode;
        }
        else
        {
            PaymentNode* temp = head;
            while (temp->next != NULL)
            {
                temp = temp->next;
            }
            temp->next = newNode;
        }
    }
    void displayPayments()
    {
        PaymentNode* temp = head;
        while (temp != NULL)
        {
            cout << "\nPayment ID: " << temp->data.paymentID;
            cout << "\nBranch ID: " << temp->data.branchID;
            cout << "\nAmount Paid: " << temp->data.amountPaid;
            cout << "\nPayment Date: " << temp->data.paymentDate;
            cout << "\nQuarter: " << temp->data.quarter;
            cout << "\nYear: " << temp->data.year;
            cout << "\n----------------------";
            temp = temp->next;
        }
    }
    double getTotalPaidForBranch(int id)
    {
        double total = 0;
        PaymentNode* temp = head;
        while (temp != NULL)
        {
            if (temp->data.branchID == id)
            {
                total += temp->data.amountPaid;
            }
            temp = temp->next;
        }
        return total;
    }
    PaymentNode* getHead()
    {
        return head;
    }
    ~PaymentLinkedList()
    {
        PaymentNode* temp;
        while (head != NULL)
        {
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};