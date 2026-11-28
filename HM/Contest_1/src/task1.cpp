#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Person {
public:
    std::string name;
    int age = 0;

    Person() : name{""}, age{0} {}
    Person(std::string name, int age): name{std::move(name)}, age{age} {}
};

void counting_sort(std::vector<Person>& persons) {
    std::size_t RANGE = 121;

    std::vector<std::size_t> counts(RANGE, 0);
    for (auto& p : persons)
        ++counts[p.age];

    std::vector<std::size_t> pos(RANGE, 0);
    for (std::size_t i = 1; i < RANGE; ++i)
        pos[i] = pos[i - 1] + counts[i - 1];

    std::vector<Person> out(persons.size());
    for (auto& p : persons)
        out[pos[p.age]++] = std::move(p);

    persons = std::move(out);
}

int main() {
    int n{0};
    std::cin >> n;

    std::vector<Person> persons(n);
    for (int i = 0; i < n; ++i) {
        std::string name;
        int age;
        std::cin >> name >> age;
        persons[i] = Person(name, age);
    }
    counting_sort(persons);
    for (auto& p : persons)
        std::cout << p.name << ' ' << p.age << '\n';

    return 0;
}