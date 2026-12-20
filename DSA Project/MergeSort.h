#pragma once
#include <iostream>
#include "Business.h"
using namespace std;
class MergeSort
{
private:
    static void merge(Branch arr[], int left, int mid, int right)
    {
        int n = right - left + 1;
        Branch* temp = new Branch[n];
        int i = left;
        int j = mid + 1;
        int k = 0;
        while (i <= mid && j <= right)
        {
            if (arr[i].totalTax >= arr[j].totalTax)
            {
                temp[k] = arr[i];
                i++;
            }
            else
            {
                temp[k] = arr[j];
                j++;
            }
            k++;
        }
        while (i <= mid)
        {
            temp[k] = arr[i];
            i++;
            k++;
        }
        while (j <= right)
        {
            temp[k] = arr[j];
            j++;
            k++;
        }
        for (int x = 0; x < n; x++)
        {
            arr[left + x] = temp[x];
        }
        delete[] temp;
    }
    static void sort(Branch arr[], int left, int right)
    {
        if (left < right)
        {
            int mid = left + (right - left) / 2;
            sort(arr, left, mid);
            sort(arr, mid + 1, right);
            merge(arr, left, mid, right);
        }
    }
public:
    static void sortByTax(Branch arr[], int size)
    {
        if (size > 1)
        {
            sort(arr, 0, size - 1);
        }
    }
};