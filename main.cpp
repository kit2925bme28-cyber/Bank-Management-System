
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

class Bank {
private:
    int accountNo;
    string name;
    double balance;

public:
    Bank() {
        accountNo = 0;
        name = "";
        balance = 0;
    }

    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNo;

        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Deposit: ";
        cin >> balance;

        if (balance < 0) {
            cout << "Invalid initial deposit!\n";
            return;
        }

        ofstream file("bank_data.txt", ios::app);

        if (file.is_open()) {
            file << accountNo << " "
                 << quoted(name) << " "
                 << balance << endl;

            file.close();
            cout << "\nAccount created successfully!\n";
        } else {
            cout << "Unable to open file!\n";
        }
    }

    void deposit() {
        int acc;
        double amount;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> acc;

        ifstream inFile("bank_data.txt");
        ofstream outFile("temp.txt");

        while (inFile >> accountNo >> quoted(name) >> balance) {
            if (accountNo == acc) {
                found = true;

                cout << "Enter Deposit Amount: ";
                cin >> amount;

                if (amount > 0) {
                    balance += amount;
                    cout << "Deposit successful!\n";
                } else {
                    cout << "Invalid amount!\n";
                }
            }

            outFile << accountNo << " "
                    << quoted(name) << " "
                    << balance << endl;
        }

        inFile.close();
        outFile.close();

        remove("bank_data.txt");
        rename("temp.txt", "bank_data.txt");

        if (!found)
            cout << "Account not found!\n";
    }

    void withdraw() {
        int acc;
        double amount;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> acc;

        ifstream inFile("bank_data.txt");
        ofstream outFile("temp.txt");

        while (inFile >> accountNo >> quoted(name) >> balance) {
            if (accountNo == acc) {
                found = true;

                cout << "Enter Withdrawal Amount: ";
                cin >> amount;

                if (amount > 0 && amount <= balance) {
                    balance -= amount;
                    cout << "Withdrawal successful!\n";
                } else {
                    cout << "Invalid amount or insufficient balance!\n";
                }
            }

            outFile << accountNo << " "
                    << quoted(name) << " "
                    << balance << endl;
        }

        inFile.close();
        outFile.close();

        remove("bank_data.txt");
        rename("temp.txt", "bank_data.txt");

        if (!found)
            cout << "Account not found!\n";
    }

    void balanceEnquiry() {
        int acc;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> acc;

        ifstream file("bank_data.txt");

        while (file >> accountNo >> quoted(name) >> balance) {
            if (accountNo == acc) {
                found = true;

                cout << "\nCustomer Name: " << name;
                cout << "\nAccount Number: " << accountNo;
                cout << "\nAvailable Balance: Rs. "
                     << fixed << setprecision(2)
                     << balance << endl;
                break;
            }
        }

        file.close();

        if (!found)
            cout << "Account not found!\n";
    }

    void displayAccounts() {
        ifstream file("bank_data.txt");
        bool found = false;

        cout << "\n------ ALL BANK ACCOUNTS ------\n";

        while (file >> accountNo >> quoted(name) >> balance) {
            found = true;

            cout << "\nAccount Number: " << accountNo;
            cout << "\nCustomer Name: " << name;
            cout << "\nBalance: Rs. " << balance << endl;
            cout << "------------------------------\n";
        }

        file.close();

        if (!found)
            cout << "No accounts available!\n";
    }
};

int main() {
    Bank b;
    int choice;

    do {
        cout << "\n================================\n";
        cout << "     BANK MANAGEMENT SYSTEM\n";
        cout << "================================\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Amount\n";
        cout << "3. Withdraw Amount\n";
        cout << "4. Balance Enquiry\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";
        cout << "================================\n";

        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cout << "Invalid input!\n";
            break;
        }

        switch (choice) {
            case 1:
                b.createAccount();
                break;

            case 2:
                b.deposit();
                break;

            case 3:
                b.withdraw();
                break;

            case 4:
                b.balanceEnquiry();
                break;

            case 5:
                b.displayAccounts();
                break;

            case 6:
                cout << "\nThank you for using our bank!\n";
                break;

            default:
                cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
