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
    string zone;
    string market;
    double totalTax;
    double paidTax;
    double getRemainingTax()
    {
        return totalTax - paidTax;
    }
};