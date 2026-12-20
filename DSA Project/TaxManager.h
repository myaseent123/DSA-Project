#pragma once
#include <iostream>
#include "Linklist.h"
using namespace std;
class TaxManager
{
private:
    BranchLinkedList& branches;
    PaymentLinkedList& payments;
public:
    TaxManager(BranchLinkedList& br, PaymentLinkedList& p)
        : branches(br), payments(p)
    {
    }
    bool recordPayment(Payment p)
    {
        Branch* branch = branches.searchBranch(p.branchID);
        if (branch == NULL)
        {
            cout << "Branch not found!" << endl;
            return false;
        }
        if (p.paymentID <= 0 || p.amountPaid <= 0 || p.quarter < 1 || p.quarter > 4 || p.year <= 0)
        {
            cout << "Invalid payment information!" << endl;
            return false;
        }
        PaymentNode* temp = payments.getHead();
        while (temp != NULL)
        {
            if (temp->data.paymentID == p.paymentID)
            {
                cout << "Payment ID already exists!" << endl;
                return false;
            }
            temp = temp->next;
        }
        double pending = getPendingTaxForBranch(p.branchID);
        if (p.amountPaid > pending)
        {
            cout << "Payment exceeds pending tax!" << endl;
            return false;
        }
        payments.insertPayment(p);
        cout << "Payment recorded successfully!" << endl;
        return true;
    }
    double getTotalTaxForBranch(int branchID)
    {
        Branch* branch = branches.searchBranch(branchID);
        if (branch == NULL)
        {
            return 0;
        }
        return branch->totalTax;
    }
    double getCollectedTaxForBranch(int branchID)
    {
        return payments.getTotalPaidForBranch(branchID);
    }
    double getPendingTaxForBranch(int branchID)
    {
        double totalTax = getTotalTaxForBranch(branchID);
        double paidTax = getCollectedTaxForBranch(branchID);
        double pending = totalTax - paidTax;
        if (pending < 0)
        {
            return 0;
        }
        return pending;
    }
    double getTotalTaxForBusiness(int businessID)
    {
        double total = 0;
        BranchNode* temp = branches.getHead();
        while (temp != NULL)
        {
            if (temp->data.businessID == businessID)
            {
                total += temp->data.totalTax;
            }
            temp = temp->next;
        }
        return total;
    }
    double getCollectedTaxForBusiness(int businessID)
    {
        double total = 0;
        BranchNode* temp = branches.getHead();
        while (temp != NULL)
        {
            if (temp->data.businessID == businessID)
            {
                total += payments.getTotalPaidForBranch(temp->data.branchID);
            }
            temp = temp->next;
        }
        return total;
    }
    double getPendingTaxForBusiness(int businessID)
    {
        double pending = getTotalTaxForBusiness(businessID) - getCollectedTaxForBusiness(businessID);
        if (pending < 0)
        {
            return 0;
        }
        return pending;
    }
};