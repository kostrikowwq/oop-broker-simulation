#pragma once
#include <memory>
#include "Observer.h"
#include "State.h"

class Client;
class Investor;
class Broker;

class Entity {
protected:
    double capital;
    double riskTolerance;
    std::unique_ptr<EntityState> currentState;
    std::shared_ptr<Observer> observer;

public:
    Entity(double startCapital, double startRisk, std::unique_ptr<EntityState> initialState, std::shared_ptr<Observer> obs)
        : capital(startCapital), riskTolerance(startRisk), currentState(std::move(initialState)), observer(obs) {
    }

    virtual ~Entity() = default;

    double getCapital() const { return capital; }
    void setCapital(double val) { capital = val; }
    std::string getStateName() const { return currentState->getName(); }

    void changeState(std::unique_ptr<EntityState> newState) {
        if (observer) {
            observer->onEvent("STATE_CHANGE", "Changed to " + newState->getName());
        }
        currentState = std::move(newState);
    }

    virtual void accept(Entity& visitor) = 0;
    virtual void visit(Client& c) = 0;
    virtual void visit(Investor& i) = 0;
    virtual void visit(Broker& b) = 0;
};