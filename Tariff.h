#pragma once

#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

struct Tariff {
    int id;
    string name;
    double price;
    int days;
};

inline vector<Tariff> createTariffs() {
    return {
        {1, "Bazovyi", 99, 30},
        {2, "Standart", 199, 30},
        {3, "Premium", 299, 30}
    };
}

inline void showTariffs(const vector<Tariff>& tariffs) {
    cout << "\n--- Spysok taryfiv ---\n";

    for (const Tariff& tariff : tariffs) {
        cout << tariff.id << ". " << tariff.name
             << " | Tsina: " << tariff.price
             << " grn | Termin: " << tariff.days
             << " dniv\n";
    }
}