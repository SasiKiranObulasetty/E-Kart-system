#include <bits/stdc++.h> 
#include<conio.h>

using namespace std;
class UserInterface {
public:
    virtual void create() = 0;
    virtual bool login() = 0;
    virtual void addBalance(double amount) = 0;
    virtual double getBalance() const = 0;
    virtual bool accountCreated() const = 0;
};
class User : public UserInterface {
    string username;
    string password;
    long long int phone;
    string email;
    double balance;
    bool isCreated;
   void saveUserData() const {
        ofstream outFile(username + "_data.txt");
        if (!outFile) {
            throw runtime_error("Could not create user data file");
        }
        outFile << username << endl
               << password << endl
               << phone << endl
               << email << endl
               << fixed << setprecision(2) << balance << endl;
        outFile.close();
        vector<pair<string, string>> users;
        bool found = false;
        ifstream inFile("all_users.txt");
        string fileUsername, filePassword;
        while (inFile >> fileUsername >> filePassword) {
            if (fileUsername == username) {
                users.push_back({username, password});
                found = true;
            } else {
                users.push_back({fileUsername, filePassword});
            }
        }
        inFile.close();
        if (!found) {
            users.push_back({username, password});
        }
        ofstream outUsers("all_users.txt");
        for (const auto& user : users) {
            outUsers << user.first << " " << user.second << endl;
        }
        outUsers.close();
    }
    bool loadUserData(const string& user) {
        ifstream inFile(user + "_data.txt");
        if (!inFile) return false;
        string balanceStr;
        getline(inFile, username);
        getline(inFile, password);
        inFile >> phone;
        inFile.ignore(); 
        getline(inFile, email);
        getline(inFile, balanceStr);
        try {
            balance = stod(balanceStr);
        } catch (...) {
            balance = 10000; 
        }
        inFile.close();
        isCreated = true;
        return true;
    }
public:
    User() : balance(10000), isCreated(false) {}
    string getPassword() {
        string pass;
        char ch;
        while ((ch = _getch()) != '\r') {  
            if (ch == '\b' && !pass.empty()) {  
                cout << "\b \b";
                pass.pop_back();
            } else if (isprint(ch)) {
                pass += ch;
                cout << '*';
            }
        }
        cout << endl;
        return pass;
    }
    bool isUnique(const string& checkName, const string& checkPass = "") {
        ifstream file("all_users.txt");
        string fileUsername, filePassword;
        while (file >> fileUsername >> filePassword) {
            if (fileUsername == checkName || (!checkPass.empty() && filePassword == checkPass)) {
                return false;
            }
        }
        return true;
    }
    void create() override {
        while (true) {
            cout << "Enter Your Name: ";
            cin >> username;
            bool validName = !username.empty() && all_of(username.begin(), username.end(), ::isalpha);
            if (!validName) {
                cout << "Invalid input. Please enter a name with letters only." << endl;
                continue;
            }
            ifstream file("all_users.txt");
            string fileUsername;
            bool duplicateFound = false;
            while (file >> fileUsername) {
                if (fileUsername == username) {
                    cout << "Username already exists. Please choose a different name." << endl;
                    duplicateFound = true;
                    break;
                }
            }
            file.close();
            if (duplicateFound) {
                continue;
            }
            break;
        }
        while (true) {
            cout << "Enter Phone Number: ";
            cin >> phone;
            if (to_string(phone).length() == 10) {
                break;
            } else {
                cout << "Invalid phone number! Please enter a 10-digit number." << endl;
            }
        }
        while (true) {
            cout << "Enter Your E-Mail: ";
            cin >> email;
            size_t at_pos = email.find("@");
            size_t dot_pos = email.find(".", at_pos);
            if (at_pos != string::npos && dot_pos != string::npos && dot_pos > at_pos) {
                break;
            } else {
                cout << "Invalid email address! Please enter a valid email." << endl;
            }
        }
        while (true) {
            cout << "Enter Password: ";
            password = getPassword();
            if (isUnique(username, password)) {
                break;
            } else {
                cout << "This password is already in use. Please choose a different password." << endl;
            }
        }
        ofstream userList("all_users.txt", ios::app);
        userList << username << " " << password <<endl;
        userList.close();
        isCreated = true;
        saveUserData();
        cout << "Account created successfully!" << endl;
    }
    bool login() override {
        string usernameInput, passwordInput;
        cout << "Enter the UserName: ";
        cin >> usernameInput;
        if (!loadUserData(usernameInput)) {
            cout << "User  not found! Please sign up." << endl;
            return false;
        }
        cout << "Enter the Password: ";
        passwordInput = getPassword();
        if (password == passwordInput) {
            cout << "Login successful!" << endl;
            return true;
        } else {
            cout << "Invalid Password!" << endl;
            return false;
        }
    }
    bool accountCreated() const override {
        return isCreated;
    }
    void addBalance(double amount) override {
        balance += amount;
        saveUserData();
    }
    double getBalance() const override {
        return balance;
    }
    bool deductBalance(double amount) {
        if (balance >= amount) {
            balance -= amount;
            saveUserData();
            return true;
        } else {
            return false;
        }
    }
    string getUsername() const { return username; }
    string getEmail() const { return email; }
    long long int getPhone() const { return phone; }
    void logout() {
        saveUserData();
    }
    void updateUsername(const string& newUsername) {
        username = newUsername;
        saveUserData();
    }
    void updatePhone(long long newPhone) {
        phone = newPhone;
        saveUserData();
    }
    void updateEmail(const string& newEmail) {
        email = newEmail;
        saveUserData();
    }
    void updatePassword(const string& newPassword) {
        password = newPassword;
        saveUserData();
    }
};
class Item {
public:
    string name;
    string size;
    int quantity;
    double price;
    Item(string n, string s, int q, double p) : name(n), size(s), quantity(q), price(p) {}
    double getTotalPrice() const {
        return price * quantity;
    }
};
class Cart {
    vector<Item> cartItems;
    vector<Item> orderedItems;
    void saveCartData(const string& username) const {
        ofstream outCart(username + "_cart.txt");
        if (!outCart) {
            throw runtime_error("Could not create cart file");
        }
        for (const auto& item : cartItems) {
            outCart << item.name << endl 
                   << item.size << endl 
                   << item.quantity << endl
                   << fixed << setprecision(2) << item.price << endl;
        }
        outCart.close();
        ofstream outOrdered(username + "_ordered.txt");
        if (!outOrdered) {
            throw runtime_error("Could not create ordered items file");
        }
        for (const auto& item : orderedItems) {
            outOrdered << item.name << endl
                      << item.size << endl 
                      << item.quantity << endl
                      << fixed << setprecision(2) << item.price << endl;
        }
        outOrdered.close();
    }
public:
   void loadCartData(const string& username) {
        cartItems.clear();
        orderedItems.clear();
        ifstream inCart(username + "_cart.txt");
        if (inCart) {
            string name, size, quantityStr, priceStr;
            while (getline(inCart, name) && getline(inCart, size) && getline(inCart, quantityStr)&&
                getline(inCart, priceStr)) {
                try {
                    int quantity = stoi(quantityStr);
                    double price = stod(priceStr);
                    cartItems.emplace_back(name, size, quantity, price);
                } catch (...) {
                    continue;
                }
            }
        }
        inCart.close();
        ifstream inOrdered(username + "_ordered.txt");
        if (inOrdered) {
            string name, size, quantityStr, priceStr;
            while (getline(inOrdered, name) && getline(inOrdered, size) && getline(inOrdered, quantityStr)&& getline(inOrdered, priceStr)) {
                try {
                    int quantity = stoi(quantityStr);
                    double price = stod(priceStr);
                    orderedItems.emplace_back(name, size, quantity, price);
                } catch (...) {
                    continue;
                }
            }
        }
        inOrdered.close();
    }
    void addItemToCart(Item item, User &user) {
        cartItems.push_back(item);
        saveCartData(user.getUsername()); 
    }
    void addItemToOrdered(Item item, User &user) {
        orderedItems.push_back(item);
        saveCartData(user.getUsername()); 
    }
    void displayCart() const {
        if (cartItems.empty()) {
            cout << "Your cart is empty!" << endl;
            return;
        }
        cout << left << setw(30) << "Item" << setw(10) << "Size" << setw(10) << "Quantity" << setw(15) << "Price (Each)" << setw(15) << "Total Price" << endl;
        cout << "-------------------------------------------------------------------------" << endl;
        for (const auto& item : cartItems) {
            cout << left << setw(30) << item.name << setw(10) << item.size << setw(10) << item.quantity
                 << setw(15) << item.price << setw(15) << item.getTotalPrice() << endl;
        }
        cout << endl;
    }
    void displayOrderedItems() const {
        cout << left << setw(30) << "Item" << setw(10) << "Size" << setw(10) << "Quantity" << setw(15) << "Price (Each)" << setw(15) << "Total Price" << endl;
        cout << "--------------------------------------------------------------------------" << endl;
        double totalMoney = 0;
        for (const auto& item : orderedItems) {
            cout << left << setw(30) << item.name << setw(10) << item.size << setw(10) << item.quantity
                 << setw(15) << item.price << setw(15) << item.getTotalPrice() << endl;
            totalMoney += item.getTotalPrice();
        }
        cout << "\nTotal: " << totalMoney << endl;
    }
   bool purchaseFromCart(User& user) {
        if (cartItems.empty()) {
            cout << "Your cart is empty! Add items to the cart before purchasing." << endl;
            return false;
        }
        displayCart();
        cout << "Enter the number of the item you want to purchase: ";
        int itemNumber;
        cin >> itemNumber;
        if (itemNumber < 1 || itemNumber > static_cast<int>(cartItems.size())) {
            cout << "Invalid selection!" << endl;
            return false;
        }
        Item selectedItem = cartItems[itemNumber - 1];
        double totalPrice = selectedItem.getTotalPrice();
        if (user.deductBalance(totalPrice)) {
            orderedItems.push_back(selectedItem);
            cartItems.erase(cartItems.begin() + (itemNumber - 1));
            saveCartData(user.getUsername());
            cout << "Item '" << selectedItem.name << "' has been successfully purchased!" << endl;
            return true;
        } else {
            cout << "You do not have enough balance to purchase this item." << endl;
            return false;
        }
    }
  bool removeItemFromCart(User& user) {
    if (cartItems.empty()) {
        cout << "Your cart is empty! No items to delete." << endl;
        return false;
    }
    displayCart();
    cout << "Enter the number of the item you want to remove: ";
    int itemNumber;
    cin >> itemNumber;
    if (itemNumber < 1 || itemNumber > static_cast<int>(cartItems.size())) {
        cout << "Invalid selection!" << endl;
        return false;
    }
    string removedItemName = cartItems[itemNumber - 1].name;
    cartItems.erase(cartItems.begin() + (itemNumber - 1));
    saveCartData(user.getUsername());
    cout << "Item '" << removedItemName << "' has been removed from the cart!" << endl;
    return true;
}
};
class Category :public Cart{
public:
    virtual void displaySubCategories(Cart& cart, User& user) = 0;
protected:
    void purchaseItem(Item& newItem, Cart& cart, User& user) {
        cout << "1. Buy Now" << endl;
        cout << "2. Add to Cart" << endl;
        int option;
        cin >> option;
        if (option == 1) {
            if (user.deductBalance(newItem.getTotalPrice())) {
                cart.addItemToOrdered(newItem, user);
                cout << "Item Purchased!" << endl;
            } else {
                cout << "Balance not sufficient to purchase this item!" << endl;
            }
        } else if(option == 2) {
            cart.addItemToCart(newItem, user);
            cout << "Item Added to Cart!" << endl;
        }
        else{
                    cout << "Invalid choice! Please try again.\n";
                
        }
    }
};class Grocery : public Category {
public:
    void displaySubCategories(Cart& cart, User& user)  {
        int choice;
        while (true) {  
            cout << "Select an option from Grocery:\n";
            cout << "1. Fruits\n";
            cout << "2. Vegetables\n";
            cout << "3. Dairy\n";
            cout << "4. Beverages\n";
            cout << "5. Snacks\n";
            cout << "6. Exit\n";
            cout << "Enter your choice (1-6): ";
            cin >> choice;
            Item newItem("", "", 1, 100);
            switch (choice) {
                case 1: newItem = Item("Fruits", "Dozen", 1, 100); break;
                case 2: newItem = Item("Vegetables", "1Kg", 1, 50); break;
                case 3: newItem = Item("Dairy", "1L", 1, 60); break;
                case 4: newItem = Item("Beverages", "1L", 1, 80); break;
                case 5: newItem = Item("Snacks", "500g", 1, 40); break;
                case 6: 
                    cout << "Exiting Grocery section.\n";
                    return;  
                default: 
                    cout << "Invalid choice! Please try again.\n";
                    continue; 
            }
            purchaseItem(newItem, cart, user); 
        }
    }
};class Fashion : public Category {
public:
    void displaySubCategories(Cart& cart, User& user) {
        int choice;
        while (true) { 
            cout << "Select an option from Fashion:\n";
            cout << "1. Men's Clothes\n";
            cout << "2. Men's Footwear\n";
            cout << "3. Men's Accessories\n";
            cout << "4. Women's Clothes\n";
            cout << "5. Women's Footwear\n";
            cout << "6. Women's Accessories\n";
            cout << "7. Exit\n";
            cout << "Enter your choice (1-7): ";
            cin >> choice;
            Item newItem("", "", 1, 0); 
            switch (choice) {
                case 1: 
                    newItem = Item("Men's Clothes", "M", 1, 500);
                    break;
                case 2: 
                    newItem = Item("Men's Footwear", "Size 9", 1, 800);
                    break;
                case 3: 
                    newItem = Item("Men's Accessories", "Standard", 1, 300);
                    break;
                case 4: 
                    newItem = Item("Women's Clothes", "M", 1, 600);
                    break;
                case 5: 
                    newItem = Item("Women's Footwear", "Size 7", 1, 750);
                    break;
                case 6: 
                    newItem = Item("Women's Accessories", "Standard", 1, 350);
                    break;
                case 7: 
                    cout << "Exiting Fashion section.\n";
                    return;   
                default: 
                    cout << "Invalid choice! Please try again.\n";
                    continue;  
            }
            purchaseItem(newItem, cart, user);  
        }
    }
};
class Appliances : public Category {
public:
    void displaySubCategories(Cart& cart, User& user)  {
        int choice;
        while (true) { 
            cout << "Select an option from Appliances:\n";
            cout << "1. Kitchen Appliances\n";
            cout << "2. Home Appliances\n";
            cout << "3. Large Appliances\n";
            cout << "4. Small Appliances\n";
            cout << "5. Exit\n";
            cout << "Enter your choice (1-5): ";
            cin >> choice;
            Item newItem("", "", 1, 0); 
            switch (choice) {
                case 1: 
                    newItem = Item("Kitchen Appliances", "1 unit", 1, 1500);
                    break;
                case 2: 
                    newItem = Item("Home Appliances", "1 unit", 1, 2000);
                    break;
                case 3: 
                    newItem = Item("Large Appliances", "1 unit", 1, 5000);
                    break;
                case 4: 
                    newItem = Item("Small Appliances", "1 unit", 1, 800);
                    break;
                case 5: 
                    cout << "Exiting Appliances section.\n";
                    return; 
                default: 
                    cout << "Invalid choice! Please try again.\n";
                    continue; 
            }
            purchaseItem(newItem, cart, user); 
        }
    }
};
int main() {
    int choice = 0, choice1 = 0;
    User u;
    Cart cart;
    while (true) {
        cout << "1. Login" << endl;
        cout << "2. Sign Up" << endl;
        cout << "3. Exit" << endl;
        cin >> choice;
        cin.ignore();
        switch (choice) {
        case 1: {
            if (u.login()) {
                cart.loadCartData(u.getUsername());
                while (true) {
                    cout << "1. Add Order" << endl;
                    cout << "2. View Cart" << endl;
                    cout << "3. Purchase Item from Cart" << endl;
                    cout << "4. Delete Item from Cart" << endl;
                    cout << "5. View Ordered List" << endl;
                    cout << "6. Balance" << endl;
                    cout << "7. Profile" << endl;
                    cout << "8. Logout" << endl;
                    cin >> choice1;
                    cin.ignore();
                    switch (choice1) {
                    case 1: { 
                       int categoryChoice;
                        while (true) {
                            cout << "\nSelect Category:\n";
                            cout << "1. Grocery\n";
                            cout << "2. Fashion\n";
                            cout << "3. Appliances\n";
                            cout << "4. Exit\n";
                            cout << "Enter your choice (1-4): ";
                            cin >> categoryChoice;
                            Category* category = nullptr;
                            switch (categoryChoice) {
                                case 1: category = new Grocery(); break;
                                case 2: category = new Fashion(); break;
                                case 3: category = new Appliances(); break;
                                case 4: 
                                    cout << "Returning to main menu..." << endl;
                                    break;
                                default:
                                    cout << "Invalid choice! Please try again.\n";
                                    continue;  
                            }
                            if (category != nullptr) {
                                category->displaySubCategories(cart, u);
                            }
                            if (categoryChoice == 4) {
                                break; 
                            }
                        }
                        break;
                        }
                        break;
                    
                    case 2:
                        cart.displayCart();
                        break;
                    case 3:
                        cart.purchaseFromCart(u);
                        break;
                    case 4:
                        cart.removeItemFromCart(u);
                        break;
                    case 5:
                        cart.displayOrderedItems();
                        break;
                    case 6: {
                        int balChoice;
                        do {
                            cout << "1. View Balance" << endl;
                            cout << "2. Add Balance" << endl;
                            cout << "3. Exit to Main Menu" << endl;
                            cin >> balChoice;
                            switch (balChoice) {
                                case 1:
                                    cout << "Your Current Balance: " << u.getBalance() << endl;
                                    break;
                                case 2: {
                                    double addAmt;
                                    cout << "Enter amount to add: ";
                                    cin >> addAmt;
                                    u.addBalance(addAmt);
                                    cout << "Balance updated successfully!" << endl;
                                    break;
                                }
                                case 3:
                                    cout << "Exiting Balance Menu..." << endl;
                                    break;
                                default:
                                    cout << "Invalid choice! Please choose again." << endl;
                            }
                        } while (balChoice != 3);
                        break;
                    }
                    case 7: {
                        int profileChoice;
                        do {
                            cout << "1. View Profile" << endl;
                            cout << "2. Update Profile" << endl;
                            cout << "3. Exit to Main Menu" << endl;
                            cin >> profileChoice;
                            cin.ignore();
                            switch (profileChoice) {
                                case 1:
                                    cout << "Profile Information:" << endl;
                                    cout << "Username: " << u.getUsername() << endl;
                                    cout << "Phone Number: " << u.getPhone() << endl;
                                    cout << "Email: " << u.getEmail() << endl;
                                    cout << "Balance: " << u.getBalance() << endl;
                                    break;
                                case 2: {
                                    int updateChoice;
                                    cout << "What would you like to update?" << endl;
                                    cout << "1. Username" << endl;  
                                    cout << "2. Phone Number" << endl;
                                    cout << "3. Email" << endl;
                                    cout << "4. Password" << endl;
                                    cin >> updateChoice;
                                    cin.ignore();
                                    switch (updateChoice) {
                                        case 1: { 
                                            string newUsername;
                                            cout << "Enter New Username: ";
                                            getline(cin, newUsername);
                                            u.updateUsername(newUsername);
                                            cout << "Username updated successfully!" << endl;
                                            break;
                                        }
                                        case 2: {  
                                            long long newPhone;
                                            while (true) {
                                                cout << "Enter New Phone Number: ";
                                                cin >> newPhone;
                                                if (to_string(newPhone).length() == 10) {
                                                    u.updatePhone(newPhone);  
                                                    cout << "Phone number updated successfully!" << endl;
                                                    break;
                                                } else {
                                                    cout << "Invalid phone number! Please enter a 10-digit number." << endl;
                                                }
                                            }
                                            break;
                                        }
                                        case 3: {  
                                            string newEmail;
                                            while (true) {
                                                cout << "Enter New E-Mail: ";
                                                cin >> newEmail;
                                                size_t at_pos = newEmail.find("@");
                                                size_t dot_pos = newEmail.find(".", at_pos);
                                                if (at_pos != string::npos && dot_pos != string::npos && dot_pos > at_pos) {
                                                    u.updateEmail(newEmail);  
                                                    cout << "Email updated successfully!" << endl;
                                                    break;
                                                } else {
                                                    cout << "Invalid email address! Please enter a valid email." << endl;
                                                }
                                            }
                                            break;
                                        }
                                        case 4: {  
                                            string newPassword;
                                            cout << "Enter New Password: ";
                                            cin >> newPassword;
                                            u.updatePassword(newPassword);  
                                            cout << "Password updated successfully!" << endl;
                                            break;
                                        }
                                        default:
                                            cout << "Invalid option!" << endl;
                                            break;
                                    }
                                    break;
                                }
                                case 3:
                                    cout << " Exiting Profile Menu..." << endl;
                                    break;
                                default:
                                    cout << "Invalid choice! Please choose again." << endl;
                            }
                        } while (profileChoice != 3); 
                        break;
                    }
                    case 8: {
                        u.logout();
                        cout << "Logged out successfully!" << endl;
                        break;
                    }
                    default:
                        cout << "Invalid choice!" << endl;
                        break;
                    }
                    if (choice1 == 8) break;
                }
            }
            break;
        }
        case 2:
            u.create();
            break;
        case 3:
            cout << "Exiting..." << endl;
            return 0;
        default:
            cout << "Invalid choice!" << endl;
        }
    } 
    return 0;
}