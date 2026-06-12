#pragma once
#include "Entity.h"

class Client : public Entity {
public:
    Client(double cap, std::shared_ptr<Observer> obs);
    void accept(Entity& visitor) override;
    void visit(Client& c) override;
    void visit(Investor& i) override;
    void visit(Broker& b) override;
};

class Investor : public Entity {
public:
    Investor(double cap, std::shared_ptr<Observer> obs);
    void accept(Entity& visitor) override;
    void visit(Client& c) override;
    void visit(Investor& i) override;
    void visit(Broker& b) override;
};

class Broker : public Entity {
public:
    Broker(double cap, std::shared_ptr<Observer> obs);
    void accept(Entity& visitor) override;
    void visit(Client& c) override;
    void visit(Investor& i) override;
    void visit(Broker& b) override;
};

inline Client::Client(double cap, std::shared_ptr<Observer> obs)
    : Entity(cap, 0.2, std::make_unique<CautiousState>(), obs) {
}

inline Investor::Investor(double cap, std::shared_ptr<Observer> obs)
    : Entity(cap, 0.5, std::make_unique<CautiousState>(), obs) {
}

inline Broker::Broker(double cap, std::shared_ptr<Observer> obs)
    : Entity(cap, 0.3, std::make_unique<CautiousState>(), obs) {
}

inline void Client::accept(Entity& visitor) { visitor.visit(*this); }
inline void Investor::accept(Entity& visitor) { visitor.visit(*this); }
inline void Broker::accept(Entity& visitor) { visitor.visit(*this); }

inline void Client::visit(Client& c) {}
inline void Client::visit(Investor& i) {}
inline void Client::visit(Broker& b) {
    if (this->getStateName() == "Bankrupt (Банкрут)") return;

    double fee = 200.0;
    if (this->capital >= fee) {
        this->capital -= fee;
        b.setCapital(b.getCapital() + fee);
        if (observer) observer->onEvent("DEAL_SUCCESS", "Client paid fee to Broker");
    }
    else {
        this->changeState(std::make_unique<BankruptState>());
        if (observer) observer->onEvent("BANKRUPTCY", "Client went bankrupt");
    }
}

inline void Investor::visit(Client& c) {}
inline void Investor::visit(Investor& i) {}
inline void Investor::visit(Broker& b) {
    if (this->getStateName() == "Bankrupt (Банкрут)") return;

    double investment = 5000.0;
    if (this->capital >= investment) {
        this->capital -= investment;
        b.setCapital(b.getCapital() + (investment * 0.05));

        if (this->capital > 150000 && this->getStateName() == "Cautious (Обережний)") {
            this->changeState(std::make_unique<AggressiveState>());
        }
        if (observer) observer->onEvent("DEAL_SUCCESS", "Investor made transaction via Broker");
    }
}

inline void Broker::visit(Client& c) { c.visit(*this); }
inline void Broker::visit(Investor& i) { i.visit(*this); }
inline void Broker::visit(Broker& b) {}