#include <iostream>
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
    Animal* a = new Dog("Рекс");
    a->speak();
    delete a;
    a = nullptr;

    int choice;
    std::cout << "1 - собака, 2 - кошка: ";
    std::cin >> choice;
    std::string name;
    std::cout << "Кличка: ";
    std::cin >> name;

    Animal* pet = nullptr;
    if (choice == 1) pet = new Dog(name);
    else             pet = new Cat(name);

    pet->speak();
    delete pet;
    pet = nullptr;

    return 0;
}