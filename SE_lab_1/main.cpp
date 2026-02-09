#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

// Абстрактный базовый класс
class Transport {
private:
    std::string model_;
    int maxSpeed_; // км/ч

public:
    // Конструкторы
    Transport() : model_("unknown"), maxSpeed_(0) {}
    Transport(const std::string& model, int maxSpeed) : model_(model), maxSpeed_(maxSpeed) {}
    Transport(const Transport& other) : model_(other.model_), maxSpeed_(other.maxSpeed_) {}

    // Виртуальный деструктор
    virtual ~Transport() = default;

    // Инкапсуляция: геттеры/сеттеры
    const std::string& getModel() const { return model_; }
    int getMaxSpeed() const { return maxSpeed_; }

    // Перегруженные методы (overload)
    void setMaxSpeed(int speed) { maxSpeed_ = speed; }
    void setMaxSpeed(double speed) { maxSpeed_ = static_cast<int>(speed); }

    // Виртуальные методы (абстрактность)
    virtual void move(int distanceKm) = 0;          // виртуально переопределяемый
    virtual std::string info() const = 0;           // виртуально переопределяемый

    // Виртуальный метод с базовой реализацией
    virtual void service() {
        std::cout << "Transport: базовое обслуживание" << std::endl;
    }
};

class Car : public Transport {
private:
    int seats_;

public:
    Car() : Transport(), seats_(4) {}
    Car(const std::string& model, int maxSpeed, int seats)
        : Transport(model, maxSpeed), seats_(seats) {}
    Car(const Car& other) : Transport(other), seats_(other.seats_) {}

    ~Car() override = default;

    // Переопределение виртуальных методов
    void move(int distanceKm) override {
        std::cout << "Car: проехал " << distanceKm << " км" << std::endl;
    }

    std::string info() const override {
        return "Car: model=" + getModel() + ", maxSpeed=" + std::to_string(getMaxSpeed()) +
               ", seats=" + std::to_string(seats_);
    }

    void service() override {
        std::cout << "Car: ТО двигателя и шин" << std::endl;
    }

    // Функциональные методы
    void openTrunk() { std::cout << "Car: багажник открыт" << std::endl; }
    void setSeats(int seats) { seats_ = seats; }
};

class Bike : public Transport {
private:
    bool hasBasket_;

public:
    Bike() : Transport(), hasBasket_(false) {}
    Bike(const std::string& model, int maxSpeed, bool hasBasket)
        : Transport(model, maxSpeed), hasBasket_(hasBasket) {}
    Bike(const Bike& other) : Transport(other), hasBasket_(other.hasBasket_) {}

    ~Bike() override = default;

    void move(int distanceKm) override {
        std::cout << "Bike: проехал " << distanceKm << " км" << std::endl;
    }

    std::string info() const override {
        return "Bike: model=" + getModel() + ", maxSpeed=" + std::to_string(getMaxSpeed()) +
               ", basket=" + (hasBasket_ ? "yes" : "no");
    }

    void service() override {
        std::cout << "Bike: смазка цепи и проверка тормозов" << std::endl;
    }

    // Функциональные методы
    void ringBell() { std::cout << "Bike: звонок!" << std::endl; }
    void setBasket(bool value) { hasBasket_ = value; }
};

class Bus : public Transport {
private:
    int capacity_;

public:
    Bus() : Transport(), capacity_(30) {}
    Bus(const std::string& model, int maxSpeed, int capacity)
        : Transport(model, maxSpeed), capacity_(capacity) {}
    Bus(const Bus& other) : Transport(other), capacity_(other.capacity_) {}

    ~Bus() override = default;

    void move(int distanceKm) override {
        std::cout << "Bus: перевез пассажиров на " << distanceKm << " км" << std::endl;
    }

    std::string info() const override {
        return "Bus: model=" + getModel() + ", maxSpeed=" + std::to_string(getMaxSpeed()) +
               ", capacity=" + std::to_string(capacity_);
    }

    void service() override {
        std::cout << "Bus: проверка системы безопасности" << std::endl;
    }

    // Функциональные методы
    void openDoors() { std::cout << "Bus: двери открыты" << std::endl; }
    void setCapacity(int capacity) { capacity_ = capacity; }
};

class ElectricScooter : public Transport {
private:
    int batteryPercent_;

public:
    ElectricScooter() : Transport(), batteryPercent_(100) {}
    ElectricScooter(const std::string& model, int maxSpeed, int batteryPercent)
        : Transport(model, maxSpeed), batteryPercent_(batteryPercent) {}
    ElectricScooter(const ElectricScooter& other)
        : Transport(other), batteryPercent_(other.batteryPercent_) {}

    ~ElectricScooter() override = default;

    void move(int distanceKm) override {
        std::cout << "ElectricScooter: проехал " << distanceKm << " км" << std::endl;
    }

    std::string info() const override {
        return "ElectricScooter: model=" + getModel() +
               ", maxSpeed=" + std::to_string(getMaxSpeed()) +
               ", battery=" + std::to_string(batteryPercent_) + "%";
    }

    void service() override {
        std::cout << "ElectricScooter: диагностика аккумулятора" << std::endl;
    }

    // Функциональные методы
    void charge(int percent) { batteryPercent_ = std::min(100, batteryPercent_ + percent); }
    void setBatteryPercent(int percent) { batteryPercent_ = percent; }
};

int main() {
    // Демонстрация полиморфизма: работаем через базовый тип
    std::vector<std::unique_ptr<Transport>> fleet;
    fleet.emplace_back(std::make_unique<Car>("Sedan", 180, 5));
    fleet.emplace_back(std::make_unique<Bike>("CityBike", 35, true));
    fleet.emplace_back(std::make_unique<Bus>("CityBus", 100, 50));
    fleet.emplace_back(std::make_unique<ElectricScooter>("E-Scooter", 25, 80));

    for (const auto& t : fleet) {
        std::cout << t->info() << std::endl; // виртуальный вызов
        t->move(10);                         // виртуальный вызов
        t->service();                        // виртуальный вызов
        std::cout << "---" << std::endl;
    }

    // Перегруженные методы (overload) базового класса
    Car c1;
    c1.setMaxSpeed(150);
    c1.setMaxSpeed(160.5);

    return 0;
}
