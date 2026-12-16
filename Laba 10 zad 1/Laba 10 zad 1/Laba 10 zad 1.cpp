#include <iostream>

int main() {
    double price = 99.5;
    double* p = &price;

    std::cout << "Адрес: " << p << std::endl;
    std::cout << "Значение через указатель: " << *p << std::endl;

    *p = 150.0;
    std::cout << "price после изменения: " << price << std::endl;

    return 0;
}