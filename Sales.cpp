#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <map>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Sale {
    string date;
    int saleID;
    string itemName;
    int quantity;
    double price;
    double salesAmount;
};

// Function to calculate sales amount
double calculateSalesAmount(int quantity, double price) {
    return quantity * price;
}

// Function to get last ID from file
int getLastID() {
    ifstream file("sales.csv");
    if (!file) return 0;
    Sale s;
    int lastID = 0;
    while (file >> s.date >> s.saleID >> s.itemName >> s.quantity >> s.price >> s.salesAmount) {
        lastID = s.saleID;
    }
    file.close();
    return lastID;
}

// Create Sale
void create() {
    ofstream fout("sales.csv", ios::app);
    Sale s;
    s.saleID = getLastID() + 1;
    cout << "Enter date (YYYY-MM-DD): ";
    cin >> s.date;
    cout << "Enter item name: ";
    cin >> s.itemName;
    cout << "Enter quantity: ";
    cin >> s.quantity;
    cout << "Enter price: ";
    cin >> s.price;
    s.salesAmount = calculateSalesAmount(s.quantity, s.price);

    fout << s.date << " " << s.saleID << " " << s.itemName << " "
         << s.quantity << " " << s.price << " " << s.salesAmount << "\n";
    fout.close();
    cout << "Record added successfully!\n";
}

// Search Sale
void searchSale() {
    ifstream file("sales.csv");
    if (!file) {
        cout << "No records.\n";
        return;
    }

    int id;
    cout << "Enter ID to search: ";
    cin >> id;

    Sale s;
    bool found = false;
    while (file >> s.date >> s.saleID >> s.itemName >> s.quantity >> s.price >> s.salesAmount) {
        if (s.saleID == id) {
            cout << "Found: " << s.saleID << " " << s.date << " "
                 << s.itemName << " " << s.quantity << " "
                 << s.price << " " << s.salesAmount << "\n";
            found = true;
            break;
        }
    }
    if (!found) cout << "ID not found.\n";
    file.close();
}

// Update Sale
void UpdateSale() {
    ifstream file("sales.csv");
    ofstream fout("temp.csv");
    Sale s;
    int id;
    bool updated = false;

    cout << "Enter ID to update: ";
    cin >> id;

    while (file >> s.date >> s.saleID >> s.itemName >> s.quantity >> s.price >> s.salesAmount) {
        if (s.saleID == id && !updated) {
            cout << "Enter new Date: ";
            cin >> s.date;
            cout << "Enter new Name: ";
            cin >> s.itemName;
            cout << "Enter new Quantity: ";
            cin >> s.quantity;
            cout << "Enter new Unit Price: ";
            cin >> s.price;
            s.salesAmount = calculateSalesAmount(s.quantity, s.price);
            updated = true;
        }
        fout << s.date << " " << s.saleID << " " << s.itemName << " "
             << s.quantity << " " << s.price << " " << s.salesAmount << "\n";
    }

    file.close();
    fout.close();
    remove("sales.csv");
    rename("temp.csv", "sales.csv");

    if (updated)
        cout << "Record updated successfully!" << endl;
    else
        cout << "Record not found!" << endl;
}

// Delete Sale
void deleteSale() {
    ifstream file("sales.csv");
    ofstream fout("temp.csv");

    int id;
    cout << "Enter ID to delete: ";
    cin >> id;

    Sale s;
    bool deleted = false;
    while (file >> s.date >> s.saleID >> s.itemName >> s.quantity >> s.price >> s.salesAmount) {
        if (s.saleID == id) {
            deleted = true;
            continue;
        }
        fout << s.date << " " << s.saleID << " " << s.itemName << " "
             << s.quantity << " " << s.price << " " << s.salesAmount << "\n";
    }
    file.close();
    fout.close();
    remove("sales.csv");
    rename("temp.csv", "sales.csv");

    if (deleted) cout << "Record deleted.\n";
    else cout << "ID not found.\n";
}

void sortSales() {
    ifstream file("sales.csv");
    vector<Sale> sales;
    Sale s;

    while (file >> s.date >> s.saleID >> s.itemName >> s.quantity >> s.price >> s.salesAmount) {
        sales.push_back(s);
    }
    file.close();

    sort(sales.begin(), sales.end(), [](Sale &a, Sale &b) {
        return a.date < b.date;
    });

    // Write sorted data into temp.csv instead of overwriting sales.csv
    ofstream fout("temp.csv");
    for (auto &s : sales) {
        fout << s.date << " " << s.saleID << " " << s.itemName << " "
             << s.quantity << " " << s.price << " " << s.salesAmount << "\n";
    }
    fout.close();

    cout << "Sorted data written to temp.csv (sales.csv remains unchanged).\n";
}

void report() {
    ifstream file("sales.csv");
    if (!file) {
        cout << "No records found.\n";
        return;
    }

    vector<Sale> sales;
    Sale s;
    while (file >> s.date >> s.saleID >> s.itemName >> s.quantity >> s.price >> s.salesAmount) {
        sales.push_back(s);
    }
    file.close();

    // Group by date using map
    map<string, vector<Sale>> groupedSales;
    for (auto &sale : sales) {
        groupedSales[sale.date].push_back(sale);
    }

    ofstream fout("report.txt");
    fout << "Sales Report : Stationary Items Sold\n\n";

    double grandTotal = 0.0;

    for (auto &entry : groupedSales) {
        string date = entry.first;
        auto &records = entry.second;

        fout << "Date: " << date << "\n";
        fout << "-------------------------------------------------------------\n";
        fout << left << setw(10) << "SaleID"
             << setw(15) << "ItemName"
             << setw(10) << "Quantity"
             << setw(10) << "Price"
             << setw(15) << "SalesAmount" << "\n";
        fout << "-------------------------------------------------------------\n";

        double subtotal = 0.0;
        for (auto &rec : records) {
            fout << left << setw(10) << rec.saleID
                 << setw(15) << rec.itemName
                 << setw(10) << rec.quantity
                 << setw(10) << fixed << setprecision(2) << rec.price
                 << setw(15) << fixed << setprecision(2) << rec.salesAmount
                 << "\n";
            subtotal += rec.salesAmount;
        }

        fout << "-------------------------------------------------------------\n";
        fout << "Subtotal for " << date << ": " << fixed << setprecision(2) << subtotal << "\n\n";

        grandTotal += subtotal;
    }

    fout << "=============================================================\n";
    fout << "Grand Total: " << fixed << setprecision(2) << grandTotal << "\n";
    fout.close();

    cout << "Report generated successfully in report.txt\n";
}

void backupRestore() {
    int choice;
    cout << "1. Backup\n2. Restore\nChoose: ";
    cin >> choice;

    if (choice == 1) {
        ifstream src("sales.csv");
        ofstream dst("backup.csv");
        dst << src.rdbuf();
        cout << "Backup done.\n";
    } else if (choice == 2) {
        ifstream src("backup.csv");
        ofstream dst("sales.csv");
        dst << src.rdbuf();
        cout << "Restore done.\n";
    }
}

double calculateSubtotal(const string& date) {
    ifstream file("sales.csv");
    if (!file) {
        cout << "No records found.\n";
        return 0.0;
    }

    Sale s;
    double subtotal = 0.0;
    while (file >> s.date >> s.saleID >> s.itemName >> s.quantity >> s.price >> s.salesAmount) {
        if (s.date == date) {
            subtotal += s.salesAmount;
        }
    }
    file.close();
    return subtotal;
}

// Function to calculate grand total across all dates
double calculateGrandTotal() {
    ifstream file("sales.csv");
    if (!file) {
        cout << "No records found.\n";
        return 0.0;
    }

    Sale s;
    double grandTotal = 0.0;
    while (file >> s.date >> s.saleID >> s.itemName >> s.quantity >> s.price >> s.salesAmount) {
        grandTotal += s.salesAmount;
    }
    file.close();
    return grandTotal;
}

// Menu
int main() {
    int choice;
    do {
        cout << "\n--- Sales Management System ---\n";
        cout << "1. Create\n";
        cout << "2. Search\n";
        cout << "3. Update\n";
        cout << "4. Delete\n";
        cout << "5. Sort\n";
        cout << "6. Report\n";
        cout << "7. backup/restore\n";
        cout << "8. subtotal\n";
        cout << "9. grandtotal\n";
        cout << "10. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: create(); break;
            case 2: searchSale(); break;
            case 3: UpdateSale(); break;
            case 4: deleteSale(); break;
            case 5: sortSales(); break;
            case 6: report(); break;
            case 7: backupRestore(); break;
            case 8: { // Subtotal
                string date;
                cout << "Enter date (YYYY-MM-DD) for subtotal: ";
                cin >> date;
                cout << "Subtotal for " << date << " = " << fixed << setprecision(2)
                    << calculateSubtotal(date) << endl;
                break;
            }
            case 9: { // Grand total
                cout << "Grand Total = " << fixed << setprecision(2)
                    << calculateGrandTotal() << endl;
                break;
            }
            case 10: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n"; break;
        }
    } while (choice != 7);

    return 0;
}
