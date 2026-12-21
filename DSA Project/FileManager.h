#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include "BusinessManager.h"
#include "Linklist.h"
using namespace std;
class FileManager
{
private:
    BusinessManager& businessManager;
    PaymentLinkedList& payments;
public:
    FileManager(BusinessManager& bm, PaymentLinkedList& p)
        : businessManager(bm), payments(p)
    {
    }
void saveData()
    {
        saveBusinesses();
        saveBranches();
        savePayments();
    }
    void loadData()
    {
        loadBusinesses();
        loadBranches();
        loadPayments();
    }
    void saveBusinesses()
    {
        ofstream file("businesses.txt");
        if (!file)
        {
            cout << "Unable to open businesses.txt!" << endl;
            return;
        }
        BusinessNode* temp = businessManager.getBusinessListHead();
        while (temp != NULL)
        {
            file << temp->data.businessID << "|" << temp->data.businessName << "|" << temp->data.ownerName << "|" << temp->data.businessType << endl;
            temp = temp->next;
        }
        file.close();
        cout << "Businesses saved successfully!" << endl;
    }
    void saveBranches()
    {
        ofstream file("branches.txt");
        if (!file)
        {
            cout << "Unable to open branches.txt!" << endl;
            return;
        }
        BranchNode* temp = businessManager.getBranchListHead();
        while (temp != NULL)
        {
            file << temp->data.branchID << "|" << temp->data.businessID << "|" << temp->data.zone << "|" << temp->data.market << "|" << temp->data.totalTax << endl;
            temp = temp->next;
        }
        file.close();
        cout << "Branches saved successfully!" << endl;
    }
    void savePayments()
    {
        ofstream file("payments.txt");
        if (!file)
        {
            cout << "Unable to open payments.txt!" << endl;
            return;
        }
        PaymentNode* temp = payments.getHead();
        while (temp != NULL)
        {
            file << temp->data.paymentID << "|" << temp->data.branchID << "|" << temp->data.amountPaid << "|" << temp->data.paymentDate << "|" << temp->data.quarter << "|" << temp->data.year << endl;
            temp = temp->next;
        }
        file.close();
        cout << "Payments saved successfully!" << endl;
    }
    void loadBusinesses()
    {
        ifstream file("businesses.txt");
        if (!file)
        {
            cout << "Businesses file not found. Starting with empty data." << endl;
            return;
        }
        string line;
        while (getline(file, line))
        {
            try
            {
                stringstream ss(line);
                string field;
                Business b;
                getline(ss, field, '|');
                b.businessID = stoi(field);
                getline(ss, b.businessName, '|');
                getline(ss, b.ownerName, '|');
                getline(ss, b.businessType);
                businessManager.addBusiness(b);
            }
            catch (...)
            {
                cout << "Invalid business record skipped." << endl;
            }
        }
        file.close();
        cout << "Businesses loaded successfully!" << endl;
    }
    void loadBranches()
    {
        ifstream file("branches.txt");
        if (!file)
        {
            cout << "Branches file not found. Starting with empty data." << endl;
            return;
        }
        string line;
        while (getline(file, line))
        {
            try
            {
                stringstream ss(line);
                string field;
                Branch b;
                getline(ss, field, '|');
                b.branchID = stoi(field);
                getline(ss, field, '|');
                b.businessID = stoi(field);
                getline(ss, b.zone, '|');
                getline(ss, b.market, '|');
                getline(ss, field);
                b.totalTax = stod(field);
                businessManager.addBranch(b);
            }
            catch (...)
            {
                cout << "Invalid branch record skipped." << endl;
            }
        }
        file.close();
        cout << "Branches loaded successfully!" << endl;
    }
    void loadPayments()
    {
        ifstream file("payments.txt");
        if (!file)
        {
            cout << "Payments file not found. Starting with empty data." << endl;
            return;
        }
        string line;
        while (getline(file, line))
        {
            try
            {
                stringstream ss(line);
                string field;
                Payment p;
                getline(ss, field, '|');
                p.paymentID = stoi(field);
                getline(ss, field, '|');
                p.branchID = stoi(field);
                getline(ss, field, '|');
                p.amountPaid = stod(field);
                getline(ss, p.paymentDate, '|');
                getline(ss, field, '|');
                p.quarter = stoi(field);
                getline(ss, field);
                p.year = stoi(field);
                Branch* branch = businessManager.searchBranch(p.branchID);
                if (branch != NULL &&
                    p.paymentID > 0 &&
                    p.amountPaid > 0 &&
                    p.quarter >= 1 && p.quarter <= 4 &&
                    p.year > 0)
                {
                    payments.insertPayment(p);
                }
                else
                {
                    cout << "Invalid payment record skipped." << endl;
                }
            }
            catch (...)
            {
                cout << "Invalid payment record skipped." << endl;
            }
        }
        file.close();
        cout << "Payments loaded successfully!" << endl;
    }
};