#pragma once
#include <iostream>
#include "Queue.h"
#include "BusinessManager.h"
using namespace std;
class PermitManager
{
private:
    PermitQueue& permitQueue;
    BusinessManager& businessManager;
public:
    PermitManager(PermitQueue& q, BusinessManager& bm)
        : permitQueue(q), businessManager(bm)
    {
    }
    void applyForBusiness(Business b)
    {
        permitQueue.enqueueBusiness(b);
    }
    void applyForBranch(Branch b)
    {
        permitQueue.enqueueBranch(b);
    }
    void displayApplications()
    {
        cout << "\n===== PENDING PERMIT APPLICATIONS =====" << endl;
        permitQueue.displayApplications();
    }
    bool processNextApplication(bool approve)
    {
        Application app;
        if (!permitQueue.peek(app))
        {
            cout << "No pending applications!" << endl;
            return false;
        }
        if (!approve)
        {
            permitQueue.dequeue(app);
            cout << "Application rejected successfully!" << endl;
            return true;
        }
        bool success = false;
        if (app.applicationType == 1)
        {
            success = businessManager.addBusiness(app.business);
        }
        else if (app.applicationType == 2)
        {
            success = businessManager.addBranch(app.branch);
        }
        if (success)
        {
            permitQueue.dequeue(app);
            cout << "Application approved successfully!" << endl;
            return true;
        }
        cout << "Application could not be approved!" << endl;
        return false;
    }
};