#pragma once
#include <string>
#include <iostream>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void onEvent(const std::string& eventType, const std::string& details) = 0;
};

class StatisticsManager : public Observer {
private:
    long long totalInteractions = 0;
    long long stateChanges = 0;
    long long successfulDeals = 0;
    long long bankruptcies = 0;

public:
    void onEvent(const std::string& eventType, const std::string& details) override {
        totalInteractions++;
        if (eventType == "STATE_CHANGE") stateChanges++;
        if (eventType == "DEAL_SUCCESS") successfulDeals++;
        if (eventType == "BANKRUPTCY") bankruptcies++;
    }

    void printReport() const {
        std::cout << "=========================================\n";
        std::cout << "       ЗВIТ СИМУЛЯЦIЇ ФIНАНСОВОГО РИНКУ   \n";
        std::cout << "=========================================\n";
        std::cout << " Загальна кiлькiсть взаємодiй: " << totalInteractions << "\n";
        std::cout << " Змiн станiв агентiв:         " << stateChanges << "\n";
        std::cout << " Успiшно укладених угод:      " << successfulDeals << "\n";
        std::cout << " Кiлькiсть банкрутств:         " << bankruptcies << "\n";
        std::cout << "=========================================\n";
    }
};