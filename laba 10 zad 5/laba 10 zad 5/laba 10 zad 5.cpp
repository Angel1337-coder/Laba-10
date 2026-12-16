#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <stdexcept>

int readIntInRange(int lo, int hi) {
    int x;
    while (true) {
        std::cin >> x;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Введите число: ";
            continue;
        }
        if (x >= lo && x <= hi) return x;
        std::cout << "Введите число от " << lo << " до " << hi << ": ";
    }
}

class Account {
protected:
    std::string owner;
    double balance;
public:
    Account(const std::string& o, double b = 0.0) : owner(o), balance(b) {}
    virtual void describe() const {
        std::cout << "Счёт: " << owner << ", баланс: " << balance << std::endl;
    }
    virtual void deposit(double amount) {
        if (amount <= 0) throw std::invalid_argument("Сумма должна быть положительной");
        balance += amount;
    }
    virtual void withdraw(double amount) {
        if (amount <= 0) throw std::invalid_argument("Сумма должна быть положительной");
        if (amount > balance) throw std::runtime_error("Недостаточно средств");
        balance -= amount;
    }
    double getBalance() const { return balance; }
    virtual ~Account() { std::cout << "Account удалён" << std::endl; }
};

class CreditAccount : public Account {
    double limit;
public:
    CreditAccount(const std::string& o, double b, double lim)
        : Account(o, b), limit(lim) {
    }

    void describe() const override {
        std::cout << "Кредитный счёт: " << owner
            << ", баланс: " << balance
            << ", лимит: " << limit << std::endl;
    }

    void withdraw(double amount) override {
        if (amount <= 0) throw std::invalid_argument("Сумма должна быть положительной");
        if (balance - amount < -limit)
            throw std::runtime_error("Превышен кредитный лимит");
        balance -= amount;
    }

    ~CreditAccount() override { std::cout << "CreditAccount удалён" << std::endl; }
};

class SavingsAccount : public Account {
    double rate;
public:
    SavingsAccount(const std::string& o, double b, double r)
        : Account(o, b), rate(r) {
    }

    void describe() const override {
        std::cout << "Накопительный счёт: " << owner
            << ", баланс: " << balance
            << ", ставка: " << rate << "%" << std::endl;
    }

    void withdraw(double amount) override {
        if (amount <= 0) throw std::invalid_argument("Сумма должна быть положительной");
        if (amount > balance) throw std::runtime_error("Недостаточно средств");
        balance -= amount;
    }

    void addInterest() { balance += balance * rate / 100.0; }

    ~SavingsAccount() override { std::cout << "SavingsAccount удалён" << std::endl; }
};

int main() {
    std::vector<std::unique_ptr<Account>> bank;

    int cmd;
    do {
        std::cout << "\n1 - открыть счёт\n2 - список счетов\n3 - пополнить\n4 - снять\n0 - выход\n> ";
        cmd = readIntInRange(0, 4);

        if (cmd == 1) {
            std::cout << "Вид счёта (1 - обычный, 2 - кредитный, 3 - накопительный): ";
            int kind = readIntInRange(1, 3);
            std::string owner;
            std::cout << "Владелец: ";
            std::cin >> owner;

            if (kind == 1) {
                bank.push_back(std::make_unique<Account>(owner, 0.0));
            }
            else if (kind == 2) {
                bank.push_back(std::make_unique<CreditAccount>(owner, 0.0, 5000.0));
            }
            else {
                bank.push_back(std::make_unique<SavingsAccount>(owner, 0.0, 5.0));
            }
            std::cout << "Счёт открыт. Номер: " << bank.size() << std::endl;
        }
        else if (cmd == 2) {
            if (bank.empty()) { std::cout << "Счетов нет.\n"; continue; }
            for (size_t i = 0; i < bank.size(); ++i) {
                std::cout << "#" << (i + 1) << " ";
                bank[i]->describe();
            }
        }
        else if (cmd == 3 || cmd == 4) {
            if (bank.empty()) { std::cout << "Счетов нет.\n"; continue; }
            std::cout << "Номер счёта (1.." << bank.size() << "): ";
            int n = readIntInRange(1, (int)bank.size());
            std::cout << "Сумма: ";
            double sum;
            std::cin >> sum;
            try {
                if (cmd == 3) bank[n - 1]->deposit(sum);
                else          bank[n - 1]->withdraw(sum);
                std::cout << "Операция выполнена. Баланс: " << bank[n - 1]->getBalance() << std::endl;
            }
            catch (const std::exception& e) {
                std::cout << "Ошибка: " << e.what() << std::endl;
            }
        }
    } while (cmd != 0);

    return 0;
}