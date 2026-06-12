#include <vector>
#include <random>
#include "Observer.h"
#include "ConcreteEntities.h"

int main() {

    system("chcp 65001 > nul");
    setlocale(LC_ALL, ".UTF8");

    auto stats = std::make_shared<StatisticsManager>();
    std::vector<std::unique_ptr<Entity>> entities;

    const int N = 10;
    const int totalObjects = N * 10000;
    const int totalEvents = N * 30000;

    std::cout << "Генерацiя " << totalObjects << " об'єктiв... Будь ласка, зачекайте.\n";

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> typeDist(0, 2);
    std::uniform_real_distribution<> capDist(1000.0, 200000.0);

    for (int i = 0; i < totalObjects; ++i) {
        int type = typeDist(gen);
        double initialCapital = capDist(gen);

        if (type == 0) entities.push_back(std::make_unique<Client>(initialCapital, stats));
        else if (type == 1) entities.push_back(std::make_unique<Investor>(initialCapital, stats));
        else entities.push_back(std::make_unique<Broker>(initialCapital, stats));
    }

    std::cout << "Запуск " << totalEvents << " випадкових подiй взаємодiї...\n";

    std::uniform_int_distribution<> indexDist(0, totalObjects - 1);

    for (int i = 0; i < totalEvents; ++i) {
        int idx1 = indexDist(gen);
        int idx2 = indexDist(gen);

        if (idx1 == idx2) continue;

        entities[idx1]->accept(*entities[idx2]);
    }

    stats->printReport();

    return 0;
}