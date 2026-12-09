#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

class BankAccount
{
private:
    int accountNo;
    string name, phone, address;
    double balance;
    vector<string> history;

    static int nextAccountNo;

public:
    BankAccount()
    {
        accountNo = nextAccountNo++;
        balance = 0;
    }

    int getAccountNo()
    {
        return accountNo;
    }

    void createAccount()
    {
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Phone: ";
        getline(cin, phone);

        cout << "Enter Address: ";
        getline(cin, address);

        cout << "Enter Initial Deposit: ";
        cin >> balance;

        history.push_back("Account Created");

        cout << "\nAccount Created Successfully!\n";
        cout << "Your Account Number: " << accountNo << endl;
    }

    void deposit()
    {
        double amount;

        cout << "Enter Amount: ";
        cin >> amount;

        balance += amount;

        history.push_back("Deposited Rs." + to_string((int)amount));

        cout << "Deposit Successful.\n";
    }

    void withdraw()
    {
        double amount;

        cout << "Enter Amount: ";
        cin >> amount;

        if(balance >= amount)
        {
            balance -= amount;

            history.push_back("Withdrawn Rs." + to_string((int)amount));

            cout << "Withdrawal Successful.\n";
        }
        else
        {
            cout << "Insufficient Balance.\n";
        }
    }

    void checkBalance()
    {
        cout << "Current Balance: Rs." << balance << endl;
    }

    void display()
    {
        cout << "\n----- ACCOUNT DETAILS -----\n";
        cout << "Account No : " << accountNo << endl;
        cout << "Name       : " << name << endl;
        cout << "Phone      : " << phone << endl;
        cout << "Address    : " << address << endl;
        cout << "Balance    : Rs." << balance << endl;
    }

    void updateDetails()
    {
        cin.ignore();

        cout << "Enter New Name: ";
        getline(cin, name);

        cout << "Enter New Phone: ";
        getline(cin, phone);

        cout << "Enter New Address: ";
        getline(cin, address);

        cout << "Details Updated Successfully.\n";
    }

    void showHistory()
    {
        cout << "\nTransaction History:\n";

        for(string h : history)
        {
            cout << h << endl;
        }
    }

    void saveToFile(ofstream &file)
    {
        file << accountNo << "\n"
             << name << "\n"
             << phone << "\n"
             << address << "\n"
             << balance << "\n";
    }
};

int BankAccount::nextAccountNo = 1001;

int searchAccount(vector<BankAccount>& accounts, int accNo)
{
    for(int i = 0; i < accounts.size(); i++)
    {
        if(accounts[i].getAccountNo() == accNo)
            return i;
    }
    return -1;
}

int main()
{
    vector<BankAccount> accounts;

    int choice, accNo, index;

    do
    {
        cout << "\n====================================";
        cout << "\n      ANANTAX BANK MANAGEMENT";
        cout << "\n====================================";

        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. Display Account";
        cout << "\n6. Update Details";
        cout << "\n7. Delete Account";
        cout << "\n8. Transaction History";
        cout << "\n9. Save Records";
        cout << "\n0. Exit";

        cout << "\n\nEnter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
            {
                BankAccount acc;
                acc.createAccount();
                accounts.push_back(acc);
                break;
            }

            case 2:
            {
                cout << "Enter Account Number: ";
                cin >> accNo;

                index = searchAccount(accounts, accNo);

                if(index != -1)
                    accounts[index].deposit();
                else
                    cout << "Account Not Found.\n";

                break;
            }

            case 3:
            {
                cout << "Enter Account Number: ";
                cin >> accNo;

                index = searchAccount(accounts, accNo);

                if(index != -1)
                    accounts[index].withdraw();
                else
                    cout << "Account Not Found.\n";

                break;
            }

            case 4:
            {
                cout << "Enter Account Number: ";
                cin >> accNo;

                index = searchAccount(accounts, accNo);

                if(index != -1)
                    accounts[index].checkBalance();
                else
                    cout << "Account Not Found.\n";

                break;
            }

            case 5:
            {
                cout << "Enter Account Number: ";
                cin >> accNo;

                index = searchAccount(accounts, accNo);

                if(index != -1)
                    accounts[index].display();
                else
                    cout << "Account Not Found.\n";

                break;
            }

            case 6:
            {
                cout << "Enter Account Number: ";
                cin >> accNo;

                index = searchAccount(accounts, accNo);

                if(index != -1)
                    accounts[index].updateDetails();
                else
                    cout << "Account Not Found.\n";

                break;
            }

            case 7:
            {
                cout << "Enter Account Number: ";
                cin >> accNo;

                index = searchAccount(accounts, accNo);

                if(index != -1)
                {
                    accounts.erase(accounts.begin() + index);
                    cout << "Account Deleted Successfully.\n";
                }
                else
                {
                    cout << "Account Not Found.\n";
                }

                break;
            }

            case 8:
            {
                cout << "Enter Account Number: ";
                cin >> accNo;

                index = searchAccount(accounts, accNo);

                if(index != -1)
                    accounts[index].showHistory();
                else
                    cout << "Account Not Found.\n";

                break;
            }

            case 9:
            {
                ofstream file("accounts.txt");

                for(auto &acc : accounts)
                {
                    acc.saveToFile(file);
                }

                file.close();

                cout << "Records Saved Successfully.\n";
                break;
            }

            case 0:
                cout << "Thank You For Using Anantax Bank.\n";
                break;

            default:
                cout << "Invalid Choice.\n";
        }

    } while(choice != 0);

    return 0;
}