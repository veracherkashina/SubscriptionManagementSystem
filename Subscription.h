#pragma once

#include "Tariff.h"
#include <ctime>

class Subscription {
private:
    string userName;
    Tariff selectedTariff;
    bool tariffSelected = false;
    bool paid = false;
    bool active = false;
    bool blocked = false;
    int daysLeft = 0;
    time_t endDate = 0;
    int usageCount = 0;

public:
    Subscription(string name);

    void chooseTariff(const vector<Tariff>& tariffs);
    void pay();
    void activate();
    void checkAccess();
    void useService();
    void renew();
    void simulateUnpaid();
    void disable();
    void showStatus();
    
    void saveToFile() const;
    bool loadFromFile(const vector<Tariff>& tariffs);
};