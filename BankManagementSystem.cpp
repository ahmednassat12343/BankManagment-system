#include <bits/stdc++.h>
using namespace std;
class BankAccount
{
private:
    long long accountNumber;
    string ownerName;

protected:
    double balance;

public:
    BankAccount(long long acc, string ow, double b) : accountNumber(acc), ownerName(ow), balance(b) {}
    string getOwnerName()
    {
        return ownerName;
    }
    long long getAccountNumber()
    {
        return accountNumber;
    }
    double getBalance()
    {
        return balance;
    }
    virtual bool withdraw(double amount)
    {
        if (amount > 0 && amount <= balance)
        {
            balance -= amount;
            return true;
        }
        return false;
    }
    bool deposit(double amount)
    {
        if (amount > 0)
        {
            balance += amount;
            return true;
        }
        return false;
    }
    virtual void displayInfo()
    {
        cout << "Name: " << getOwnerName() << endl
             << "number of your account: " << getAccountNumber() << endl
             << "balance: " << getBalance() << endl;
    }
    bool operator==(const BankAccount &other) const
    {
        return accountNumber == other.accountNumber;
    }
    void operator+=(double amount)
    {
        deposit(amount);
    }
    void operator-=(double amount)
    {
        withdraw(amount);
    }
    friend ostream &operator<<(ostream &out, const BankAccount &account);
    virtual ~BankAccount() = default;
};
ostream &operator<<(ostream &out, const BankAccount &account)
{
    out << "Account Number: "
        << account.accountNumber << endl;

    out << "Owner: "
        << account.ownerName << endl;

    out << "Balance: "
        << account.balance << endl;

    return out;
}

// Stack: stores successful transactions (Linked List implementation)
class Stack
{
private:
    struct Node
    {
        string data;
        Node *next;
    };

    Node *top;

public:
    Stack()
    {
        top = nullptr;
    }

    void push(string transaction)
    {
        Node *newNode = new Node;
        newNode->data = transaction;
        newNode->next = top;
        top = newNode;
    }

    void displayLatest()
    {
        if (top == nullptr)
        {
            cout << "No transactions yet." << endl;
            return;
        }

        cout << "Last Transaction: " << top->data << endl;
    }

    ~Stack()
    {
        while (top != nullptr)
        {
            Node *temp = top;
            top = top->next;
            delete temp;
        }
    }
};

// Queue: keeps customers waiting for service (Linked List implementation)
class Queue
{
private:
    struct Node
    {
        long long data;
        Node *next;
    };

    Node *front;
    Node *rear;

public:
    Queue()
    {
        front = nullptr;
        rear = nullptr;
    }

    void enqueue(long long accountNumber)
    {
        Node *newNode = new Node;
        newNode->data = accountNumber;
        newNode->next = nullptr;

        if (rear == nullptr)
        {
            front = newNode;
            rear = newNode;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
    }

    void serveNext()
    {
        if (front == nullptr)
        {
            cout << "No customers are waiting." << endl;
            return;
        }

        Node *temp = front;
        cout << "Now serving account number: " << front->data << endl;

        front = front->next;

        if (front == nullptr)
        {
            rear = nullptr;
        }

        delete temp;
    }

    ~Queue()
    {
        while (front != nullptr)
        {
            Node *temp = front;
            front = front->next;
            delete temp;
        }

        rear = nullptr;
    }
};

// Linked List: stores the bank accounts instead of vector
class LinkedList
{
private:
    struct Node
    {
        BankAccount account;
        Node *next;

        Node(long long number, string name, double balance)
            : account(number, name, balance), next(nullptr) {}
    };

    Node *head;

public:
    LinkedList()
    {
        head = nullptr;
    }

    void insert(long long number, string name, double balance)
    {
        Node *newNode = new Node(number, name, balance);

        if (head == nullptr)
        {
            head = newNode;
            return;
        }

        Node *temp = head;
        while (temp->next != nullptr)
        {
            temp = temp->next;
        }

        temp->next = newNode;
    }

    BankAccount *find(long long number)
    {
        Node *temp = head;

        while (temp != nullptr)
        {
            if (temp->account.getAccountNumber() == number)
            {
                return &temp->account;
            }

            temp = temp->next;
        }

        return nullptr;
    }

    void display()
    {
        if (head == nullptr)
        {
            cout << "No accounts available." << endl;
            return;
        }

        Node *temp = head;
        while (temp != nullptr)
        {
            temp->account.displayInfo();
            cout << "-------------------" << endl;
            temp = temp->next;
        }
    }

    bool remove(long long number)
    {
        if (head == nullptr)
            return false;

        if (head->account.getAccountNumber() == number)
        {
            Node *temp = head;
            head = head->next;
            delete temp;
            return true;
        }

        Node *temp = head;
        while (temp->next != nullptr)
        {
            if (temp->next->account.getAccountNumber() == number)
            {
                Node *deletedNode = temp->next;
                temp->next = deletedNode->next;
                delete deletedNode;
                return true;
            }

            temp = temp->next;
        }

        return false;
    }

    ~LinkedList()
    {
        Node *temp;

        while (head != nullptr)
        {
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};

class Bank
{
private:
    LinkedList accounts;
    Stack transactions;
    Queue waitingCustomers;

public:
    void addAccount(long long accountNumber, string ownerName, double balance)
    {
        accounts.insert(accountNumber, ownerName, balance);
        waitingCustomers.enqueue(accountNumber);
    }

    void displayAccounts()
    {
        accounts.display();
    }

    BankAccount *findAccount(long long accountNumber)
    {
        return accounts.find(accountNumber);
    }

    bool deposit(long long accountNumber, double amount)
    {
        BankAccount *account = findAccount(accountNumber);
        if (account != nullptr && account->deposit(amount))
        {
            transactions.push("Deposit: Account " + to_string(accountNumber) +
                              ", Amount: " + to_string(amount));
            return true;
        }
        return false;
    }
    bool withdraw(long long accountNumber, double amount)
    {
        BankAccount *account = findAccount(accountNumber);
        if (account != nullptr && account->withdraw(amount))
        {
            transactions.push("Withdraw: Account " + to_string(accountNumber) +
                              ", Amount: " + to_string(amount));
            return true;
        }
        return false;
    }
    bool transfer(long long formAccount, long long toAccount, double amount)
    {
        BankAccount *sender = findAccount(formAccount);
        BankAccount *receiver = findAccount(toAccount);
        if (sender == nullptr || receiver == nullptr)
            return false;
        else if (formAccount == toAccount)
            return false;
        else if (sender->withdraw(amount) == false)
            return false;
        receiver->deposit(amount);

        transactions.push("Transfer: From " + to_string(formAccount) +
                          " To " + to_string(toAccount) +
                          ", Amount: " + to_string(amount));
        return true;
    }

    void displayLatestTransaction()
    {
        transactions.displayLatest();
    }

    void serveNextCustomer()
    {
        waitingCustomers.serveNext();
    }

    bool deleteAccount(long long accountNumber)
    {
        return accounts.remove(accountNumber);
    }
};
class SavingsAccount : public BankAccount
{
private:
    double interestRate;

public:
    SavingsAccount(long long accountNumber, string ownerName, double balance, double interestRate) : BankAccount(accountNumber, ownerName, balance), interestRate(interestRate) {}
    double calculateInterest()
    {
        return getBalance() * interestRate;
    }
    void displayInfo() override
    {
        cout << "AccountNumber: " << getAccountNumber() << endl
             << "Owner: " << getOwnerName() << endl
             << "Balance: " << getBalance() << endl
             << "AccountType: Savings" << endl
             << "interestRate: " << interestRate * 100 << "%" << endl;
    }
};
class CurrentAccount : public BankAccount
{
private:
    double overdraftLimit;

public:
    CurrentAccount(long long accountNumber, string ownerName, double balance, double overdraftLimit) : BankAccount(accountNumber, ownerName, balance), overdraftLimit(overdraftLimit) {}
    bool withdraw(double amount) override
    {
        if (amount <= 0)
            return false;
        if (amount <= getBalance() + overdraftLimit)
        {
            balance -= amount;
            return true;
        }
        return false;
    }
    void displayInfo() override
    {
        cout << "AccountNumber: " << getAccountNumber() << endl
             << "Owner: " << getOwnerName() << endl
             << "Balance: " << getBalance() << endl
             << "AccountType: Current" << endl
             << "overdraftLimit: " << overdraftLimit << endl;
    }
};
int main()
{
    Bank bank;
    int options = 0;

    do
    {
        cout << "===== BANK SYSTEM =====" << endl
             << endl
             << "1. Add Account" << endl
             << "2. Delete Account" << endl
             << "3. Deposit" << endl
             << "4. Withdraw" << endl
             << "5. Find Account" << endl
             << "6. Display All Accounts" << endl
             << "7. latest transaction" << endl
             << "8.serve next customer" << endl
             << "9.Exit" << endl
             << endl
             << "Choose: ";
        cin >> options;

        switch (options)
        {
        case 1:
        {
            int accountNumber;
            string Owner;
            double balance;
            cout << endl
                 << "Enter your account number: ";
            cin >> accountNumber;
            cout << endl
                 << "Enter your name: ";
            cin >> Owner;
            cout << endl
                 << "Enter your balance: ";
            cin >> balance;
            bank.addAccount(accountNumber, Owner, balance);
            cout << endl
                 << "Account Added" << endl;
            break;
        }
        case 2:
        {
            char isDeleted;
            cout << "Are your sure to delete your account : y or n" << endl;
            cin >> isDeleted;
            if (isDeleted == 'y')
            {
                int accountNumber = 0;
                cout << "Enter the account number:" << endl;
                cin >> accountNumber;
                if (bank.deleteAccount(accountNumber))
                {
                    cout << "deletion successful!" << endl;
                }
                else
                {
                    cout << "deletion failed." << endl;
                }
                break;
            }
            else
            {
                cout << "the operation is cancelled" << endl;
                break;
            }
        }
        case 3:
        {
            int accountNumber = 0;
            cout << "Enter the account number:" << endl;
            cin >> accountNumber;
            int amount = 0;
            cout << "what amount do you need to put on your balance: ";
            cin >> amount;
            if (bank.deposit(accountNumber, amount))
            {
                cout << "Deposit successful!" << endl;
            }
            else
            {
                cout << "Deposit failed." << endl;
            }
            break;
        }
        case 4:
        {
            int accountNumber = 0;
            cout << "Enter the account number:" << endl;
            cin >> accountNumber;
            int amount = 0;
            cout << endl
                 << "Enter you amount to withdraw: ";
            cin >> amount;
            if (bank.withdraw(accountNumber, amount))
            {
                cout << "withdraw successful!" << endl;
            }
            else
            {
                cout << "withdraw failed." << endl;
            }
            break;
        }
        case 5:
        {
            int accountNumber = 0;
            cout << "Enter the account number:" << endl;
            cin >> accountNumber;
            BankAccount *account = bank.findAccount(accountNumber);

            if (account != nullptr)
            {
                cout << *account << endl;
            }
            else
            {
                cout << "Account not found." << endl;
            }
            break;
        }
        case 6:
            bank.displayAccounts();
            break;
        case 7:
            bank.displayLatestTransaction();
            break;
        case 8:
            bank.serveNextCustomer();
            break;
        case 9:
            cout << "Goodbye" << endl;
            break;
        default:
            cout << "Invalid Output" << endl;
        }
    } while (options != 9);
}
