#include <iostream>
using namespace std;

void waiterMenu() {
    int choice;
    do{
    cout << "\n1. Покажи менюто\n";
    cout << "2. Добави поръчка\n";
    cout << "3. Отмени поръчка\n";
    cout << "4. Покажи минали поръчки\n";
    cout << "5. Покажи минали поръчки(сортирани) и броя на поръчките на всеки артикул\n";
    cout << "6. Покажи оборотa\n";
    cout << "0. Изход\n";
    cout << "Избор: ";
    cin >> choice;

    switch (choice) {
    case 1: 
        showMenu(); 
        break;
    case 2: 
        addOrder(); 
        break;
    case 3: 
        cancelOrder();
        break;
    case 4: 
        showOrders();
        break;
    case 5: 
        showOrdersSorted();
        break;
    case 6: 
        showRevenue(); 
        break;
    case 0: 
        cout << "Изход...\n"; 
        break;
    default: 
        cout << "Невалиден избор!\n";
    }
    } while (choice != 0);
}

void managerMenu() {
    int choice;
    do {
        cout << "\n1. Покажи менюто\n";
        cout << "2. Добави поръчка\n";
        cout << "3. Отмени поръчка\n";
        cout << "4. Покажи минали поръчки\n";
        cout << "5. Покажи минали поръчки(сортирани) и броя на поръчките на всеки артикул\n";
        cout << "6. Покажи по колко от всичко има останалои\n";
        cout << "7. Изпиши даден продукт от склада\n";
        cout << "8. Добави даден продукт в склада\n";
        cout << "9. Покажи оборотa\n";
        cout << "10. Отчет за деня\n";
        cout << "11. Всички оборoти от дадена дата до момента\n";
        cout << "12. Добавяне на нов продукт в менюто\n";
        cout << "13. Премахване на продукт от менюто\n";
        cout << "0. Изход\n";
        cout << "Избор: ";

        cin >> choice;

        switch (choice) {
        case 1:
            showMenu();
            break;
        case 2:
            addOrder();
            break;
        case 3:
            cancelOrder();
            break;
        case 4:
            showOrders();
            break;
        case 5:
            showOrdersSorted();
            break;
        case 6:
            showProductsQuantity();
            break;
        case 7:
            removeFromWerehouse();
            break;
        case 8:
            addToWerehouse();
            break;
        case 9:
            showRevenue();
            break;
        case 10:
            showDailyReport();
            break;
        case 11:
            showAllRevenuesFromDateToNow();
            break;
        case 12:
            addMenuItem();
            break;
        case 13:
            removeMenuItem();
            break;
        case 0:
            cout << "Изход...\n";
            break;
        default:
            cout << "Невалиден избор!\n";
        }
    } while (choice != 0);
}

int main()
{
    int userType;
    cout << "Изберете вид потребител:\n1. Сервитьор\n2. Управител\nИзбор: ";
    cin >> userType;

    if (userType == 1) {
        waiterMenu();
    }
    else if (userType == 2) {
        managerMenu();
    }
    else {
        cout << "Невалиден избор!\n";
    }
}