#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>  // for setw
#include <limits> 
using namespace std;

// -------------------- Node for linked list --------------------
struct CartItem {
    string name;
    float price;
    int quantity;
    CartItem* next;

    // constructor for convenience
    CartItem(const string& n, float p, int q) {
        name = n;
        price = p;
        quantity = q;
        next = nullptr;
    }
};

// -------------------- ShoppingCart class --------------------
class ShoppingCart {
private:
    CartItem* head;  // points to first item in list

public:
    ShoppingCart() : head(nullptr) {}
    ~ShoppingCart() { clearCart(); }

    // Add a new item to the end of linked list
    void addItem(const string& name, float price, int quantity);

    // Remove item by name (first match)
    void removeItem(const string& name);

    // Update quantity of an existing item
    void updateQuantity(const string& name, int quantity);

    // Display all items in cart and total
    void viewCart() const;

    // Search item by name and show details
    void searchItem(const string& name) const;

    // Save cart to file (one item per line: name|price|quantity)
    void saveToFile(const string& filename = "cart.txt") const;

    // Load cart from file (appends items to current cart)
    void loadFromFile(const string& filename = "cart.txt");

    // Checkout: compute total, apply discount, display bill, save and clear cart
    void checkout();

    // Apply discount rules and return discount amount
    float applyDiscount(float total) const;

    // Clear all items and free memory
    void clearCart();
};

// -------------------- Implementation --------------------

void ShoppingCart::addItem(const string& name, float price, int quantity) {
    // If quantity <= 0 or price <= 0, reject
    if (quantity <= 0 || price <= 0) {
        cout << "Invalid price or quantity. Item not added.\n";
        return;
    }

    // If same item already exists, we will increase its quantity instead of adding duplicate
    CartItem* temp = head;
    while (temp != nullptr) {
        if (temp->name == name) {
            temp->quantity += quantity;
            cout << "Existing item found — quantity updated to " << temp->quantity << ".\n";
            return;
        }
        temp = temp->next;
    }

    // Create new node
    CartItem* newItem = new CartItem(name, price, quantity);

    if (head == nullptr) {
        head = newItem;
    } else {
        temp = head;
        while (temp->next != nullptr) temp = temp->next;
        temp->next = newItem;
    }
    cout << "Item added to cart: " << name << " x" << quantity << " (Rs. " << price << " each)\n";
}

void ShoppingCart::removeItem(const string& name) {
    if (head == nullptr) {
        cout << "Cart is empty. Nothing to remove.\n";
        return;
    }

    // If head is the item to remove
    if (head->name == name) {
        CartItem* toDelete = head;
        head = head->next;
        delete toDelete;
        cout << "Item removed from cart: " << name << "\n";
        return;
    }

    CartItem* prev = head;
    CartItem* curr = head->next;
    while (curr != nullptr) {
        if (curr->name == name) {
            prev->next = curr->next;
            delete curr;
            cout << "Item removed from cart: " << name << "\n";
            return;
        }
        prev = curr;
        curr = curr->next;
    }

    cout << "Item not found in cart: " << name << "\n";
}

void ShoppingCart::updateQuantity(const string& name, int quantity) {
    if (quantity < 0) {
        cout << "Quantity cannot be negative.\n";
        return;
    }

    CartItem* temp = head;
    while (temp != nullptr) {
        if (temp->name == name) {
            if (quantity == 0) {
                // treat as remove
                removeItem(name);
            } else {
                temp->quantity = quantity;
                cout << "Quantity updated for " << name << " to " << quantity << ".\n";
            }
            return;
        }
        temp = temp->next;
    }
    cout << "Item not found: " << name << "\n";
}

void ShoppingCart::viewCart() const {
    if (head == nullptr) {
        cout << "\nYour cart is empty.\n";
        return;
    }

    cout << "\n========== Your Shopping Cart ==========\n";
    cout << left << setw(25) << "Product" << setw(10) << "Price" << setw(10) << "Qty" << setw(12) << "Item Total" << "\n";
    cout << "---------------------------------------------------------\n";

    float total = 0.0f;
    CartItem* temp = head;
    while (temp != nullptr) {
        float itemTotal = temp->price * temp->quantity;
        cout << left << setw(25) << temp->name
             << setw(10) << temp->price
             << setw(10) << temp->quantity
             << setw(12) << itemTotal << "\n";
        total += itemTotal;
        temp = temp->next;
    }
    cout << "---------------------------------------------------------\n";
    cout << "Subtotal: Rs. " << total << "\n";
    cout << "=========================================\n";
}

void ShoppingCart::searchItem(const string& name) const {
    CartItem* temp = head;
    while (temp != nullptr) {
        if (temp->name == name) {
            cout << "Item Found: " << temp->name << " | Price: Rs. " << temp->price
                 << " | Quantity: " << temp->quantity << "\n";
            return;
        }
        temp = temp->next;
    }
    cout << "Item not found: " << name << "\n";
}

void ShoppingCart::saveToFile(const string& filename) const {
    ofstream out(filename);
    if (!out) {
        cout << "Error: cannot open file to save.\n";
        return;
    }

    // Save each item as: name|price|quantity
    CartItem* temp = head;
    while (temp != nullptr) {
        // write with '|' as separator to allow spaces in name
        out << temp->name << "|" << temp->price << "|" << temp->quantity << "\n";
        temp = temp->next;
    }

    out.close();
    cout << "Cart saved to file: " << filename << "\n";
}

void ShoppingCart::loadFromFile(const string& filename) {
    ifstream in(filename);
    if (!in) {
        // no file is not an error, just means no previous cart
        // cout << "No previous cart file found.\n";
        return;
    }

    // Clear any current list before loading to avoid duplicates
    clearCart();

    string line;
    while (getline(in, line)) {
        // Expected format: name|price|quantity
        // Find separators
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        if (p1 == string::npos || p2 == string::npos) continue;

        string name = line.substr(0, p1);
        string priceStr = line.substr(p1 + 1, p2 - p1 - 1);
        string qtyStr = line.substr(p2 + 1);

        float price = stof(priceStr);
        int qty = stoi(qtyStr);

        // Add directly to list (use addItem which merges same items)
        addItem(name, price, qty);
    }

    in.close();
    cout << "Previous cart loaded (if any) from " << filename << "\n";
}

float ShoppingCart::applyDiscount(float total) const {
    // Simple tiered discount logic
    if (total >= 5000.0f) return total * 0.20f;  // 20%
    if (total >= 3000.0f) return total * 0.10f;  // 10%
    if (total >= 1000.0f) return total * 0.05f;  // 5%
    return 0.0f;
}

void ShoppingCart::checkout() {
    if (head == nullptr) {
        cout << "Cart is empty. Nothing to checkout.\n";
        return;
    }

    // Calculate total
    float total = 0.0f;
    CartItem* temp = head;
    cout << "\n------ Checkout Details ------\n";
    cout << left << setw(25) << "Product" << setw(10) << "Price" << setw(8) << "Qty" << setw(12) << "ItemTotal" << "\n";
    cout << "--------------------------------------------------\n";
    while (temp != nullptr) {
        float itemTotal = temp->price * temp->quantity;
        cout << left << setw(25) << temp->name << setw(10) << temp->price << setw(8) << temp->quantity << setw(12) << itemTotal << "\n";
        total += itemTotal;
        temp = temp->next;
    }
    cout << "--------------------------------------------------\n";
    float discount = applyDiscount(total);
    float finalTotal = total - discount;

    cout << fixed << setprecision(2);
    cout << "Subtotal: Rs. " << total << "\n";
    cout << "Discount: Rs. " << discount << "\n";
    cout << "Final Amount Payable: Rs. " << finalTotal << "\n";
    cout << "Thank you for shopping with us!\n";

    // Save cart (bill) to file before clearing - optional
    saveToFile("cart.txt");

    // Clear cart (free memory)
    clearCart();
}

void ShoppingCart::clearCart() {
    CartItem* temp = head;
    while (temp != nullptr) {
        CartItem* toDelete = temp;
        temp = temp->next;
        delete toDelete;
    }
    head = nullptr;
}

// -------------------- Simple login helper --------------------
bool loginPrompt() {
    cout << "Do you want to login as admin? (y/n): ";
    char ch;
    cin >> ch;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (ch == 'y' || ch == 'Y') {
        string user, pass;
        cout << "Enter username: ";
        getline(cin, user);
        cout << "Enter password: ";
        getline(cin, pass);
        if (user == "admin" && pass == "123") {
            cout << "Login successful. Admin features enabled.\n";
            return true;
        } else {
            cout << "Wrong credentials. Continuing as guest.\n";
            return false;
        }
    }
    return false;
}

// -------------------- Main program (menu) --------------------
int main() {
    ShoppingCart cart;

    // Load existing cart file (if present)
    cart.loadFromFile("cart.txt");

    cout << "==========================================\n";
    cout << "       WELCOME TO SHOPPING CART SYSTEM     \n";
    cout << "==========================================\n";

    // optional login (not strictly required)
    bool isAdmin = loginPrompt();

    int choice = 0;
    while (true) {
        cout << "\n------ Shopping Cart Menu ------\n";
        cout << "1. Add Item\n";
        cout << "2. Remove Item\n";
        cout << "3. Update Quantity\n";
        cout << "4. Search Item\n";
        cout << "5. View Cart\n";
        cout << "6. Checkout\n";
        cout << "7. Save Cart to File\n";
        cout << "8. Clear Cart\n";
        cout << "9. Exit\n";
        cout << "Enter choice: ";
        if (!(cin >> choice)) {
            // invalid input, clear and continue
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number between 1 and 9.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear newline

        if (choice == 1) {
            // Add Item: use getline to allow spaces in product name
            string name;
            float price;
            int qty;
            cout << "Enter product name: ";
            getline(cin, name);
            cout << "Enter price (number): ";
            cin >> price;
            cout << "Enter quantity (integer): ";
            cin >> qty;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cart.addItem(name, price, qty);
        }
        else if (choice == 2) {
            string name;
            cout << "Enter product name to remove: ";
            getline(cin, name);
            cart.removeItem(name);
        }
        else if (choice == 3) {
            string name;
            int qty;
            cout << "Enter product name to update quantity: ";
            getline(cin, name);
            cout << "Enter new quantity: ";
            cin >> qty;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cart.updateQuantity(name, qty);
        }
        else if (choice == 4) {
            string name;
            cout << "Enter product name to search: ";
            getline(cin, name);
            cart.searchItem(name);
        }
        else if (choice == 5) {
            cart.viewCart();
        }
        else if (choice == 6) {
            cart.checkout();
        }
        else if (choice == 7) {
            cart.saveToFile("cart.txt");
        }
        else if (choice == 8) {
            cout << "Are you sure you want to clear the cart? (y/n): ";
            char c; cin >> c; cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (c == 'y' || c == 'Y') {
                cart.clearCart();
                cout << "Cart cleared.\n";
            } else {
                cout << "Clear cancelled.\n";
            }
        }
        else if (choice == 9) {
            cout << "Exiting program. Goodbye!\n";
            break;
        }
        else {
            cout << "Invalid choice — please choose a number 1..9.\n";
        }
    }

    return 0;
}
