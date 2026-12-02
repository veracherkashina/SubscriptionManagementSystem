#include <iostream>
#include <string>
#include <clocale>
#include "Subscription.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "");

    vector<Tariff> tariffs = createTariffs();

    sort(tariffs.begin(), tariffs.end(),
        [](const Tariff& a, const Tariff& b) {
            return a.price < b.price;
        });

    string name;

    cout << "Vvedit imia korystuvacha: ";
    getline(cin, name);

    if (name.empty()) {
        name = "Korystuvach";
    }

    Subscription subscription(name);

    int choice;

    do {
        cout << "\n===============================\n";
        cout << " SYSTEMA KERUVANNIA PIDPYSKAMY\n";
        cout << "===============================\n";
        cout << "1. Vybraty taryf\n";
        cout << "2. Oplatyty pidpysku\n";
        cout << "3. Aktyvuvaty pidpysku\n";
        cout << "4. Pereviryty dostup\n";
        cout << "5. Vykorystaty servis\n";
        cout << "6. Prodovzhyty pidpysku\n";
        cout << "7. Symuliuvaty nesplatu\n";
        cout << "8. Vidkliuchyty dostup\n";
        cout << "9. Pokazaty informatsiiu\n";
        cout << "0. Vykhid\n";
        cout << "Vash vybir: ";

        cin >> choice;

        switch (choice) {
            case 1:
                subscription.chooseTariff(tariffs);
                break;
            case 2:
                subscription.pay();
                break;
            case 3:
                subscription.activate();
                break;
            case 4:
                subscription.checkAccess();
                break;
            case 5:
                subscription.useService();
                break;
            case 6:
                subscription.renew();
                break;
            case 7:
                subscription.simulateUnpaid();
                break;
            case 8:
                subscription.disable();
                break;
            case 9:
                subscription.showStatus();
                break;
            case 0:
                cout << "Dyakui za vykorystannia!\n";
                break;
            default:
                cout << "Nepravylnyi vybir!\n";
        }

    } while (choice != 0);

    return 0;
}