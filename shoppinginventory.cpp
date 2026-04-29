#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>

using namespace std;

class InventoryItem {
public:
    virtual void displayDetails() const = 0;
    virtual bool isInStock() const = 0;
    virtual string getName() const = 0;
    virtual void restock(int amount) = 0;
    virtual void sell(int amount) = 0;
    virtual ~InventoryItem() {}
};


class Product : public InventoryItem {
protected:
    string name;
    double price;
    int quantity;

public:

    Product(string p_name, double p_price, int p_quantity) {
        name = p_name;
        price = p_price;
        quantity = p_quantity;
    }

    string getName() const override { return name; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }


    void restock(int amount) override {
        if (amount > 0) {
            quantity += amount;
            cout << "Successfully restocked " << amount << " units of " << name << ".\n";
        } else {
            cout << "Invalid restock amount!\n";
        }
    }

    void sell(int amount) override {
        if (amount > 0 && quantity >= amount) {
            quantity -= amount;
            cout << "Successfully sold " << amount << " units of " << name << ".\n";
        } else if (quantity < amount) {
            cout << "Not enough stock to sell! Only " << quantity << " units available.\n";
        } else {
            cout << "Invalid sell amount!\n";
        }
    }

    bool isInStock() const override {
        return quantity > 0;
    }

    virtual void displayDetails() const override {
        cout << left << setw(15) << name
             << " | Price: $" << fixed << setprecision(2) << setw(6) << price
             << " | Qty: " << setw(4) << quantity;
        if (!isInStock()) cout << " [OUT OF STOCK]";
        cout << endl;
    }
};


class CleaningProduct : public Product {
private:
    bool isToxic;
public:
    CleaningProduct(string n, double p, int q, bool toxic)
        : Product(n, p, q), isToxic(toxic) {}

    void displayDetails() const override {
        cout << left << setw(15) << name
             << " | Price: $" << fixed << setprecision(2) << setw(6) << price
             << " | Qty: " << setw(4) << quantity
             << " | Type: Cleaning (Toxic: " << (isToxic ? "Yes" : "No") << ")";
        if (!isInStock()) cout << " [OUT OF STOCK]";
        cout << endl;
    }
};

class FoodItem : public Product {
private:
    string expirationDate;
public:
    FoodItem(string n, double p, int q, string expDate)
        : Product(n, p, q), expirationDate(expDate) {}

    void displayDetails() const override {
        cout << left << setw(15) << name
             << " | Price: $" << fixed << setprecision(2) << setw(6) << price
             << " | Qty: " << setw(4) << quantity
             << " | Type: Food (Exp: " << expirationDate << ")";
        if (!isInStock()) cout << " [OUT OF STOCK]";
        cout << endl;
    }
};

class PersonalCare : public Product {
private:
    bool isForKids;
public:
    PersonalCare(string n, double p, int q, bool kids)
        : Product(n, p, q), isForKids(kids) {}

    void displayDetails() const override {
        cout << left << setw(15) << name
             << " | Price: $" << fixed << setprecision(2) << setw(6) << price
             << " | Qty: " << setw(4) << quantity
             << " | Type: Personal Care (Kids: " << (isForKids ? "Yes" : "No") << ")";
        if (!isInStock()) cout << " [OUT OF STOCK]";
        cout << endl;
    }
};


class ShopSystem {
private:
    vector<InventoryItem*> inventoryList;


    InventoryItem* findProduct(string name) {

        transform(name.begin(), name.end(), name.begin(), ::tolower);

        for (auto& item : inventoryList) {
            string itemName = item->getName();
            transform(itemName.begin(), itemName.end(), itemName.begin(), ::tolower);
            if (itemName == name) {
                return item;
            }
        }
        return nullptr;
    }

public:

    ~ShopSystem() {
        for (auto item : inventoryList) {
            delete item;
        }
        inventoryList.clear();
    }

    void addProduct(InventoryItem* item) {
        inventoryList.push_back(item);
        cout << "Product '" << item->getName() << "' added to inventory.\n";
    }

    void displayAllProducts() const {
        cout << "\n=== FULL SHOP INVENTORY ===" << endl;
        if(inventoryList.empty()) {
            cout << "The inventory is currently empty." << endl;
            return;
        }
        for (const auto& item : inventoryList) {
            item->displayDetails();
        }
    }

    void displayOutOfStock() const {
        cout << "\n=== OUT OF STOCK ITEMS ===" << endl;
        bool found = false;
        for (const auto& item : inventoryList) {
            if (!item->isInStock()) {
                cout << "- " << item->getName() << " needs restocking!" << endl;
                found = true;
            }
        }
        if (!found) cout << "All items are currently in stock!" << endl;
    }

    void processRestock() {
        string name;
        int amount;
        cout << "Enter the name of the product to restock: ";
        cin.ignore();
        getline(cin, name);

        InventoryItem* item = findProduct(name);
        if (item != nullptr) {
            cout << "Enter amount to add: ";
            cin >> amount;
            item->restock(amount);
        } else {
            cout << "Product not found in inventory!\n";
        }
    }

    void processSale() {
        string name;
        int amount;
        cout << "Enter the name of the product being sold: ";
        cin.ignore();
        getline(cin, name);

        InventoryItem* item = findProduct(name);
        if (item != nullptr) {
            cout << "Enter amount to sell: ";
            cin >> amount;
            item->sell(amount);
        } else {
            cout << "Product not found in inventory!\n";
        }
    }
};


int main() {
    ShopSystem myShop;

    // Load some initial objects so the system isn't completely empty
    myShop.addProduct(new CleaningProduct("Omo", 4.50, 50, true));
    myShop.addProduct(new FoodItem("Candy", 1.20, 0, "2026-12-31"));

    int choice = 0;

    cout << "Welcome to the Shop Inventory Management System!\n";

    while (choice != 6) {
        cout << "\n--- MAIN MENU ---\n";
        cout << "1. View All Inventory\n";
        cout << "2. View Out-of-Stock Items\n";
        cout << "3. Add New Product\n";
        cout << "4. Restock a Product\n";
        cout << "5. Sell a Product\n";
        cout << "6. Exit\n";
        cout << "Enter your choice (1-6): ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                myShop.displayAllProducts();
                break;
            case 2:
                myShop.displayOutOfStock();
                break;
            case 3: {
                int type;
                string name, extraString;
                double price;
                int qty, extraInt;

                cout << "\nSelect Product Type (1: Cleaning, 2: Food, 3: Personal Care): ";
                cin >> type;

                cin.ignore();
                cout << "Enter Product Name: ";
                getline(cin, name);

                cout << "Enter Price: $";
                cin >> price;

                cout << "Enter Initial Quantity: ";
                cin >> qty;

                if (type == 1) {
                    cout << "Is it toxic? (1 for Yes, 0 for No): ";
                    cin >> extraInt;
                    myShop.addProduct(new CleaningProduct(name, price, qty, extraInt == 1));
                }
                else if (type == 2) {
                    cin.ignore();
                    cout << "Enter Expiration Date (YYYY-MM-DD): ";
                    getline(cin, extraString);
                    myShop.addProduct(new FoodItem(name, price, qty, extraString));
                }
                else if (type == 3) {
                    cout << "Is it safe for kids? (1 for Yes, 0 for No): ";
                    cin >> extraInt;
                    myShop.addProduct(new PersonalCare(name, price, qty, extraInt == 1));
                }
                else {
                    cout << "Invalid product type selected.\n";
                }
                break;
            }
            case 4:
                myShop.processRestock();
                break;
            case 5:
                myShop.processSale();
                break;
            case 6:
                cout << "Exiting the system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice! Please select an option from 1 to 6.\n";
        }
    }

    return 0;
}
