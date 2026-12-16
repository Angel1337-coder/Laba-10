#include <iostream>
#include <vector>
#include <string>

struct Student {
    std::string name;
    int age;
    std::string city;
};

void birthday(Student* s) {
    if (s == nullptr)
        return;
    s->age++;
}

Student* findByName(std::vector<Student>& list, const std::string& name) {
    for (auto& st : list) {
        if (st.name == name)
            return &st;
    }
    return nullptr;
}

int main() {
    Student ivan = { "Иван", 20, "Омск" };
    birthday(&ivan);
    birthday(nullptr);
    std::cout << ivan.age << std::endl;

    std::vector<Student> list = {
        { "Иван", 20, "Омск" },
        { "Анна", 19, "Томск" }
    };

    Student* found = findByName(list, "Анна");
    if (found != nullptr) {
        found->age++;
        std::cout << "Найдена: " << found->name << ", возраст " << found->age << std::endl;
    }

    Student* missing = findByName(list, "Пётр");
    if (missing == nullptr)
        std::cout << "Пётр не найден" << std::endl;

    return 0;
}