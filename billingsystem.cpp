#include <iostream>
#include <fstream>
#include <sstream>
#include <windows.h>

using namespace std;

class Bill {
private:
    string Item;
    int Rate, Quantity;

public:
    Bill() : Item(""), Rate(0), Quantity(0) { }

    void setItem(string item) {
        Item = item;
    }

    void setRate(int rate) {
        Rate = rate;
    }

    void setQuant(int quant) {
        Quantity = quant;
    }

    string getItem() {
        return Item;
    }

    int getRate() {
        return Rate;
    }

    int getQuant() {
        return Quantity;
    }
};

void addItem(Bill &b) {
    bool close = false;
    while (!close) {
        int choice;
        cout << "\t1. Add." << endl;
        cout << "\t2. Close." << endl;
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1) {
            system("cls");
            string item;
            int rate, quant;

            cout << "Enter Item Name: ";
            cin >> item;
            b.setItem(item);

            cout << "Enter Item Rate: ";
            cin >> rate;
            b.setRate(rate);

            cout << "Enter Item Quantity: ";
            cin >> quant;
            b.setQuant(quant);

            ofstream out("C:\\Downloads\\billing_system\\bill.txt", ios::app);
            if (!out) {
                cout << "Error: File can't be opened" << endl;
            } else {
                out << b.getItem() << ":" << b.getRate() << ":" << b.getQuant() << endl;
                out.close();
                cout << "Item added: " << b.getItem() << ":" << b.getRate() << ":" << b.getQuant() << endl;
            }

            Sleep(3000);
        } else if (choice == 2) {
            system("cls");
            close = true;
            cout << "Back to main menu" << endl;
            Sleep(3000);
        }
    }
}

void printBill() {
    system("cls");
    int count = 0;
    bool close = false;
    while (!close) {
        system("cls");
        int choice;
        cout << "\t1. Add Bill" << endl;
        cout << "\t2. Close Session" << endl;
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1) {
            string item;
            int quant;
            cout << "Enter Item: ";
            cin >> item;
            cout << "Enter Quantity: ";
            cin >> quant;

            ifstream in("C:\\Downloads\\billing_system\\bill.txt");
            ofstream out("C:\\Downloads\\billing_system\\bill_temp.txt");

            string line;
            bool found = false;

            while (getline(in, line)) {
                stringstream ss(line);
                string itemName;
                int itemRate, itemQuant;
                char delimiter;

                getline(ss, itemName, ':');
                ss >> itemRate >> delimiter >> itemQuant;

                if (item == itemName) {
                    found = true;
                    if (quant <= itemQuant) {
                        int amount = itemRate * quant;
                        cout << "Item | Rate | Quantity | Amount" << endl;
                        cout << itemName << " " << itemRate << " " << quant << " " << amount << endl;

                        int newQuant = itemQuant - quant;
                        count += amount;

                        if (newQuant > 0) {
                            out << itemName << ":" << itemRate << ":" << newQuant << endl;
                        }
                    } else {
                        cout << "Sorry, not enough quantity of " << item << " available." << endl;
                        out << line << endl;
                    }
                } else {
                    out << line << endl;
                }
            }

            if (!found) {
                cout << "Item not available." << endl;
            }

            in.close();
            out.close();
            remove("C:\\Downloads\\billing_system\\bill.txt");
            rename("C:\\Downloads\\billing_system\\bill_temp.txt", "C:\\Downloads\\billing_system\\bill.txt");

            Sleep(3000);
        } else if (choice == 2) {
            close = true;
            cout << "Counting total bill..." << endl;
            Sleep(3000);
        }
    }
    system("cls");
    cout << endl << endl;
    cout << "Total Bill: " << count << endl << endl;
    cout << "Thanks for shopping" << endl;
    Sleep(5000);
}

int main() {
    Bill b;
    bool exit = false;
    while (!exit) {
        system("cls");
        int val;
        cout << "Billing System" << endl;
        cout << "**************" << endl;
        cout << "\t1. Add Item." << endl;
        cout << "\t2. Print Bill." << endl;
        cout << "\t3. Exit." << endl;
        cout << "Enter Choice: ";
        cin >> val;

        if (val == 1) {
            system("cls");
            addItem(b);
            Sleep(3000);
        } else if (val == 2) {
            printBill();
        } else if (val == 3) {
            system("cls");
            exit = true;
            cout << "Goodbye!" << endl;
            Sleep(3000);
        }
    }

    return 0;
}
