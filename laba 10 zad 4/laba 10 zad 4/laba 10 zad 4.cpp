#include <iostream>
#include <vector>
#include <memory>
#include <string>

class Animal {
public:
    virtual void speak() = 0;
    virtual ~Animal() { std::cout << "Animal удалён" << std::endl; }
};

class Dog : public Animal {
public:
    std::string name;
    Dog(const std::string& n) : name(n) {}
    void speak() override { std::cout << name << ": Гав!" << std::endl; }
    ~Dog() override { std::cout << "Dog удалён" << std::endl; }
};

class Cat : public Animal {
public:
    std::string name;
    Cat(const std::string& n) : name(n) {}
    void speak() override { std::cout << name << ": Мяу!" << std::endl; }
    ~Cat() override { std::cout << "Cat удалён" << std::endl; }
};

int main() {
    std::vector<std::unique_ptr<Animal>> zoo;

    zoo.push_back(std::make_unique<Dog>("Рекс"));
    zoo.push_back(std::make_unique<Cat>("Мурка"));
    zoo.push_back(std::make_unique<Dog>("Барс"));
    zoo.push_back(std::make_unique<Cat>("Луна"));

    for (const auto& a : zoo)
        a->speak();

    int cmd;
    do {
        std::cout << "1 - собака, 2 - кошка, 3 - все голоса, 0 - выход: ";
        std::cin >> cmd;

        if (cmd == 1 || cmd == 2) {
            std::string name;
            std::cout << "Кличка: ";
            std::cin >> name;
            if (cmd == 1) zoo.push_back(std::make_unique<Dog>(name));
            else          zoo.push_back(std::make_unique<Cat>(name));
        }
        else if (cmd == 3) {
            for (const auto& a : zoo)
                a->speak();
        }
    } while (cmd != 0);

    return 0;
}