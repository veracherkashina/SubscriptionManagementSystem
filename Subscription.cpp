#include "Subscription.h"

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

    cout << "Pidpysku uspishno aktyvovano!\n";
    cout << "Dostup nadano na " << daysLeft << " dniv.\n";
}

void Subscription::checkAccess() {
    if (daysLeft <= 0 && active) {
        active = false;
        blocked = true;
        paid = false;
    }

    if (active && paid && !blocked) {
        cout << "Dostup vidkryto. Mozhna korystuvatys servisom!\n";
    } else {
        cout << "Dostup zakryto. Pidpyska ne aktyvna.\n";
    }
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
        paid = true;
        active = true;
        blocked = false;
        daysLeft = selectedTariff.days;

        cout << "Pidpysku prodovzheno!\n";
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