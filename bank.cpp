#include <iostream>
#include <string>
#include <map>
#include <limits>
#include <sstream>

struct Account {
    int id;
    std::string name;
    double balance;
};

class Bank {
public:
    bool createAccount(int id, const std::string& name, double initial) {
        if (initial < 0) return false;
        if (accounts.count(id)) return false; // already exists
        accounts[id] = Account{id, name, initial};
        return true;
    }

    bool deposit(int id, double amount) {
        if (amount <= 0) return false;
        auto it = accounts.find(id);
        if (it == accounts.end()) return false;
        it->second.balance += amount;
        return true;
    }

    bool withdraw(int id, double amount) {
        if (amount <= 0) return false;
        auto it = accounts.find(id);
        if (it == accounts.end()) return false;
        if (it->second.balance < amount) return false; // insufficient funds
        it->second.balance -= amount;
        return true;
    }

    bool getBalance(int id, double &outBalance) const {
        auto it = accounts.find(id);
        if (it == accounts.end()) return false;
        outBalance = it->second.balance;
        return true;
    }

    void listAccounts() const {
        if (accounts.empty()) {
            std::cout << "No accounts found.\n";
            return;
        }
        std::cout << "Accounts:\n";
        for (const auto &p : accounts) {
            std::cout << "  ID: " << p.second.id
                      << " | Name: " << p.second.name
                      << " | Balance: " << p.second.balance << '\n';
        }
    }

private:
    std::map<int, Account> accounts;
};

// Helpers for safe input
int readInt(const std::string &prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return 0;
        std::stringstream ss(line);
        int v;
        if (ss >> v) return v;
        std::cout << "Invalid number, try again.\n";
    }
}

double readDouble(const std::string &prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return 0.0;
        std::stringstream ss(line);
        double v;
        if (ss >> v) return v;
        std::cout << "Invalid number, try again.\n";
    }
}

std::string readString(const std::string &prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

int main() {
    Bank bank;
    while (true) {
        std::cout << "\nSimple Bank Menu:\n"
                  << "1) Create account\n"
                  << "2) Deposit\n"
                  << "3) Withdraw\n"
                  << "4) Show balance\n"
                  << "5) List accounts\n"
                  << "0) Exit\n"
                  << "Choose an option: ";
        std::string choiceLine;
        if (!std::getline(std::cin, choiceLine)) break;
        int choice = 0;
        try { choice = std::stoi(choiceLine); } catch(...) { choice = -1; }

        if (choice == 1) {
            int id = readInt("Enter account ID (number): ");
            std::string name = readString("Enter client name: ");
            double init = readDouble("Enter initial deposit (>= 0): ");
            if (bank.createAccount(id, name, init))
                std::cout << "Account created.\n";
            else
                std::cout << "Failed to create account (maybe ID exists or invalid initial amount).\n";
        } else if (choice == 2) {
            int id = readInt("Enter account ID: ");
            double amt = readDouble("Enter deposit amount: ");
            if (bank.deposit(id, amt))
                std::cout << "Deposit successful.\n";
            else
                std::cout << "Deposit failed (check ID and amount).\n";
        } else if (choice == 3) {
            int id = readInt("Enter account ID: ");
            double amt = readDouble("Enter withdrawal amount: ");
            if (bank.withdraw(id, amt))
                std::cout << "Withdrawal successful.\n";
            else
                std::cout << "Withdrawal failed (check ID, amount, or insufficient funds).\n";
        } else if (choice == 4) {
            int id = readInt("Enter account ID: ");
            double bal;
            if (bank.getBalance(id, bal))
                std::cout << "Balance: " << bal << '\n';
            else
                std::cout << "Account not found.\n";
        } else if (choice == 5) {
            bank.listAccounts();
        } else if (choice == 0) {
            std::cout << "Goodbye!\n";
            break;
        } else {
            std::cout << "Invalid choice, try again.\n";
        }
    }

    return 0;
}
