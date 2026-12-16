#include <cstdint>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

std::int64_t codeUsage(const std::string& usage) {
    static const std::map<std::string, std::int64_t> table = {
        {"SELECT", 0},
        {"GRAB", 1},
        {"MENU", 2},
        {"MOVE", 3},
        {"AIM_POSE", 4},
        {"GRIP_POSE", 5},
        {"HAPTIC", 6},
        {"SELECT_LEFT", 7},
        {"GRAB_LEFT", 8},
        {"AIM_POSE_LEFT", 9},
        {"GRIP_POSE_LEFT", 10},
        {"HAPTIC_LEFT", 11},
        {"MOVE_RIGHT", 12}
    };

    const auto it = table.find(usage);
    if (it != table.end()) {
        return it->second;
    }
    return -1;
}

int main() {
    std::int64_t n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::vector<std::string> actions;
    std::set<std::string> nomsDejaVus;
    std::int64_t nomsEnDouble = 0;

    bool estAttache = false;
    std::uint64_t kAttachees = 0;

    for (std::int64_t i = 0; i < n; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "cree") {
            std::string nom;
            std::string type;
            std::string usage;
            std::cin >> nom >> type >> usage;

            if (nomsDejaVus.find(nom) != nomsDejaVus.end()) {
                ++nomsEnDouble;
            } else {
                nomsDejaVus.insert(nom);
            }

            actions.push_back(nom);
            const std::uint64_t handle = static_cast<std::uint64_t>(actions.size());
            const std::int64_t u = codeUsage(usage);

            std::cout << "ACTION " << handle
                      << ' ' << nom
                      << ' ' << type
                      << ' ' << u << '\n';
        } else if (ordre == "attache") {
            if (!estAttache) {
                estAttache = true;
                kAttachees = static_cast<std::uint64_t>(actions.size());
                std::cout << "ATTACHE " << kAttachees << '\n';
            } else {
                std::cout << "ATTACHE REFUSE\n";
            }
        } else if (ordre == "lit") {
            std::uint64_t h = 0;
            std::cin >> h;

            const std::uint64_t totalActions = static_cast<std::uint64_t>(actions.size());
            if (h == 0 || h > totalActions) {
                std::cout << "LIT " << h << " INVALIDE\n";
            } else if (!estAttache || h > kAttachees) {
                std::cout << "LIT " << h << " INCONNUE\n";
            } else {
                const std::size_t idx = static_cast<std::size_t>(h - 1);
                std::cout << "LIT " << h << ' ' << actions[idx] << '\n';
            }
        }
    }

    std::cout << "ACTIONS " << actions.size() << '\n';
    std::cout << "ATTACHEES " << kAttachees << '\n';
    std::cout << "NOMS EN DOUBLE " << nomsEnDouble << '\n';

    return 0;
}
