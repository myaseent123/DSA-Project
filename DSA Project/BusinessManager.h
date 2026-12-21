#pragma once
#include <iostream>
#include "Linklist.h"
#include "BST.h"
using namespace std;
class BusinessManager
{
private:
    BusinessLinkedList& businesses;
    BranchLinkedList& branches;
    BST& businessTree;
public:
    BusinessManager(BusinessLinkedList& b,
        BranchLinkedList& br,
        BST& tree)
        : businesses(b), branches(br), businessTree(tree)
    {

    }
    bool addBusiness(Business b)
    {
        if (businessTree.searchID(b.businessID))
        {
            cout << "Business ID already exists!" << endl;
            return false;
        }
        if (!businessTree.insertID(b.businessID))
        {
            cout << "Business ID already exists!" << endl;
            return false;
        }
        businesses.insertBusiness(b);
        cout << "Business registered successfully!" << endl;
        return true;
    }
    bool addBranch(Branch b)
    {
        if (!businessTree.searchID(b.businessID))
        {
            cout << "Business does not exist!" << endl;
            return false;
        }
        if (branches.searchBranch(b.branchID) != NULL)
        {
            cout << "Branch ID already exists!" << endl;
            return false;
        }
        if (b.totalTax < 0)
        {
            cout << "Invalid tax amount!" << endl;
            return false;
        }
        branches.insertBranch(b);
        cout << "Branch added successfully!" << endl;
        return true;
    }
    Business* searchBusiness(int id)
    {
        if (!businessTree.searchID(id))
        {
            return NULL;
        }
        return businesses.searchBusiness(id);
    }
    Branch* searchBranch(int id)
    {
        return branches.searchBranch(id);
    }
    void displayBusinesses()
    {
        cout << "\n===== ALL BUSINESSES =====" << endl;
        businesses.displayBusinesses();
    }
    void displayBranches()
    {
        cout << "\n===== ALL BRANCHES =====" << endl;
        branches.displayBranches();
    }
    void displayBranchesOfBusiness(int id)
    {
        if (!businessTree.searchID(id))
        {
            cout << "Business not found!" << endl;
            return;
        }
        cout << "\n===== BUSINESS BRANCHES =====" << endl;
        branches.displayBranchesOfBusiness(id);
    }
    void displayBusinessIDs()
    {
        businessTree.displayIDs();
    }
    BusinessNode* getBusinessListHead()
    {
        return businesses.getHead();
    }
    BranchNode* getBranchListHead()
    {
        return branches.getHead();
    }
};