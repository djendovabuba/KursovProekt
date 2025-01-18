#include <iostream>
#include <fstream>

using namespace std;

char currentDate[11] = "01.01.2025";// Текуща дата
double dailyRevenue = 0;// Оборот за деня

char menu[50][30];// Меню (до 50 артикула с име до 30 символа)
double menuPrices[50];// Цени на артикулите
int menuSize = 0;// Брой артикули в менюто

char orders[100][2][30];// Поръчки (до 100): [име на артикул][дата]
int orderCount = 0;// Брой поръчки

char warehouse[50][2][30];// Склад: [име на продукт][количество]
int warehouseSize = 0;// Брой продукти в склада

char* my_strcpy(char* dest,const char* src) {
    if (dest == nullptr)
        return nullptr;
    if (src == nullptr)
        return dest;

    while ((*dest++ = *src++) != '\0')
        ;
    return dest;
}

int my_strcmp(const char* str1,const char* str2) {
    unsigned char c1, c2;
    int diff;

    do {
        c1 = (unsigned char)*str1++;
        c2 = (unsigned char)*str2++;
        diff = c1 - c2;
    } while ((diff == 0) && (c1 != '\0'));

    return diff;
}

void intToStr(int number, char* str) {
    int i = 0;

    if (number == 0) {
        str[i++] = '0';
    }
    else {
        // extracting the digits
        while (number > 0) {
            str[i++] = (number % 10) + '0';
            number /= 10;
        }
    }
    str[i] = '\0'; // string completion

    // reversing the order of the digits
    for (int j = 0; j < i / 2; j++) {
        char tmp = str[j];
        str[j] = str[i - 1 - j];
        str[i - 1 - j] = tmp;
    }
}

int my_strlen(const char* str) {

    size_t counter = 0;

    while (str[counter++] != '\0');

    return counter--;
}

bool isValidDate(const char* date) {
    // format check DD.MM.YYYY
    if (my_strlen(date) != 10 || date[2] != '.' || date[5] != '.') {
        return false;
    }

    int day = (date[0] - '0') * 10 + (date[1] - '0');
    int month = (date[3] - '0') * 10 + (date[4] - '0');
    int year = (date[6] - '0') * 1000 + (date[7] - '0') * 100 + (date[8] - '0') * 10 + (date[9] - '0');

    if (year < 2000 || year > 9999 || month < 1 || month > 12) {
        return false;
    }

    int daysInMonth;
    switch (month) {
    case 1: 
    case 3: 
    case 5: 
    case 7: 
    case 8: 
    case 10: 
    case 12:
        daysInMonth = 31; 
        break;
    case 4: 
    case 6: 
    case 9: 
    case 11:
        daysInMonth = 30; 
        break;
    case 2:
        daysInMonth = (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) ? 29 : 28;
        break;
    default:
        return false;
    }

    return day >= 1 && day <= daysInMonth;
}


int findInMenu(const char* item) {
    for (int i = 0; i < menuSize; i++) {
        if (my_strcmp(menu[i], item) == 0) 
            return i;
    }
    return 0; // Not found
}

int findInWarehouse(const char* item) {
    for (int i = 0; i < warehouseSize; i++) {
        if (my_strcmp(warehouse[i][0], item) == 0) 
            return i;
    }
    return 0; // Not found
}

void addMenuItem() {
    char item[30];
    double price;

    cout << "Enter item name: ";
    cin >> item;
    cout << "Enter item price: ";
    cin >> price;

    my_strcpy(menu[menuSize], item);
    menuPrices[menuSize] = price;
    menuSize++;
    cout << "Item added to menu.\n";

    ofstream menuFile("menu.txt");
    if (!menuFile) {
        cout << "Error: Unable to save menu.\n";
        return;
    }
    menuFile << item << " " << price << endl;
    menuFile.close();
}

void removeMenuItem() {
    char item[30];
    cout << "Enter item name to remove: ";
    cin >> item;

    int index = findInMenu(item);
    if (index == 0) {
        cout << "Item not found in the menu.\n";
        return;
    }

    for (int i = index; i < menuSize - 1; i++) {
        my_strcpy(menu[i], menu[i + 1]);
        menuPrices[i] = menuPrices[i + 1];
    }
    menuSize--;
    cout << "Item removed from menu.\n";

    //overwriting the file
    ofstream menuFile("menu.txt");
    if (!menuFile) {
        cout << "Error: Unable to save menu.\n";
        return;
    }
    for (int i = 0; i < menuSize; i++) {
        menuFile << menu[i] << " " << menuPrices[i] << endl;
    }
    menuFile.close();
}

void showOrdersSorted() {
    // copying orders
    char sortedOrders[100][30];
    int orderCounts[100] = { 0 };
    int sortedOrderCount = 0;

    for (int i = 0; i < orderCount; i++) {
        bool found = false;
        for (int j = 0; j < sortedOrderCount; j++) {
            if (my_strcmp(orders[i][0], sortedOrders[j]) == 0) {
                orderCounts[j]++;
                found = true;
                break;
            }
        }
        if (!found) {
            my_strcpy(sortedOrders[sortedOrderCount], orders[i][0]);
            orderCounts[sortedOrderCount] = 1;
            sortedOrderCount++;
        }
    }

    // alphabetical sorting
    for (int i = 0; i < sortedOrderCount - 1; i++) {
        for (int j = i + 1; j < sortedOrderCount; j++) {
            if (my_strcmp(sortedOrders[i], sortedOrders[j]) > 0) {
                char temp[30];
                int tempCount;

                my_strcpy(temp, sortedOrders[i]);
                my_strcpy(sortedOrders[i], sortedOrders[j]);
                my_strcpy(sortedOrders[j], temp);

                tempCount = orderCounts[i];
                orderCounts[i] = orderCounts[j];
                orderCounts[j] = tempCount;
            }
        }
    }

    // showing sorted orders
    cout << "Sorted orders:\n";
    for (int i = 0; i < sortedOrderCount; i++) {
        cout << sortedOrders[i] << ": " << orderCounts[i] << endl;
    }
}

void showDailyReport() {
    // save revenue for this date
    ofstream revenueFile("revenues.txt");
    if (revenueFile) {
        revenueFile << currentDate << " " << dailyRevenue << endl;
        revenueFile.close();
    }
    else {
        cout << "Error: Unable to save daily revenue.\n";
        return;
    }

    // reset daily revenue
    dailyRevenue = 0;

    // update the date
    int day = (currentDate[0] - '0') * 10 + (currentDate[1] - '0');
    int month = (currentDate[3] - '0') * 10 + (currentDate[4] - '0');
    int year = (currentDate[6] - '0') * 1000 + (currentDate[7] - '0') * 100 + (currentDate[8] - '0') * 10 + (currentDate[9] - '0');

    day++;
    if ((month == 2 && ((year % 4 == 0 && day > 29) || (year % 4 != 0 && day > 28))) ||
        (month == 4 || month == 6 || month == 9 || month == 11) && day > 30 ||
        day > 31) {
        day = 1;
        month++;
        if (month > 12) {
            month = 1;
            year++;
        }
    }

    currentDate[0] = (day / 10) + '0';
    currentDate[1] = (day % 10) + '0';
    currentDate[3] = (month / 10) + '0';
    currentDate[4] = (month % 10) + '0';
    currentDate[6] = (year / 1000) + '0';
    currentDate[7] = ((year / 100) % 10) + '0';
    currentDate[8] = ((year / 10) % 10) + '0';
    currentDate[9] = (year % 10) + '0';

    cout << "End of the day. The date is now updated to: " << currentDate << endl;
}

void showRevenuesFromDate(const char* startDate) {
    ifstream revenueFile("revenues.txt");
    if (!revenueFile) {
        cout << "Error: Unable to read revenues file.\n";
        return;
    }

    cout << "Revenues from " << startDate << " to now:\n";

    char date[11];
    double revenue;
    bool hasRevenues = false;

    while (revenueFile >> date >> revenue) {
        if (my_strcmp(date, startDate) >= 0) {
            cout << date << ": " << revenue << " lv.\n";
            hasRevenues = true;
        }
    }

    if (!hasRevenues) {
        cout << "No revenues found for the given period.\n";
    }

    revenueFile.close();
}

void addToWarehouse() {
    char product[30];
    int quantity;

    cout << "Enter product name: ";
    cin >> product;
    cout << "Enter quantity to add: ";
    cin >> quantity;

    int index = findInWarehouse(product);

    if (index == 0) {
        // adding new product
        my_strcpy(warehouse[warehouseSize][0], product);

        intToStr(quantity, warehouse[warehouseSize][1]);
        warehouseSize++;
        cout << "Product added to warehouse.\n";
    }
    else {
        // increase in quantity
        int currentQuantity = 0;
        char* ptr = warehouse[index][1];
        while (*ptr) {
            currentQuantity = currentQuantity * 10 + (*ptr - '0');
            ptr++;
        }

        currentQuantity += quantity;

        intToStr(currentQuantity, warehouse[index][1]);
        cout << "Product quantity updated.\n";

        ofstream warehouseFile("warehouse.txt");
        if (!warehouseFile) {
            cout << "Error: Unable to save warehouse.\n";
            return;
        }
        for (int i = 0; i < warehouseSize; i++) {
            warehouseFile << warehouse[i][0] << " " << warehouse[i][1] << endl;
        }
        warehouseFile.close();
    }
}

void removeFromWarehouse() {
    char product[30];
    int quantity;

    cout << "Enter product name: ";
    cin >> product;
    cout << "Enter quantity to remove: ";
    cin >> quantity;

    int index = findInWarehouse(product);
    if (index == 0) {
        cout << "Product not found in the warehouse.\n";
        return;
    }

    int currentQuantity = 0;
    char* ptr = warehouse[index][1];
    while (*ptr) {
        currentQuantity = currentQuantity * 10 + (*ptr - '0');
        ptr++;
    }

    if (quantity > currentQuantity) {
        cout << "Not enough stock to remove.\n";
        return;
    }

    currentQuantity -= quantity;

    intToStr(currentQuantity, warehouse[index][1]);

    cout << "Product removed successfully.\n";

    ofstream warehouseFile("warehouse.txt");
    if (!warehouseFile) {
        cout << "Error: Unable to save warehouse.\n";
        return;
    }
    for (int i = 0; i < warehouseSize; i++) {
        warehouseFile << warehouse[i][0] << " " << warehouse[i][1] << endl;
    }
    warehouseFile.close();
}

void cancelOrder() {
    int index;
    cout <<  "Enter index of the order to cancel:";
    cin >> index;

    if (index<1 || index>orderCount) {
        cout << "Invalid order index!";
        return;
    }
    //reduction in daily revenue
    int menuIndex = findInMenu(orders[index - 1][0]);
    if (menuIndex != 0) {
        dailyRevenue -= menuPrices[menuIndex];
    }
    //cancel order
    for (int i = index - 1; i < orderCount - 1; i++) {
        my_strcpy(orders[i][0], orders[i + 1][0]);
        my_strcpy(orders[i][1], orders[i + 1][1]);
    }
    orderCount--;
    cout << "Order canceled successfully.\n";

    ofstream ordersFile("orders.txt");
    if (!ordersFile) {
        cout << "Error: Unable to save orders.\n";
        return;
    }
    for (int i = 0; i < orderCount; i++) {
        ordersFile << orders[i][0] << " " << orders[i][1] << endl;
    }
    ordersFile.close();
}

void addOrder() {
    char item[30];
    cout << "Enter item name: ";
    cin >> item;

    int index = findInMenu(item);
    if (index == 0) {
        cout << "The item does not exist in the menu.\n";
        return;
    }

    int warehouseIndex = findInWarehouse(item);
    if (warehouseIndex == 0) {
        cout << "this item is out of stock.\n";
        return;
    }

    my_strcpy(orders[orderCount][0], item);
    my_strcpy(orders[orderCount][1], currentDate);
    orderCount++;

    dailyRevenue += menuPrices[index];
    cout << "Order added successfully.\n";

    ofstream ordersFile("orders.txt", ios::app);
    if (!ordersFile) {
        cout << "Error: Unable to save orders.\n";
        return;
    }
    ordersFile << item << " " << currentDate << endl;
    ordersFile.close();
}

void showMenu() {
    cout << "Menu:\n";
    for (int i = 0; i < menuSize; i++) {
        cout << i + 1 << ". " << menu[i] << " - " << menuPrices[i] << " лв.\n";
    }
}

void showOrders() {
    cout << "Orders:\n";
    for (int i = 0; i < orderCount; i++) {
        cout << i + 1 << ". " << orders[i][0] << " - " << orders[i][1] << endl;
    }
}

void showProductsQuantity() {
    cout << "Warehouse stock:\n";
    for (int i = 0; i < warehouseSize; i++) {
        cout << warehouse[i][0] << ": " << warehouse[i][1] << endl;
    }
}


void showRevenue() {
    cout << "Daily revenue: " << dailyRevenue << " лв.\n";
}

void waiterMenu() {
    int choice;
    do{
    cout << "\n1. Show menu\n";
    cout << "2. Add order\n";
    cout << "3. Cancel order\n";
    cout << "4. Show past orders\n";
    cout << "5. Show past orders(sorted) and the number of orders of each item\n";
    cout << "6. Show revenue\n";
    cout << "0. Exit\n";
    cout << "select: ";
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
        cout << "Exit...\n"; 
        break;
    default: 
        cout << "Invalid choice!\n";
    }
    } while (choice != 0);
}

void managerMenu() {
    int choice;
    do {
        cout << "\n1. Show menu\n";
        cout << "2. Add order\n";
        cout << "3. Cancel order\n";
        cout << "4. Show past orders\n";
        cout << "5. Show past orders(sorted) and the number of orders of each item\n";
        cout << "6. Show how much of everything is left\n";
        cout << "7. Check out a product from the warehouse\n";
        cout << "8. Add a product to the warehouse\n";
        cout << "9. Show revenue\n";
        cout << "10. Report for the day\n";
        cout << "11. All revenues from given date to now\n";
        cout << "12. Add new product to men\n";
        cout << "13. Remove product from menu\n";
        cout << "0. Exit\n";
        cout << "Select: ";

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
            removeFromWarehouse();
            break;
        case 8:
            addToWarehouse();
            break;
        case 9:
            showRevenue();
            break;
        case 10:
            showDailyReport();
            break;
        case 11: {
            char startDate[11];
            cout << "Enter start date (DD.MM.YYYY): ";
            cin >> startDate;

            if (!isValidDate(startDate)) {
                cout << "Invalid date. Please try again.\n";
            }
            else {
                showRevenuesFromDate(startDate);
                break;
            }
        }
        case 12:
            addMenuItem();
            break;
        case 13:
            removeMenuItem();
            break;
        case 0:
            cout << "Exit...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 0);
    }

int main()
{
    int userType;
    cout << "Select a user type\n1.Waiter\n2.Manager\nSelect: ";
    cin >> userType;

        if (userType == 1) {
            waiterMenu();
        }
        else if (userType == 2) {
            managerMenu();
        }
        else {
            cout << "Invalid choice!\n";
        }
}