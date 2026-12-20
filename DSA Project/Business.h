#pragma once
#include <iostream>
#include <string>
using namespace std;
struct Business
{
    int businessID;
    string businessName;
    string ownerName;
    string businessType;
};
struct Branch
{
    int branchID;
    int businessID;
    string zone;
    string market;
    double totalTax;
};
struct Payment
{
    int paymentID;
    int branchID;
    double amountPaid;
    string paymentDate;
    int quarter;
    int year;
};