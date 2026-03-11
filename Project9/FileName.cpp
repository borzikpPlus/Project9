#include <iostream>
#include <string>

class Transport {
public:
    virtual void deliver() const = 0;
    virtual ~Transport() {}
};

class Truck : public Transport {
public:
    void deliver() const {
        std::cout << "Доставка грузовиком по дороге\n";
    }
};

class Ship : public Transport {
public:
    void deliver() const {
        std::cout << "Доставка кораблём по морю\n";
    }
};

class LogisticsApp {
public:
    virtual Transport* createTransport() const = 0;

    void planDelivery() const {
        Transport* transport = createTransport();
        std::cout << "LogisticsApp: планирую доставку...\n";
        transport->deliver();
        delete transport;
    }

    virtual ~LogisticsApp() {}
};

class RoadLogistics : public LogisticsApp {
public:
    Transport* createTransport() const {
        return new Truck();
    }
};

class SeaLogistics : public LogisticsApp {
public:
    Transport* createTransport() const {
        return new Ship();
    }
};

void clientCode(const LogisticsApp& app) {
    app.planDelivery();
}

int main() {
    std::cout << "=== RoadLogistics ===\n";
    RoadLogistics road;
    clientCode(road);

    std::cout << "\n=== SeaLogistics ===\n";
    SeaLogistics sea;
    clientCode(sea);

    return 0;
}