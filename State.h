#pragma once
#include <string>

class EntityState {
public:
    virtual ~EntityState() = default;
    virtual std::string getName() const = 0;
    virtual double processRisk(double currentRisk) = 0;
};

class CautiousState : public EntityState {
public:
    std::string getName() const override { return "Cautious (Обережний)"; }
    double processRisk(double currentRisk) override { return currentRisk * 0.8; }
};

class AggressiveState : public EntityState {
public:
    std::string getName() const override { return "Aggressive (Агресивний)"; }
    double processRisk(double currentRisk) override { return currentRisk * 1.4; }
};

class BankruptState : public EntityState {
public:
    std::string getName() const override { return "Bankrupt (Банкрут)"; }
    double processRisk(double currentRisk) override { return 0.0; }
};