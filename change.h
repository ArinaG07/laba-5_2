#pragma once
#include <iostream>
#include <utility>  
#include "contains.h"

using namespace std;

template<typename T>
bool change(const T& elem1, const T& elem2, T* array, size_t size) {

    if (!contains(elem1, array, size)) {
        cout << "Error: Element '" << elem1 << "' not found in array!" << endl;
        return false;
    }

    if (!contains(elem2, array, size)) {
        cout << "Error: Element '" << elem2 << "' not found in array!" << endl;
        return false;
    }

    if (elem1 == elem2) {
        cout << "Elements are the same, no change needed." << endl;
        return true;
    }

    size_t index1 = 0, index2 = 0;
    bool found1 = false, found2 = false;

    for (size_t i = 0; i < size; ++i) {
        if (array[i] == elem1 && !found1) {
            index1 = i;
            found1 = true;
        }

        if (array[i] == elem2 && !found2) {
            index2 = i;
            found2 = true;
        }
    }

    swap(array[index1], array[index2]);

    cout << "Successfully swapped '" << elem1 << "' and '" << elem2 << "'" << endl;
    return true;
}