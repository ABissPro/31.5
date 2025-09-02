#include <iostream>
#include <string>

class Toy {
private:
    std::string name;
public:
    Toy(const std::string& name) : name(name) {}
    std::string getName() const {
        return name;
    }
    ~Toy() {
        std::cout << "Toy " << name << " was dropped" << std::endl;
    }
};

class shared_ptr_toy {
private:
    Toy* toy;
    int* count;

    void release() {
        if (count) {
            (*count)--;
            if (*count == 0) {
                delete toy;
                delete count;
            }
        }
        toy = nullptr;
        count = nullptr;
    }

public:
    shared_ptr_toy() : toy(nullptr), count(nullptr) {}

    shared_ptr_toy(const std::string& name) {
        toy = new Toy(name);
        count = new int(1);
    }

    shared_ptr_toy(const shared_ptr_toy& other) {
        toy = other.toy;
        count = other.count;
        if (count) {
            (*count)++;
        }
    }

    ~shared_ptr_toy() {
        release();
    }

    shared_ptr_toy& operator=(const shared_ptr_toy& other) {
        if (this != &other) {
            release();
            toy = other.toy;
            count = other.count;
            if (count) {
                (*count)++;
            }
        }
        return *this;
    }

    void reset() {
        release();
    }

    Toy* get() const {
        return toy;
    }

    int use_count() const {
        return count ? *count : 0;
    }

    std::string getToyName() const {
        return toy ? toy->getName() : "Nothing";
    }
};

shared_ptr_toy make_shared_toy(const std::string& name) {
    return shared_ptr_toy(name);
}

int main() {
    shared_ptr_toy toy_01 = make_shared_toy("ball");
    shared_ptr_toy toy_02(toy_01);
    shared_ptr_toy toy_03("duck");
    std::cout << "=================================================" << std::endl;
    std::cout << toy_01.getToyName() << " links:" << toy_01.use_count() << "  "
        << toy_02.getToyName() << " links:" << toy_02.use_count() << "  "
        << toy_03.getToyName() << " links:" << toy_03.use_count() << std::endl;
    std::cout << "=================================================" << std::endl;
    toy_02 = toy_03;
    std::cout << toy_01.getToyName() << " links:" << toy_01.use_count() << "  "
        << toy_02.getToyName() << " links:" << toy_02.use_count() << "  "
        << toy_03.getToyName() << " links:" << toy_03.use_count() << std::endl;
    std::cout << "=================================================" << std::endl;
    toy_01.reset();
    std::cout << toy_01.getToyName() << " links:" << toy_01.use_count() << "  "
        << toy_02.getToyName() << " links:" << toy_02.use_count() << "  "
        << toy_03.getToyName() << " links:" << toy_03.use_count() << std::endl;
    std::cout << "=================================================" << std::endl;
    return 0;
}