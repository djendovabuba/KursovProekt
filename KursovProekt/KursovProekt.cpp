#include <iostream>
#include <fstream>
#include <string>
//#include <sstream>

using namespace std;

char currentDate[11] = "01.01.2025";
double dailyRevenue = 0; 

struct MenuItem {
    char name[50]; // Dish name
    double price;  // Price of the dish
    char requiredProducts[5][30]; // Required products (up to 5)
    int requiredQuantities[5];     // Corresponding quantities
    int productCount;               // Number of products required
};

struct Order {
    char itemName[50]; // Name of the ordered item
    char orderDate[11]; // Order date in DD.MM.YYYY format
};

MenuItem menu[50]; // Array of menu items
Order orders[100]; // Array of orders
int menuSize = 0;  // Number of items in the menu
int orderCount = 0; // Number of orders placed

char warehouse[50][2][30];// [name of the item][quantity]
int warehouseSize = 0;

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

double stringToDouble(const char* str) {
    double result = 0.0;
    double fraction = 0.1;
    bool isFractional = false;

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '.') {
            isFractional = true;
            continue;
        }

        if (!isFractional) {
            result = result * 10 + (str[i] - '0');
        }
        else {
            result += (str[i] - '0') * fraction;
            fraction *= 0.1;
        }
    }

    return result;
}

char* my_strcpy(char* dest,const char* src) {
    if (dest == nullptr)
        return nullptr;
    if (src == nullptr)
        return dest;

    while ((*dest++ = *src++) != '\0')
        ;
    return dest;
}

// compareStrings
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

int stringToInt(const char* str) {
    int result = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        result = result * 10 + (str[i] - '0');
    }
    return result;
}

// stringLength
int my_strlen(const char* str) {

    size_t counter = 0;

    while (str[counter++] != '\0');
    counter--;

    return counter;
}

bool isDigit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool isValidDate(const char* date) {
    // Check if the length of the date string is correct
    int length = 0;
    while (date[length] != '\0') {
        length++;
    }

    if (length != 10) {
        return false; // Length must be exactly 10 characters
    }

    // Check if the format is correct (DD.MM.YYYY)
    if (date[2] != '.' || date[5] != '.') {
        return false; // Must have '.' at positions 2 and 5
    }

    // Extract day, month, and year as substrings
    char dayStr[3] = { date[0], date[1], '\0' }; // DD
    char monthStr[3] = { date[3], date[4], '\0' }; // MM
    char yearStr[5] = { date[6], date[7], date[8], date[9], '\0' }; // YYYY

    // Validate that day, month, and year are numeric
    for (int i = 0; i < 2; ++i) {
        if (dayStr[i] < '0' || dayStr[i] > '9') return false;
        if (monthStr[i] < '0' || monthStr[i] > '9') return false;
    }

    for (int i = 0; i < 4; ++i) {
        if (yearStr[i] < '0' || yearStr[i] > '9') return false;
    }

    // Convert strings to integers
    int day = (dayStr[0] - '0') * 10 + (dayStr[1] - '0');
    int month = (monthStr[0] - '0') * 10 + (monthStr[1] - '0');
    int year = (yearStr[0] - '0') * 1000 + (yearStr[1] - '0') * 100 +
        (yearStr[2] - '0') * 10 + (yearStr[3] - '0');

    // Validate month
    if (month < 1 || month > 12) {
        return false; // Month must be between 1 and 12
    }

    // Validate day based on month
    if (day < 1 || day > 31) {
        return false; // Day must be between 1 and 31
    }

    // Check for months with fewer than 31 days
    if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) {
        return false; // April, June, September, November have only 30 days
    }

    // Check for February (leap year consideration)
    if (month == 2) {
        bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if ((isLeapYear && day > 29) || (!isLeapYear && day > 28)) {
            return false; // February has only 28 or 29 days depending on leap year
        }
    }

    return true; // All checks passed, valid date
}


void incrementDate() {
    int day = (currentDate[0] - '0') * 10 + (currentDate[1] - '0');
    int month = (currentDate[3] - '0') * 10 + (currentDate[4] - '0');
    int year = (currentDate[6] - '0') * 1000 + (currentDate[7] - '0') * 100 +
        (currentDate[8] - '0') * 10 + (currentDate[9] - '0');

    // Increment day
    day++;

    // Days in each month (non-leap year for simplicity)
    int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    // Check for leap year
    bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (isLeapYear && month == 2) {
        daysInMonth[1] = 29;
    }

    // Handle day overflow
    if (day > daysInMonth[month - 1]) {
        day = 1;
        month++;
    }

    // Handle month overflow
    if (month > 12) {
        month = 1;
        year++;
    }

    // Update currentDate with the new values
    currentDate[0] = '0' + (day / 10);
    currentDate[1] = '0' + (day % 10);
    currentDate[3] = '0' + (month / 10);
    currentDate[4] = '0' + (month % 10);
    currentDate[6] = '0' + (year / 1000);
    currentDate[7] = '0' + ((year / 100) % 10);
    currentDate[8] = '0' + ((year / 10) % 10);
    currentDate[9] = '0' + (year % 10);

    //cout << currentDate;
}

void loadOrders() {
    ifstream ordersFile("orders.txt");
    if (!ordersFile) {
        cout << "Error: Unable to read orders file.\n";
        return;
    }

    while (!ordersFile.eof()) {
        char line[100];
        ordersFile.getline(line, sizeof(line));

        char* colonPos = strchr(line, ':');

        if (!colonPos) continue;

        *colonPos = '\0'; // Split item name and order date

        my_strcpy(orders[orderCount].itemName, line); // Copy item name
        my_strcpy(orders[orderCount].orderDate, colonPos + 1); // Copy order date

        orderCount++;

        if (orderCount >= 100)
            break; // Limit to max size of orders array
    }

    ordersFile.close();
}

void loadWarehouse() {
    ifstream file("warehouse.txt");

    if (!file) {
        cout << "Error: Unable to open warehouse file.\n";
        return;
    }

    while (!file.eof()) {
        char line[100];
        file.getline(line, sizeof(line));

        char* colonPos = strchr(line, ':');

        if (!colonPos) continue;

        *colonPos = '\0'; // Split name and quantity

        my_strcpy(warehouse[warehouseSize][0], line);           // Product name
        my_strcpy(warehouse[warehouseSize][1], colonPos + 1);   // Quantity

        warehouseSize++;

        if (warehouseSize >= 50) break; // Limit to max size of warehouse array
    }

    file.close();
}


void loadMenu() {
    ifstream menuFile("menu.txt");

    if (!menuFile) {
        cout << "Error: Unable to read menu file.\n";
        return;
    }

    char line[256]; // Buffer for reading lines
    while (menuFile.getline(line, sizeof(line))) {
        int pos = 0; // Keep track of parsing position

        // Read dish name until ':'
        int nameLength = 0;
        while (line[pos] != ':' && line[pos] != '\0') {
            menu[menuSize].name[nameLength++] = line[pos++];
        }
        menu[menuSize].name[nameLength] = '\0';
        pos++; // Skip past the ':'

        // Read price
        char priceStr[16];
        int priceLength = 0;
        while (line[pos] != ':' && line[pos] != '\0') {
            priceStr[priceLength++] = line[pos++];
        }
        priceStr[priceLength] = '\0';
        menu[menuSize].price = stringToDouble(priceStr); // Convert price to double
        pos++; // Skip past the ':'

        // Read products and quantities
        int productCount = 0;
        while (line[pos] != '\0') {
            char productName[32];
            char quantityStr[8];

            int productNameLength = 0;
            while (line[pos] != ':' && line[pos] != '/' && line[pos] != '\0') {
                productName[productNameLength++] = line[pos++];
            }
            productName[productNameLength] = '\0';
            pos++; // Skip past the ':'

            int quantityLength = 0;
            while (line[pos] != '/' && line[pos] != '\0') {
                quantityStr[quantityLength++] = line[pos++];
            }
            quantityStr[quantityLength] = '\0';

            my_strcpy(menu[menuSize].requiredProducts[productCount], productName);
            menu[menuSize].requiredQuantities[productCount] = stringToInt(quantityStr);

            productCount++;
            if (productCount >= 5) break;
            if (line[pos] == '/') pos++; // Skip past '/'
        }

        menu[menuSize].productCount = productCount;
        menuSize++; // Increment number of dishes in the menu
    }

    menuFile.close();
}




int findInWarehouse(const char* item) {
    for (int i = 0; i < warehouseSize; i++) {
        if (my_strcmp(warehouse[i][0], item) == 0) 
            return i;
    }
    return -1; // Not found
}

int findInMenu(const char* itemName) {
    for (int i = 0; i < menuSize; i++) {
        if (my_strcmp(menu[i].name, itemName) == 0) {
            return i; // Return the index if the item is found
        }
    }
    return -1; // Return -1 if the item is not found
}

void saveMenu() {
    ofstream menuFile("menu.txt");

    if (!menuFile) {
        cout << "Error: Unable to save menu.\n";
        return;
    }

    for (int i = 0; i < menuSize; i++) {
        menuFile << menu[i].name << ":" << menu[i].price << ":"; // Write name and price

        for (int j = 0; j < menu[i].productCount; j++) {
            menuFile << menu[i].requiredProducts[j] << ":"
                << menu[i].requiredQuantities[j]; // Write product and quantity
            if (j < menu[i].productCount - 1) {
                menuFile << "/"; // Separate products with '/'
            }
        }

        menuFile << endl; // New line after each item
    }

    menuFile.close();
}

void saveWarehouse() {
    ofstream warehouseFile("warehouse.txt");
    if (!warehouseFile) {
        cout << "Error: Unable to save warehouse.\n";
        return;
    }

    for (int i = 0; i < warehouseSize; i++) {
        warehouseFile << warehouse[i][0] << ":" << warehouse[i][1] << endl; // Format: Product Name:Quantity
    }

    warehouseFile.close();
}

void saveOrders() {
    ofstream ordersFile("orders.txt");
    if (!ordersFile) {
        cout << "Error: Unable to save orders.\n";
        return;
    }

    for (int i = 0; i < orderCount; i++) {
        ordersFile << orders[i].itemName << ":" << orders[i].orderDate << endl;
    }

    ordersFile.close();
}



void addMenuItem() {
    char input[256];

    cout << "Enter item details (Format: Dish Name:Price:Product1:Quantity1/Product2:Quantity2...): ";
    cin.ignore();
    cin.getline(input, sizeof(input));

    int pos = 0;

    // Parse dish name
    int nameLength = 0;
    while (input[pos] != ':' && input[pos] != '\0') {
        menu[menuSize].name[nameLength++] = input[pos++];
    }
    menu[menuSize].name[nameLength] = '\0';
    if (input[pos] != ':') {
        cout << "Invalid input format.\n";
        return;
    }
    pos++; // Skip past ':'

    // Parse price
    char priceStr[16];
    int priceLength = 0;
    while (input[pos] != ':' && input[pos] != '\0') {
        priceStr[priceLength++] = input[pos++];
    }
    priceStr[priceLength] = '\0';
    if (input[pos] != ':') {
        cout << "Invalid input format.\n";
        return;
    }
    menu[menuSize].price = stringToDouble(priceStr); // Convert price to double
    pos++; // Skip past ':'

    // Parse products and quantities
    int productCount = 0;

    while (input[pos] != '\0') {
        char productName[32];
        char quantityStr[8];

        // Parse product name
        int productNameLength = 0;
        while (input[pos] != ':' && input[pos] != '/' && input[pos] != '\0') {
            productName[productNameLength++] = input[pos++];
        }
        productName[productNameLength] = '\0';
        if (input[pos] != ':') {
            cout << "Invalid product format. Expected ':' between product and quantity.\n";
            return;
        }
        pos++; // Skip past ':'

        // Parse quantity
        int quantityLength = 0;
        while (input[pos] != '/' && input[pos] != '\0') {
            quantityStr[quantityLength++] = input[pos++];
        }
        quantityStr[quantityLength] = '\0';
        if (productName[0] == '\0' || quantityStr[0] == '\0') {
            cout << "Invalid product or quantity format.\n";
            return;
        }

        // Copy product and quantity into menu structure
        my_strcpy(menu[menuSize].requiredProducts[productCount], productName);
        menu[menuSize].requiredQuantities[productCount] = stringToInt(quantityStr);

        productCount++;
        if (productCount >= 5) break; // Limit to 5 products
        if (input[pos] == '/') pos++; // Skip past '/'
    }

    menu[menuSize].productCount = productCount;
    menuSize++; // Increment menu count

    cout << "Item added to menu: " << menu[menuSize - 1].name << endl;

    saveMenu(); // Save updated menu to file
}


void removeMenuItem() {
    char itemName[50];
    cout << "Enter the name of the item to remove: ";
    cin.ignore();
    cin.getline(itemName, sizeof(itemName));

    int index = -1;

    // Find the item in the menu
    for (int i = 0; i < menuSize; i++) {
        if (my_strcmp(menu[i].name, itemName) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Item not found in the menu.\n";
        return;
    }

    // Shift remaining items down to remove the item
    for (int i = index; i < menuSize - 1; i++) {
        menu[i] = menu[i + 1];
    }

    menuSize--; // Decrease size of menu
    cout << "Item removed from menu: " << itemName << endl;

    saveMenu(); // Save updated menu to file
}

void addToWarehouse() {
    string input;
    cout << "Enter product details (Format: Product Name:Quantity): ";
    cin.ignore();
    getline(cin, input);

    // Find the position of the colon
    size_t colonPos = input.find(':');
    if (colonPos == string::npos) {
        cout << "Invalid format. Use 'Product Name:Quantity'.\n";
        return;
    }

    // Extract product name and quantity
    string productName = input.substr(0, colonPos);
    string quantityStr = input.substr(colonPos + 1);

    if (productName.empty() || quantityStr.empty()) {
        cout << "Invalid format. Product name or quantity is missing.\n";
        return;
    }

    // Convert quantity to integer
    int quantity = atoi(quantityStr.c_str());

    // Check if the product already exists in the warehouse
    int index = -1;
    for (int i = 0; i < warehouseSize; i++) {
        if (my_strcmp(warehouse[i][0], productName.c_str()) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) { // Product not found, add new product
        my_strcpy(warehouse[warehouseSize][0], productName.c_str());
        intToStr(quantity, warehouse[warehouseSize][1]);
        warehouseSize++;
        cout << "Product added to warehouse.\n";
    }
    else { // Update existing product quantity
        int currentQuantity = atoi(warehouse[index][1]);
        currentQuantity += quantity;

        intToStr(currentQuantity, warehouse[index][1]);
        cout << "Product quantity updated.\n";
    }

    saveWarehouse(); // Save updated warehouse data
}

void removeFromWarehouse() {
    string input;
    cout << "Enter product name and quantity to remove (Format: Product Name:Quantity): ";
    cin.ignore();
    getline(cin, input);

    // Find the position of the colon
    size_t colonPos = input.find(':');
    if (colonPos == string::npos) {
        cout << "Invalid format. Use 'Product Name:Quantity'.\n";
        return;
    }

    // Extract product name and quantity
    string productName = input.substr(0, colonPos);
    string quantityStr = input.substr(colonPos + 1);

    if (productName.empty() || quantityStr.empty()) {
        cout << "Invalid format. Product name or quantity is missing.\n";
        return;
    }

    // Convert quantity to integer
    int quantity = atoi(quantityStr.c_str());

    // Check if the product exists in the warehouse
    int index = findInWarehouse(productName.c_str());

    if (index == -1) { // Product not found
        cout << "Product not found in the warehouse.\n";
        return;
    }

    int currentQuantity = stringToInt(warehouse[index][1]);

    if (quantity > currentQuantity) { // Not enough stock
        cout << "Not enough stock to remove.\n";
        return;
    }

    currentQuantity -= quantity;

    if (currentQuantity == 0) { // Remove product from array if no stock left
        for (int i = index; i < warehouseSize - 1; i++) {
            my_strcpy(warehouse[i][0], warehouse[i + 1][0]);
            my_strcpy(warehouse[i][1], warehouse[i + 1][1]);
        }
        warehouseSize--;
        cout << "Product removed from warehouse.\n";
    }
    else {
        intToStr(currentQuantity, warehouse[index][1]);
        cout << "Product quantity updated.\n";
    }

    saveWarehouse(); // Save updated quantities or removal
}

void showOrders() {
    cout << "Current Orders:\n";
    for (int i = 0; i < orderCount; i++) {
        cout << "Item: " << orders[i].itemName << ", Date: " << orders[i].orderDate << endl;
    }
}

void showOrdersSorted() {
    // Bubble sort for alphabetical order based on itemName
    for (int i = 0; i < orderCount - 1; ++i) {
        for (int j = 0; j < orderCount - i - 1; ++j) {
            if (strcmp(orders[j].itemName, orders[j + 1].itemName) > 0) {
                // Swap the orders if they are out of order
                Order temp = orders[j];
                orders[j] = orders[j + 1];
                orders[j + 1] = temp;
            }
        }
    }

    // Display sorted orders
    std::cout << "Sorted Orders:\n";
    for (int i = 0; i < orderCount; i++) {
        std::cout << "Item: " << orders[i].itemName << ", Date: " << orders[i].orderDate << std::endl;
    }
}

// call: showRevenue(dateNow());
void showDailyReport() {
    double dailyRevenue = 0;
    cout << "Daily Report for " << currentDate << ":\n";
    cout << "Orders:\n";

    bool hasOrders = false;

    for (int i = 0; i < orderCount; i++) {
        if (my_strcmp(orders[i].orderDate, currentDate) == 0) {
            hasOrders = true;
            cout << "Item: " << orders[i].itemName << ", Date: " << orders[i].orderDate << endl;

            // Find the corresponding menu item to get its price
            int menuIndex = findInMenu(orders[i].itemName);
            if (menuIndex != -1) {
                dailyRevenue += menu[menuIndex].price; // Add price to daily revenue
            }
        }
    }

    if (!hasOrders) {
        cout << "No orders found for today.\n";
    }
    else {
        cout << "Total Revenue for " << currentDate << ": " << dailyRevenue << "lv." << endl;
    }
    incrementDate();
}

void showRevenue() {
    double totalRevenue = 0;

    for (int i = 0; i < orderCount; i++) {
        int index = -1;

        // Find the order item in the menu
        for (int j = 0; j < menuSize; j++) {
            if (my_strcmp(menu[j].name, orders[i].itemName) == 0) { // Use == 0 for comparison
                index = j;
                break;
            }
        }

        if (index != -1) {
            totalRevenue += menu[index].price; // Add price to total revenue
        }
    }

    cout << "Total Revenue: " << totalRevenue << "lv." << endl;
}

bool isLaterOrEqualDate(const char* date1, const char* date2) {
    // Extract day, month, year from both dates (assuming format "DD.MM.YYYY")
    int day1 = (date1[0] - '0') * 10 + (date1[1] - '0');
    int month1 = (date1[3] - '0') * 10 + (date1[4] - '0');
    int year1 = (date1[6] - '0') * 1000 + (date1[7] - '0') * 100 + (date1[8] - '0') * 10 + (date1[9] - '0');

    int day2 = (date2[0] - '0') * 10 + (date2[1] - '0');
    int month2 = (date2[3] - '0') * 10 + (date2[4] - '0');
    int year2 = (date2[6] - '0') * 1000 + (date2[7] - '0') * 100 + (date2[8] - '0') * 10 + (date2[9] - '0');

    // Compare years, then months, then days
    if (year1 > year2) return true;
    if (year1 < year2) return false;

    if (month1 > month2) return true;
    if (month1 < month2) return false;

    return day1 >= day2;
}

void showRevenuesFromDate(const char* startDate) {
    double totalRevenue = 0;

    // Calculate total revenue from the specified date onwards
    for (int i = 0; i < orderCount; i++) {
        if (isLaterOrEqualDate(orders[i].orderDate, startDate)) {
            int index = findInMenu(orders[i].itemName);
            if (index != -1) {
                totalRevenue += menu[index].price;
            }
        }
    }

    cout << "Total Revenue from " << startDate << " to now -> " << totalRevenue << " lv." << endl;
}

void showMenu() {
    cout << "Menu:\n";
    for (int i = 0; i < menuSize; i++) {
        cout << i + 1 << ". " << menu[i].name << " - $" << menu[i].price << endl;

        for (int j = 0; j < menu[i].productCount; j++) {
            cout << "   Requires: "
                << menu[i].requiredProducts[j]
                << " (Quantity: "
                << menu[i].requiredQuantities[j]
                << ")"
                << endl;
        }
    }
}

void showProductsQuantity() {
    cout << "Warehouse Products Quantity:\n";
    for (int i = 0; i < warehouseSize; i++) {
        cout << warehouse[i][0] << ": " << warehouse[i][1] << endl;
    }
}




void cancelOrder() {
    char itemName[50];
    cout << "Enter the name of the item to cancel: ";
    cin.ignore();
    cin.getline(itemName, sizeof(itemName));

    int orderIndex = -1;

    // Find the order by item name
    for (int i = 0; i < orderCount; i++) {
        if (my_strcmp(orders[i].itemName, itemName) == 0) {
            orderIndex = i;
            break;
        }
    }

    if (orderIndex == -1) {
        cout << "Order not found.\n";
        return;
    }

    // Update warehouse quantities based on the canceled order
    for (int i = 0; i < menuSize; i++) {
        if (my_strcmp(menu[i].name, orders[orderIndex].itemName) == 0) {
            for (int j = 0; j < menu[i].productCount; j++) {
                int productIndex = findInWarehouse(menu[i].requiredProducts[j]);

                if (productIndex != -1) {
                    // Increase quantity in warehouse
                    int currentQuantity = stringToInt(warehouse[productIndex][1]);
                    currentQuantity += menu[i].requiredQuantities[j];

                    // Update warehouse quantity
                    intToStr(currentQuantity, warehouse[productIndex][1]);
                }
            }
            break;
        }
    }

    // Remove the order by shifting remaining orders down
    for (int i = orderIndex; i < orderCount - 1; i++) {
        orders[i] = orders[i + 1];
    }

    orderCount--; // Decrease number of orders
    cout << "Order canceled successfully.\n";

    saveOrders();     // Save updated orders to file
    saveWarehouse();  // Save updated warehouse data to file
}


void addOrder() {
    char itemName[50];
    cout << "Enter the name of the item to order: ";
    cin.ignore();
    cin.getline(itemName, sizeof(itemName));

    int index = -1;

    // Find the menu item by name
    for (int i = 0; i < menuSize; i++) {
        if (my_strcmp(menu[i].name, itemName) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Item not found in the menu.\n";
        return;
    }

    bool canFulfillOrder = true;

    // Check inventory for each required product
    for (int i = 0; i < menu[index].productCount; i++) {
        int productIndex = -1;

        // Find the product in the warehouse
        for (int j = 0; j < warehouseSize; j++) {
            if (my_strcmp(warehouse[j][0], menu[index].requiredProducts[i]) == 0) {
                productIndex = j;
                break;
            }
        }

        // Check if product exists and has enough quantity
        if (productIndex == -1 || stringToInt(warehouse[productIndex][1]) < menu[index].requiredQuantities[i]) {
            cout << "Not enough quantity of " << menu[index].requiredProducts[i]
                << " in warehouse to fulfill this order.\n";
            canFulfillOrder = false;
            break;
        }
    }

    if (!canFulfillOrder) return; // Exit if any product is unavailable

    // Deduct required quantities from warehouse
    for (int i = 0; i < menu[index].productCount; i++) {
        int productIndex = -1;

        // Find the product in the warehouse again
        for (int j = 0; j < warehouseSize; j++) {
            if (my_strcmp(warehouse[j][0], menu[index].requiredProducts[i]) == 0) {
                productIndex = j;
                break;
            }
        }

        // Deduct quantity
        int currentQuantity = stringToInt(warehouse[productIndex][1]);
        currentQuantity -= menu[index].requiredQuantities[i];

        // Ensure quantity does not go negative
        if (currentQuantity < 0) {
            cout << "Error: Quantity cannot be negative after deduction.\n";
            return;
        }

        // Update warehouse quantity as a string
        intToStr(currentQuantity, warehouse[productIndex][1]);
    }

    // Add order to orders array
    my_strcpy(orders[orderCount].itemName, itemName);

    // currentDate should be updated elsewhere
    my_strcpy(orders[orderCount].orderDate, currentDate);

    orderCount++;

    cout << "Order added successfully.\n";

    saveOrders();     // Save updated orders to file
    saveWarehouse();  // Save updated warehouse data to file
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
    loadMenu();
    loadOrders();
    loadWarehouse();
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