#include "Subscription.h"
#include <fstream>
#include <ctime>

Subscription::Subscription(string name) {
    userName = name;
}

void Subscription::chooseTariff(const vector<Tariff>& tariffs) {
    showTariffs(tariffs);

    int choice;
    cout << "Vyberit nomer taryfu: ";
    cin >> choice;

    auto it = find_if(tariffs.begin(), tariffs.end(),
        [choice](const Tariff& tariff) {
            return tariff.id == choice;
        });

    if (it == tariffs.end()) {
        cout << "Taryf ne znaideno!\n";
        return;
    }

    selectedTariff = *it;
    tariffSelected = true;
    paid = false;
    active = false;
    blocked = false;
    daysLeft = 0;

    cout << "Vy obrali taryf: "
         << selectedTariff.name << "\n";
}

void Subscription::pay() {
    if (!tariffSelected) {
        cout << "Spochatku vyberit taryf!\n";
        return;
    }

    if (paid && active) {
        cout << "Pidpyska vzhe oplachena ta aktyvna!\n";
        return;
    }

    cout << "Do splaty: " << selectedTariff.price << " grn\n";
    cout << "Pidtverdyty oplatu? (1 - tak, 0 - ni): ";

    int answer;
    cin >> answer;

    if (answer == 1) {
        paid = true;
        cout << "Oplata uspishna!\n";
    } else {
        cout << "Oplatu skasovano.\n";
    }
}

void Subscription::activate() {
    if (!tariffSelected) {
        cout << "Spochatku vyberit taryf!\n";
        return;
    }

    if (!paid) {
        cout << "Nemozhlyvo aktyvuvaty: pidpysku ne oplacheno!\n";
        return;
    }

    active = true;
    blocked = false;
    daysLeft = selectedTariff.days;
    endDate = time(nullptr) + selectedTariff.days * 24 * 60 * 60;

    cout << "Pidpysku uspishno aktyvovano!\n";
    cout << "Dostup nadano na " << daysLeft << " dniv.\n";
}
 
void Subscription::checkAccess() {
    if (!active) {
        cout << "Dostup ne aktyvnyi!\n";
        return;
    }

    time_t currentDate = time(nullptr);

    if (currentDate >= endDate) {
        active = false;
        paid = false;
        blocked = true;
        daysLeft = 0;

        cout << "Termin pidpysky zakinchyvsia!\n";
        cout << "Dostup zablokovano!\n";

        saveToFile();
        return;
    }

    daysLeft = static_cast<int>(
        (endDate - currentDate + 86399) / 86400
    );

    cout << "Dostup aktyvnyi!\n";
    cout << "Zalyshylosia dniv: " << daysLeft << "\n";
}

void Subscription::useService() {
    if (daysLeft <= 0 && active) {
        active = false;
        blocked = true;
        paid = false;
    }

    if (!active || !paid || blocked) {
        cout << "Dostup zakryto! Oplatit abo prodovzhit pidpysku.\n";
        return;
    }

    usageCount++;
    cout << "Vy vykorystaly servis!\n";
    cout << "Kilkist vykorystan: " << usageCount << "\n";
}

void Subscription::renew() {
    if (!tariffSelected) {
        cout << "Spochatku vyberit taryf!\n";
        return;
    }

    cout << "Vartist prodovzhennia: "
         << selectedTariff.price << " grn\n";
    cout << "Oplatyty prodovzhennia? (1 - tak, 0 - ni): ";

    int answer;
    cin >> answer;

    if (answer == 1) {
        time_t currentDate = time(nullptr);

        if (endDate > currentDate) {
            endDate += selectedTariff.days * 24 * 60 * 60;
        } else {
            endDate = currentDate + selectedTariff.days * 24 * 60 * 60;
        }

        paid = true;
        active = true;
        blocked = false;

        daysLeft = static_cast<int>(
            (endDate - currentDate + 86399) / 86400
        );

        cout << "Pidpysku uspishno prodovzheno!\n";
        cout << "Zalyshylosia dniv: " << daysLeft << "\n";
    } else {
        cout << "Prodovzhennia skasovano.\n";
    }
}

void Subscription::simulateUnpaid() {
    if (!tariffSelected) {
        cout << "Spochatku vyberit taryf!\n";
        return;
    }

    daysLeft = 0;
    paid = false;
    active = false;
    blocked = true;

    cout << "Termin pidpysky zavershyvsia. Dostup zablokovano.\n";
}

void Subscription::disable() {
    active = false;
    paid = false;
    blocked = true;
    daysLeft = 0;

    cout << "Dostup do servisu vidkliucheno.\n";
}

void Subscription::showStatus() {
    cout << "\n--- Informatsiia pro pidpysku ---\n";
    cout << "Korystuvach: " << userName << "\n";

    if (tariffSelected) {
        cout << "Taryf: " << selectedTariff.name << "\n";
    } else {
        cout << "Taryf: ne obrano\n";
    }

    cout << "Oplata: " << (paid ? "tak" : "ni") << "\n";
    cout << "Aktyvna: " << (active ? "tak" : "ni") << "\n";
    cout << "Zablokovana: " << (blocked ? "tak" : "ni") << "\n";
    cout << "Zalyshok dniv: " << daysLeft << "\n";
    cout << "Vykorystan servisu: " << usageCount << "\n";
}

void Subscription::saveToFile() const {
    ofstream file("SubscriptionData.txt");

    if (!file.is_open()) {
        cout << "Pomylka zberezhennia danykh!\n";
        return;
    }

    file << userName << "\n";
    file << tariffSelected << "\n";
    file << (tariffSelected ? selectedTariff.id : 0) << "\n";
    file << paid << "\n";
    file << active << "\n";
    file << blocked << "\n";
    file << daysLeft << "\n";
    file << usageCount << "\n";
    file << endDate << "\n";

    file.close();

    cout << "Dani uspishno zberezheni!\n";
}

bool Subscription::loadFromFile(const vector<Tariff>& tariffs) {
    ifstream file("SubscriptionData.txt");

    if (!file.is_open()) {
        cout << "Zberezhenykh danykh ne znaideno.\n";
        return false;
    }

    int selectedTariffId;

    getline(file, userName);

    file >> tariffSelected;
    file >> selectedTariffId;
    file >> paid;
    file >> active;
    file >> blocked;
    file >> daysLeft;
    file >> usageCount;
    file >> endDate;

    if (!file) {
        cout << "Pomylka chytannia danykh!\n";
        return false;
    }

    if (tariffSelected) {
        auto it = find_if(
            tariffs.begin(),
            tariffs.end(),
            [selectedTariffId](const Tariff& tariff) {
                return tariff.id == selectedTariffId;
            }
        );

        if (it == tariffs.end()) {
            cout << "Zberezhenyi taryf ne znaideno!\n";
            return false;
        }

        selectedTariff = *it;
    }

    file.close();

    cout << "Dani pidpysky uspishno zavantazheni!\n";
    return true;
}