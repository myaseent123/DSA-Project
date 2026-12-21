#include <iostream>
#include <string>
#include "Business.h"
#include "Linklist.h"
#include "BST.h"
#include "Queue.h"
#include "MergeSort.h"
#include "BusinessManager.h"
#include "TaxManager.h"
#include "PermitManager.h"
#include "FileManager.h"

using namespace std;

int main()
{
    // Creating Data Structures
    BusinessLinkedList businesses;
    BranchLinkedList branches;
    PaymentLinkedList payments;
    BST businessTree;
    PermitQueue permitQueue;

    // Creating Managers
    BusinessManager businessManager(businesses, branches, businessTree);
    TaxManager taxManager(branches, payments);
    PermitManager permitManager(permitQueue, businessManager);
    FileManager fileManager(businessManager, payments);

    // Loading Previous Data
    fileManager.loadData();

    int choice;

    do
    {
        cout << "\n====================================";
        cout << "\n          CITYBIZ SYSTEM";
        cout << "\n====================================";
        cout << "\n1. Register New Business";
        cout << "\n2. Add Business Branch";
        cout << "\n3. Display All Businesses";
        cout << "\n4. Display All Branches";
        cout << "\n5. Search Business";
        cout << "\n6. Search Branch";
        cout << "\n7. Record Tax Payment";
        cout << "\n8. Display Tax Details of Branch";
        cout << "\n9. Display Tax Details of Business";
        cout << "\n10. Apply for Business Permit";
        cout << "\n11. Apply for Branch Permit";
        cout << "\n12. Display Pending Applications";
        cout << "\n13. Process Permit Application";
        cout << "\n14. Sort Branches by Total Tax";
        cout << "\n15. Display All Payments";
        cout << "\n16. Save Data";
        cout << "\n0. Exit";
        cout << "\n====================================";
        cout << "\nEnter your choice: ";

        cin >> choice;
        cin.ignore(10000, '\n');

        switch (choice)
        {
        case 1:
        {
            Business b;

            cout << "\nEnter Business ID: ";
            cin >> b.businessID;
            cin.ignore(10000, '\n');

            cout << "Enter Business Name: ";
            getline(cin, b.businessName);

            cout << "Enter Owner Name: ";
            getline(cin, b.ownerName);

            cout << "Enter Business Type: ";
            getline(cin, b.businessType);

            businessManager.addBusiness(b);

            break;
        }

        case 2:
        {
            Branch b;

            cout << "\nEnter Branch ID: ";
            cin >> b.branchID;

            cout << "Enter Business ID: ";
            cin >> b.businessID;
            cin.ignore(10000, '\n');

            cout << "Enter Zone: ";
            getline(cin, b.zone);

            cout << "Enter Market: ";
            getline(cin, b.market);

            cout << "Enter Total Tax: ";
            cin >> b.totalTax;
            cin.ignore(10000, '\n');

            businessManager.addBranch(b);

            break;
        }

        case 3:
        {
            businessManager.displayBusinesses();
            break;
        }

        case 4:
        {
            businessManager.displayBranches();
            break;
        }

        case 5:
        {
            int id;

            cout << "\nEnter Business ID to search: ";
            cin >> id;
            cin.ignore(10000, '\n');

            Business* b = businessManager.searchBusiness(id);

            if (b != NULL)
            {
                cout << "\nBusiness Found!";
                cout << "\nBusiness ID: " << b->businessID;
                cout << "\nBusiness Name: " << b->businessName;
                cout << "\nOwner Name: " << b->ownerName;
                cout << "\nBusiness Type: " << b->businessType;
                businessManager.displayBranchesOfBusiness(id);
            }
            else
            {
                cout << "\nBusiness not found!";
            }

            break;
        }

        case 6:
        {
            int id;

            cout << "\nEnter Branch ID to search: ";
            cin >> id;
            cin.ignore(10000, '\n');

            Branch* b = businessManager.searchBranch(id);

            if (b != NULL)
            {
                cout << "\nBranch Found!";
                cout << "\nBranch ID: " << b->branchID;
                cout << "\nBusiness ID: " << b->businessID;
                cout << "\nZone: " << b->zone;
                cout << "\nMarket: " << b->market;
                cout << "\nTotal Tax: " << b->totalTax;
            }
            else
            {
                cout << "\nBranch not found!";
            }

            break;
        }

        case 7:
        {
            Payment p;

            cout << "\nEnter Payment ID: ";
            cin >> p.paymentID;

            cout << "Enter Branch ID: ";
            cin >> p.branchID;

            cout << "Enter Amount Paid: ";
            cin >> p.amountPaid;
            cin.ignore(10000, '\n');

            cout << "Enter Payment Date: ";
            getline(cin, p.paymentDate);

            cout << "Enter Quarter (1-4): ";
            cin >> p.quarter;

            cout << "Enter Year: ";
            cin >> p.year;
            cin.ignore(10000, '\n');

            taxManager.recordPayment(p);

            break;
        }

        case 8:
        {
            int id;

            cout << "\nEnter Branch ID: ";
            cin >> id;
            cin.ignore(10000, '\n');

            Branch* b = businessManager.searchBranch(id);

            if (b != NULL)
            {
                cout << "\n===== BRANCH TAX DETAILS =====";
                cout << "\nTotal Tax: "
                    << taxManager.getTotalTaxForBranch(id);

                cout << "\nCollected Tax: "
                    << taxManager.getCollectedTaxForBranch(id);

                cout << "\nPending Tax: "
                    << taxManager.getPendingTaxForBranch(id);
            }
            else
            {
                cout << "\nBranch not found!";
            }

            break;
        }

        case 9:
        {
            int id;

            cout << "\nEnter Business ID: ";
            cin >> id;
            cin.ignore(10000, '\n');

            Business* b = businessManager.searchBusiness(id);

            if (b != NULL)
            {
                cout << "\n===== BUSINESS TAX DETAILS =====";

                cout << "\nBusiness Name: "
                    << b->businessName;

                cout << "\nTotal Tax: "
                    << taxManager.getTotalTaxForBusiness(id);

                cout << "\nCollected Tax: "
                    << taxManager.getCollectedTaxForBusiness(id);

                cout << "\nPending Tax: "
                    << taxManager.getPendingTaxForBusiness(id);
            }
            else
            {
                cout << "\nBusiness not found!";
            }

            break;
        }

        case 10:
        {
            Business b;

            cout << "\nEnter Business ID: ";
            cin >> b.businessID;
            cin.ignore(10000, '\n');

            cout << "Enter Business Name: ";
            getline(cin, b.businessName);

            cout << "Enter Owner Name: ";
            getline(cin, b.ownerName);

            cout << "Enter Business Type: ";
            getline(cin, b.businessType);

            permitManager.applyForBusiness(b);

            break;
        }

        case 11:
        {
            Branch b;

            cout << "\nEnter Branch ID: ";
            cin >> b.branchID;

            cout << "Enter Business ID: ";
            cin >> b.businessID;
            cin.ignore(10000, '\n');

            cout << "Enter Zone: ";
            getline(cin, b.zone);

            cout << "Enter Market: ";
            getline(cin, b.market);

            cout << "Enter Total Tax: ";
            cin >> b.totalTax;
            cin.ignore(10000, '\n');

            permitManager.applyForBranch(b);

            break;
        }

        case 12:
        {
            permitManager.displayApplications();
            break;
        }

        case 13:
        {
            int approve;

            permitManager.displayApplications();

            cout << "\n1. Approve Application";
            cout << "\n2. Reject Application";
            cout << "\nEnter choice: ";

            cin >> approve;
            cin.ignore(10000, '\n');

            if (approve == 1)
            {
                permitManager.processNextApplication(true);
            }
            else if (approve == 2)
            {
                permitManager.processNextApplication(false);
            }
            else
            {
                cout << "\nInvalid choice!";
            }

            break;
        }

        case 14:
        {
            int count = 0;

            BranchNode* temp = branches.getHead();

            while (temp != NULL)
            {
                count++;
                temp = temp->next;
            }

            if (count == 0)
            {
                cout << "\nNo branches available!";
                break;
            }

            Branch* arr = new Branch[count];

            temp = branches.getHead();

            int i = 0;

            while (temp != NULL)
            {
                arr[i] = temp->data;
                i++;
                temp = temp->next;
            }

            MergeSort::sortByTax(arr, count);

            cout << "\n===== BRANCHES SORTED BY TOTAL TAX =====";

            for (int i = 0; i < count; i++)
            {
                cout << "\n\nBranch ID: " << arr[i].branchID;
                cout << "\nBusiness ID: " << arr[i].businessID;
                cout << "\nZone: " << arr[i].zone;
                cout << "\nMarket: " << arr[i].market;
                cout << "\nTotal Tax: " << arr[i].totalTax;
            }

            delete[] arr;

            break;
        }

        case 15:
        {
            cout << "\n===== ALL PAYMENTS =====";
            payments.displayPayments();

            break;
        }

        case 16:
        {
            fileManager.saveData();
            break;
        }

        case 0:
        {
            fileManager.saveData();
            cout << "\nCityBiz System Closed Successfully!";
            break;
        }

        default:
        {
            cout << "\nInvalid choice! Try again.";
        }

        }

    } while (choice != 0);

    return 0;
}