#include <iostream>
#include <memory>
#include <string>
#include <vector>

class Toy {
public:
    Toy(const std::string& name) : name_(name) {}

    std::string getName() const {
        return name_;
    }

    ~Toy() {
        std::cout << "Toy " << name_ << " was destroyed" << std::endl;
    }

private:
    std::string name_;
};

class Dog {
public:
    Dog(const std::string& name) : name_(name) {}

    void getToy(const std::shared_ptr<Toy>& toy) {
        if (currentToy_ == toy) {
            std::cout << name_ << ": I already have this toy!" << std::endl;
            return;
        }

        if (toy.use_count() > 1) {
            std::cout << name_ << ": Another dog is playing with this toy!" << std::endl;
            return;
        }

        currentToy_ = toy;
        std::cout << name_ << ": I got the " << toy->getName() << "!" << std::endl;
    }

    void dropToy() {
        if (currentToy_) {
            std::cout << name_ << ": I dropped the " << currentToy_->getName() << "!" << std::endl;
            currentToy_.reset();
        }
        else {
            std::cout << name_ << ": I have nothing to drop!" << std::endl;
        }
    }

    std::string getName() const {
        return name_;
    }

private:
    std::string name_;
    std::shared_ptr<Toy> currentToy_;
};

int main() {
    std::vector<Dog> dogs = {
        Dog("Rex"),
        Dog("Buddy"),
        Dog("Max"),
        Dog("Charlie")
    };

    auto ball = std::make_shared<Toy>("Ball");

    std::cout << "Available commands:" << std::endl;
    std::cout << "1-4 get - dog 1-4 tries to get the Ball" << std::endl;
    std::cout << "1-4 drop - dog 1-4 tries to drop its toy" << std::endl;
    std::cout << "exit - quit the program" << std::endl;

    std::string command;
    while (true) {
        std::cout << "\nEnter command: ";
        std::getline(std::cin, command);

        if (command == "exit") {
            break;
        }

        size_t space_pos = command.find(' ');
        if (space_pos == std::string::npos) {
            std::cout << "Invalid command format! Use format like '1 get' or '2 drop'" << std::endl;
            continue;
        }

        int dog_index = std::stoi(command.substr(0, space_pos)) - 1;
        std::string action = command.substr(space_pos + 1);

        if (dog_index < 0 || dog_index >= dogs.size()) {
            std::cout << "Invalid dog number! Choose 1-4." << std::endl;
            continue;
        }

        if (action == "drop") {
            dogs[dog_index].dropToy();
        }
        else if (action == "get") {
            dogs[dog_index].getToy(ball);
        }
        else {
            std::cout << "Unknown action! Available actions: get, drop" << std::endl;
        }
    }

    return 0;
}