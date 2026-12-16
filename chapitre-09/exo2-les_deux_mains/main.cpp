#include <cstdint>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

struct Action {
    std::string nom;
    std::string mainCote;
    std::string commande;
};

std::pair<std::string, std::string> resoudreUsage(const std::string& usage) {
    static const std::map<std::string, std::pair<std::string, std::string>> table = {
        {"SELECT", {"DROITE", "SOURIS_G"}},
        {"GRAB", {"DROITE", "SOURIS_D"}},
        {"MENU", {"GAUCHE", "TAB"}},
        {"MOVE", {"GAUCHE", "FLECHES"}},
        {"AIM_POSE", {"DROITE", "AUCUNE"}},
        {"GRIP_POSE", {"DROITE", "AUCUNE"}},
        {"HAPTIC", {"DROITE", "AUCUNE"}},
        {"SELECT_LEFT", {"GAUCHE", "SOURIS_M"}},
        {"GRAB_LEFT", {"GAUCHE", "MAJ_G"}},
        {"AIM_POSE_LEFT", {"GAUCHE", "AUCUNE"}},
        {"GRIP_POSE_LEFT", {"GAUCHE", "AUCUNE"}},
        {"HAPTIC_LEFT", {"GAUCHE", "AUCUNE"}},
        {"MOVE_RIGHT", {"DROITE", "IJKL"}}
    };

    const auto it = table.find(usage);
    if (it != table.end()) {
        return it->second;
    }
    return {"DROITE", "AUCUNE"};
}

bool estToucheTete(const std::string& cmd) {
    return cmd == "Z" || cmd == "Q" || cmd == "S" ||
           cmd == "D" || cmd == "W" || cmd == "A";
}

bool estTenue(const std::set<std::string>& tenues, const std::string& cmd) {
    return tenues.find(cmd) != tenues.end();
}

std::string evaluerAxe(const std::set<std::string>& tenues,
                       const std::string& droite,
                       const std::string& gauche,
                       const std::string& haut,
                       const std::string& bas) {
    std::int64_t x = 0;
    if (estTenue(tenues, droite)) {
        ++x;
    }
    if (estTenue(tenues, gauche)) {
        --x;
    }

    std::int64_t y = 0;
    if (estTenue(tenues, haut)) {
        ++y;
    }
    if (estTenue(tenues, bas)) {
        --y;
    }

    return std::to_string(x) + "," + std::to_string(y);
}

int main() {
    std::int64_t aCount = 0;
    std::int64_t tCount = 0;
    if (!(std::cin >> aCount >> tCount)) {
        return 0;
    }

    std::vector<Action> actions;
    std::int64_t nbDroite = 0;
    std::int64_t nbGauche = 0;

    for (std::int64_t i = 0; i < aCount; ++i) {
        std::string nom;
        std::string usage;
        std::cin >> nom >> usage;

        const auto info = resoudreUsage(usage);
        Action act;
        act.nom = nom;
        act.mainCote = info.first;
        act.commande = info.second;
        actions.push_back(act);

        if (act.mainCote == "DROITE") {
            ++nbDroite;
        } else {
            ++nbGauche;
        }

        std::cout << act.nom << ' ' << act.mainCote << ' ' << act.commande << '\n';
    }

    std::int64_t nbTete = 0;

    for (std::int64_t t = 1; t <= tCount; ++t) {
        std::int64_t k = 0;
        std::cin >> k;

        std::set<std::string> tenues;
        bool teteActive = false;

        for (std::int64_t j = 0; j < k; ++j) {
            std::string cmd;
            std::cin >> cmd;
            tenues.insert(cmd);
            if (estToucheTete(cmd)) {
                teteActive = true;
            }
        }

        if (teteActive) {
            ++nbTete;
        }

        std::cout << t;
        for (const Action& act : actions) {
            std::cout << ' ';
            if (act.commande == "AUCUNE") {
                std::cout << '-';
            } else if (act.commande == "FLECHES") {
                std::cout << evaluerAxe(tenues, "F_DROITE", "F_GAUCHE", "F_HAUT", "F_BAS");
            } else if (act.commande == "IJKL") {
                std::cout << evaluerAxe(tenues, "L", "J", "I", "K");
            } else if (estTenue(tenues, act.commande)) {
                std::cout << '1';
            } else {
                std::cout << '0';
            }
        }
        std::cout << '\n';
    }

    std::cout << "DROITE " << nbDroite << '\n';
    std::cout << "GAUCHE " << nbGauche << '\n';
    std::cout << "TETE " << nbTete << '\n';

    return 0;
}
