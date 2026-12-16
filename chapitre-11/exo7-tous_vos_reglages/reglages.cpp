#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Reglage {
    std::string nom;
    bool aDeclare = false;
    bool aEcrit = false;
    bool aEnv = false;
    bool aLit = false;
    bool aGetenv = false;
};

std::string classerReglage(const Reglage& r) {
    if (r.aGetenv) {
        return "CACHE";
    }
    if (!r.aLit) {
        return "FANTOME";
    }
    if (!r.aEcrit && !r.aEnv) {
        return "CONSTANTE";
    }
    return "MENU";
}

int main() {
    std::int64_t r = 0;
    if (!(std::cin >> r) || r < 0) {
        r = 0;
    }

    std::vector<Reglage> reglages;
    std::map<std::string, std::size_t> indexParNom;

    for (std::int64_t i = 0; i < r; ++i) {
        std::string nom;
        std::string action;
        std::cin >> nom >> action;

        std::size_t idx = 0;
        const auto it = indexParNom.find(nom);
        if (it == indexParNom.end()) {
            idx = reglages.size();
            indexParNom[nom] = idx;
            Reglage nouveau;
            nouveau.nom = nom;
            reglages.push_back(nouveau);
        } else {
            idx = it->second;
        }

        if (action == "DECLARE") {
            reglages[idx].aDeclare = true;
        } else if (action == "ECRIT") {
            reglages[idx].aEcrit = true;
        } else if (action == "ENV") {
            reglages[idx].aEnv = true;
        } else if (action == "LIT") {
            reglages[idx].aLit = true;
        } else if (action == "GETENV") {
            reglages[idx].aGetenv = true;
        }
    }

    std::int64_t nbMenu = 0;
    for (const Reglage& reg : reglages) {
        const std::string classe = classerReglage(reg);
        if (classe == "MENU") {
            ++nbMenu;
        }
        std::cout << reg.nom << ' ' << classe << '\n';
    }

    std::cout << "MENU " << nbMenu << " SUR " << reglages.size() << '\n';

    return 0;
}
