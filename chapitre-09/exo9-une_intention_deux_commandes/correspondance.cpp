#include <cstdint>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Action {
    std::string nom;
    std::string usage;
};

std::map<std::string, std::string> lireTable() {
    std::int64_t uCount = 0;
    if (!(std::cin >> uCount) || uCount < 0) {
        uCount = 0;
    }

    std::map<std::string, std::string> table;
    for (std::int64_t i = 0; i < uCount; ++i) {
        std::string usage;
        std::string commande;
        std::cin >> usage >> commande;
        table[usage] = commande;
    }
    return table;
}

std::vector<std::string> executerTable(
    std::int64_t numeroTable,
    const std::vector<Action>& actions,
    const std::map<std::string, std::string>& table
) {
    std::cout << "TABLE " << numeroTable << '\n';

    const std::size_t nbActions = actions.size();
    std::vector<bool> estActive(nbActions, false);
    std::vector<std::string> commandeLiee(nbActions);

    for (std::size_t i = 0; i < nbActions; ++i) {
        const auto it = table.find(actions[i].usage);
        if (it != table.end()) {
            estActive[i] = true;
            commandeLiee[i] = it->second;
        } else {
            std::cout << "INACTIVE " << actions[i].nom << '\n';
        }
    }

    std::int64_t tCount = 0;
    if (!(std::cin >> tCount) || tCount < 0) {
        tCount = 0;
    }

    std::vector<bool> precedentAppuyee(nbActions, false);
    std::vector<std::string> lignesImages;

    for (std::int64_t t = 1; t <= tCount; ++t) {
        std::int64_t k = 0;
        std::cin >> k;

        std::set<std::string> tenues;
        for (std::int64_t j = 0; j < k; ++j) {
            std::string cmd;
            std::cin >> cmd;
            tenues.insert(cmd);
        }

        std::string ligne = std::to_string(t);
        bool auMoinsUnAppui = false;

        for (std::size_t i = 0; i < nbActions; ++i) {
            bool appuyee = false;
            if (estActive[i]) {
                appuyee = (tenues.find(commandeLiee[i]) != tenues.end());
            }

            if (appuyee && !precedentAppuyee[i]) {
                ligne += ' ';
                ligne += actions[i].nom;
                auMoinsUnAppui = true;
            }
            precedentAppuyee[i] = appuyee;
        }

        if (!auMoinsUnAppui) {
            ligne += " -";
        }

        std::cout << ligne << '\n';
        lignesImages.push_back(ligne);
    }

    return lignesImages;
}

int main() {
    std::int64_t aCount = 0;
    if (!(std::cin >> aCount) || aCount < 0) {
        aCount = 0;
    }

    std::vector<Action> actions;
    for (std::int64_t i = 0; i < aCount; ++i) {
        Action act;
        std::cin >> act.nom >> act.usage;
        actions.push_back(act);
    }

    const auto table1 = lireTable();
    const auto images1 = executerTable(1, actions, table1);

    const auto table2 = lireTable();
    const auto images2 = executerTable(2, actions, table2);

    if (images1 == images2) {
        std::cout << "IDENTIQUES OUI\n";
    } else {
        std::cout << "IDENTIQUES NON\n";
    }

    return 0;
}
