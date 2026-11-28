// Healthy Cafe Management System
// Console-based cafe ordering system demonstrating OOP in C++:
// encapsulation, inheritance, polymorphism (virtual functions) and file I/O.

#include <iostream>
#include <iomanip>
#include <fstream>
#include <limits>
#include <memory>
#include <string>
#include <vector>
using namespace std;

const string ORDERS_FILE = "orders.txt";

// Reads an integer safely: rejects letters and other invalid input.
int readInt(const string& prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// ---------------- MenuItem ----------------
class MenuItem
{
private:
    string name;
    double price;
    int calories;

public:
    MenuItem(const string& n, double p, int c) : name(n), price(p), calories(c) {}

    string getName() const { return name; }
    double getPrice() const { return price; }
    int getCalories() const { return calories; }
};

// ---------------- Customer (base class) ----------------
class Customer
{
protected:
    string name;

public:
    explicit Customer(const string& n) : name(n) {}
    virtual ~Customer() = default;

    string getName() const { return name; }

    // Polymorphism: each customer type decides its own discount.
    virtual double discountRate() const { return 0.0; }
    virtual string type() const { return "Regular"; }
};

// ---------------- StudentCustomer (derived class) ----------------
class StudentCustomer : public Customer
{
public:
    explicit StudentCustomer(const string& n) : Customer(n) {}

    double discountRate() const override { return 0.35; } // 35% off
    string type() const override { return "Student (35% off)"; }
};

// ---------------- Order ----------------
class Order
{
private:
    unique_ptr<Customer> cust;
    vector<MenuItem> items;

public:
    explicit Order(unique_ptr<Customer> c) : cust(move(c)) {}

    void addItem(const MenuItem& m) { items.push_back(m); }
    bool isEmpty() const { return items.empty(); }

    double subtotal() const
    {
        double sum = 0;
        for (const MenuItem& item : items)
            sum += item.getPrice();
        return sum;
    }

    double total() const { return subtotal() * (1.0 - cust->discountRate()); }

    int totalCalories() const
    {
        int sum = 0;
        for (const MenuItem& item : items)
            sum += item.getCalories();
        return sum;
    }

    // One function writes the receipt to any output stream:
    // the screen (cout) or a file (ofstream). No duplicated code.
    void writeReceipt(ostream& out) const
    {
        out << fixed << setprecision(2);
        out << "---- Receipt ----\n";
        out << "Name: " << cust->getName() << "\n";
        out << "Customer: " << cust->type() << "\n";
        out << "Items:\n";
        for (const MenuItem& item : items)
            out << "  - " << left << setw(10) << item.getName()
                << right << setw(8) << item.getPrice() << " BDT\n";
        out << "Total Calories: " << totalCalories() << " kcal\n";
        out << "Subtotal: " << subtotal() << " BDT\n";
        out << "Total Bill: " << total() << " BDT\n";
        out << "-----------------\n";
    }

    bool save(const string& filename) const
    {
        ofstream f(filename, ios::app); // append, so old orders are kept
        if (!f)
            return false;
        writeReceipt(f);
        return true;
    }
};

// ---------------- Cafe ----------------
class Cafe
{
private:
    vector<MenuItem> menu;

    void showMenu() const
    {
        cout << "\n--- MENU ---\n" << fixed << setprecision(2);
        for (size_t i = 0; i < menu.size(); i++)
            cout << i + 1 << ". " << left << setw(10) << menu[i].getName()
                 << right << setw(8) << menu[i].getPrice() << " BDT  "
                 << menu[i].getCalories() << " kcal\n";
    }

    void placeOrder()
    {
        string name;
        cout << "Enter your name: ";
        getline(cin, name);

        char s;
        cout << "Are you a university student? (y/n): ";
        cin >> s;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        unique_ptr<Customer> cust;
        if (s == 'y' || s == 'Y')
            cust = make_unique<StudentCustomer>(name);
        else
            cust = make_unique<Customer>(name);

        Order order(move(cust));

        int itemChoice;
        do
        {
            showMenu();
            itemChoice = readInt("Choose item number (0 to finish): ");
            if (itemChoice > 0 && itemChoice <= (int)menu.size())
            {
                order.addItem(menu[itemChoice - 1]);
                cout << menu[itemChoice - 1].getName() << " added.\n";
            }
            else if (itemChoice != 0)
                cout << "Invalid item, try again!\n";
        } while (itemChoice != 0);

        if (order.isEmpty())
        {
            cout << "No items selected. Order cancelled.\n";
            return;
        }

        cout << "\n";
        order.writeReceipt(cout);
        if (order.save(ORDERS_FILE))
            cout << "Order saved!\n";
        else
            cout << "Error: could not save the order.\n";
    }

    void viewOrders() const
    {
        ifstream f(ORDERS_FILE);
        if (!f)
        {
            cout << "No previous orders found.\n";
            return;
        }
        cout << "\n---- Previous Orders ----\n";
        string line;
        while (getline(f, line))
            cout << line << "\n";
    }

public:
    Cafe()
    {
        menu.emplace_back("Burger", 90, 300);
        menu.emplace_back("Pizza", 120, 500);
        menu.emplace_back("Salad", 60, 150);
        menu.emplace_back("Pasta", 40, 400);
    }

    void run()
    {
        cout << "WELCOME To Our Healthy Cafe!\n";
        int choice;
        do
        {
            cout << "\n1. Place New Order\n2. View Previous Orders\n0. Exit\n";
            choice = readInt("Choose: ");
            switch (choice)
            {
            case 1: placeOrder(); break;
            case 2: viewOrders(); break;
            case 0: break;
            default: cout << "Invalid input, please select 1, 2 or 0!\n";
            }
        } while (choice != 0);
        cout << "Thank You! Please Visit Us Again.\n";
    }
};

int main()
{
    Cafe cafe;
    cafe.run();
    return 0;
}
