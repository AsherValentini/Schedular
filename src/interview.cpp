#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <optional>
#include <cassert>

// ------------------- ENUMS, STRUCTS, ALIEN JUNK -------------------
enum class ModuleType {
    CORE,
    WEAPON,
    SHIELD,
    ENGINE,
    FLARE // Does nothing, for chaos
};

std::ostream& operator<<(std::ostream& os, const ModuleType& mt) {
    switch(mt) {
        case ModuleType::CORE: os << "CORE"; break;
        case ModuleType::WEAPON: os << "WEAPON"; break;
        case ModuleType::SHIELD: os << "SHIELD"; break;
        case ModuleType::ENGINE: os << "ENGINE"; break;
        case ModuleType::FLARE: os << "FLARE"; break;
    }
    return os;
}

struct Blueprint {
    int id;
    std::string name;
    ModuleType type;

    friend std::ostream& operator<<(std::ostream& os, const Blueprint& b) {
        return os << "[" << b.id << " " << b.name << " " << b.type << "]";
    }

    bool operator==(const Blueprint& other) const {
        return id == other.id;
    }

    struct Hash {
        std::size_t operator()(const Blueprint& b) const {
            return std::hash<int>()(b.id);
        }
    };
};

// ------------------- INTERFACE TO IMPLEMENT -------------------
struct ShipAssemblyPlanner {
    ShipAssemblyPlanner(const std::vector<Blueprint>& modules,
                        const std::vector<std::pair<Blueprint, Blueprint>>& dependencies);

    // Return build order if possible, else empty vector
    std::vector<Blueprint> planBuild();
};

// ------------------- TEST CASES -------------------
int main() {
    Blueprint core{0, "Zentrix-Core", ModuleType::CORE};
    Blueprint engine{1, "HyperDrive-X", ModuleType::ENGINE};
    Blueprint shield{2, "Phase-Shield", ModuleType::SHIELD};
    Blueprint weapon{3, "Plasma-Burst", ModuleType::WEAPON};
    Blueprint flare{4, "Pink-Flare", ModuleType::FLARE};

    {
        std::cout << "\n--- TEST 1: Simple DAG ---\n";
        std::vector<Blueprint> modules = {core, engine, shield, weapon};
        std::vector<std::pair<Blueprint, Blueprint>> deps = {
            {engine, core},
            {shield, core},
            {weapon, engine},
            {weapon, shield}
        };

        ShipAssemblyPlanner planner(modules, deps);
        auto order = planner.planBuild();
        for (const auto& b : order) std::cout << b << "\n";
        assert(order.size() == 4);
    }

    {
        std::cout << "\n--- TEST 2: Cyclic Interference ---\n";
        std::vector<Blueprint> modules = {core, engine};
        std::vector<std::pair<Blueprint, Blueprint>> deps = {
            {core, engine},
            {engine, core}
        };

        ShipAssemblyPlanner planner(modules, deps);
        auto order = planner.planBuild();
        std::cout << "Build possible? " << (order.empty() ? "NO" : "YES") << "\n";
        assert(order.empty());
    }

    {
        std::cout << "\n--- TEST 3: Red Herring Flares ---\n";
        std::vector<Blueprint> modules = {core, engine, shield, flare};
        std::vector<std::pair<Blueprint, Blueprint>> deps = {
            {engine, core},
            {shield, engine}
            // Note: flare has no deps and is decorative
        };

        ShipAssemblyPlanner planner(modules, deps);
        auto order = planner.planBuild();
        for (const auto& b : order) std::cout << b << "\n";
        assert(order.size() == 4);
    }

    {
        std::cout << "\n--- TEST 4: Isolated Module ---\n";
        Blueprint solo{5, "Lonely-Flare", ModuleType::FLARE};
        std::vector<Blueprint> modules = {solo};
        std::vector<std::pair<Blueprint, Blueprint>> deps = {
            // No deps
        };
        ShipAssemblyPlanner planner(modules, deps);
        auto order = planner.planBuild();
        assert(order.size() == 1);
        std::cout << "Single module: " << order.front() << "\n";
    }

    std::cout << "\n ALL TESTS COMPLETE.\n";
}

