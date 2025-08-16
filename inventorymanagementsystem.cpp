#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <sstream>

using namespace std;

class Product {
public:
    string productCode;
    string productName;
    string productType;
    string paymentMethod;
    int quantity;
    float pricePerUnit;
    float discount;
    float tax;
    float total;
    float paymentMade;
    float paymentDue;

    void input();
    void calculateTotal();
    void display();
};



string selectProductType() {
    int choice;
    cout << "\nSelect Product Type:\n"
         << "1. Electronics\n2. Grocery\n3. Furniture\n4. Stationery\n5. Clothing\n"
         << "Enter choice: ";
    cin >> choice;
    switch (choice) {
        case 1: return "Electronics";
        case 2: return "Grocery";
        case 3: return "Furniture";
        case 4: return "Stationery";
        case 5: return "Clothing";
        default: return "Other";
    }
}

string selectPaymentMethod() {
    int choice;
    cout << "\nSelect Payment Method:\n"
         << "1. Cash\n2. Credit Card\n3. UPI\n4. Net Banking\n"
         << "Enter choice: ";
    cin >> choice;
    switch (choice) {
        case 1: return "Cash";
        case 2: return "Credit Card";
        case 3: return "UPI";
        case 4: return "Net Banking";
        default: return "Unknown";
    }
}

float selectDiscount() {
    int choice;
    cout << "\nSelect Discount:\n1. 0%\n2. 5%\n3. 10%\n4. 15%\nEnter choice: ";
    cin >> choice;
    switch (choice) {
        case 1: return 0;
        case 2: return 5;
        case 3: return 10;
        case 4: return 15;
        default: return 0;
    }
}

float selectTax() {
    int choice;
    cout << "\nSelect Tax:\n1. 0%\n2. 5%\n3. 12%\n4. 18%\nEnter choice: ";
    cin >> choice;
    switch (choice) {
        case 1: return 0;
        case 2: return 5;
        case 3: return 12;
        case 4: return 18;
        default: return 0;
    }
}

// -------- Member Function Definitions --------

void Product::input() {
    cout << "\nEnter Product Code: ";
    cin >> productCode;
    cout << "Enter Product Name: ";
    cin.ignore();
    getline(cin, productName);
    productType = selectProductType();
    cout << "Enter Quantity: ";
    cin >> quantity;
    cout << "Enter Price per Unit: ₹";
    cin >> pricePerUnit;
    paymentMethod = selectPaymentMethod();
    discount = selectDiscount();
    tax = selectTax();
    cout << "Enter Payment Made: ₹";
    cin >> paymentMade;

    calculateTotal();
}

void Product::calculateTotal() {
    float gross = quantity * pricePerUnit;
    float discountAmt = (discount / 100) * gross;
    float subtotal = gross - discountAmt;
    float taxAmt = (tax / 100) * subtotal;
    total = subtotal + taxAmt;
    paymentDue = total - paymentMade;
}

void Product::display() {
    cout << "\n----------- PRODUCT DETAILS -----------\n";
    cout << "Product Code     : " << productCode << endl;
    cout << "Product Name     : " << productName << endl;
    cout << "Product Type     : " << productType << endl;
    cout << "Quantity         : " << quantity << endl;
    cout << "Price/Unit       : ₹" << fixed << setprecision(2) << pricePerUnit << endl;
    cout << "Discount (%)     : " << discount << "%" << endl;
    cout << "Tax (%)          : " << tax << "%" << endl;
    cout << "Total Amount     : ₹" << total << endl;
    cout << "Payment Made     : ₹" << paymentMade << endl;
    cout << "Payment Due      : ₹" << paymentDue << endl;
    cout << "Payment Method   : " << paymentMethod << endl;
}

// -------- File Functions --------

void saveToFile(const Product& p) {
    ofstream outFile("inventory.txt", ios::app);
    if (outFile.is_open()) {
        outFile << p.productCode << "|"
                << p.productName << "|"
                << p.productType << "|"
                << p.quantity << "|"
                << p.pricePerUnit << "|"
                << p.discount << "|"
                << p.tax << "|"
                << p.total << "|"
                << p.paymentMade << "|"
                << p.paymentDue << "|"
                << p.paymentMethod << "\n";
        outFile.close();
        cout << "Product saved successfully.\n";
    } else {
        cout << "Error opening file for writing.\n";
    }
}

void readAll() {
    ifstream inFile("inventory.txt");
    if (inFile.is_open()) {
        string line;
        cout << "\n=========== INVENTORY RECORDS ===========\n";
        while (getline(inFile, line)) {
            stringstream ss(line);
            Product p;
            getline(ss, p.productCode, '|');
            getline(ss, p.productName, '|');
            getline(ss, p.productType, '|');
            ss >> p.quantity; ss.ignore();
            ss >> p.pricePerUnit; ss.ignore();
            ss >> p.discount; ss.ignore();
            ss >> p.tax; ss.ignore();
            ss >> p.total; ss.ignore();
            ss >> p.paymentMade; ss.ignore();
            ss >> p.paymentDue; ss.ignore();
            getline(ss, p.paymentMethod);

            p.display();
        }
        inFile.close();
    } else {
        cout << "Error reading file.\n";
    }
}

// -------- Main Menu --------

int main() {
    int choice;
    do {
        cout << "\n==== Inventory Management Menu ====\n";
        cout << "1. Add Product\n";
        cout << "2. View All Products\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            Product p;
            p.input();
            saveToFile(p);
        } else if (choice == 2) {
            readAll();
        } else if (choice == 0) {
            cout << "Exiting...\n";
        } else {
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}