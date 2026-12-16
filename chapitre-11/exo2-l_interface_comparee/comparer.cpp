#include <cstdint>
#include <iostream>
#include <set>
#include <string>
#include <vector>

struct ListeNoms {
    std::vector<std::string> ordre;
    std::set<std::string> ensemble;
};

ListeNoms lireListe() {
    ListeNoms res;
    std::int64_t n = 0;
    if (!(std::cin >> n) || n <= 0) {
        return res;
    }

    for (std::int64_t i = 0; i < n; ++i) {
        std::string nom;
        if (std::cin >> nom) {
            if (res.ensemble.insert(nom).second) {
                res.ordre.push_back(nom);
            }
        }
    }
    return res;
}

int main() {
    const ListeNoms listeA = lireListe();
    const ListeNoms listeB = lireListe();

    std::int64_t deux = 0;
    std::vector<std::string> seulA;
    std::vector<std::string> seulB;

    for (const std::string& nom : listeA.ordre) {
        if (listeB.ensemble.count(nom) > 0) {
            ++deux;
        } else {
            seulA.push_back(nom);
        }
    }

    for (const std::string& nom : listeB.ordre) {
        if (listeA.ensemble.count(nom) == 0) {
            seulB.push_back(nom);
        }
    }

    std::cout << "DEUX " << deux << '\n';
    for (const std::string& nom : seulA) {
        std::cout << "SEUL_A " << nom << '\n';
    }
    for (const std::string& nom : seulB) {
        std::cout << "SEUL_B " << nom << '\n';
    }

    const std::int64_t differentes = static_cast<std::int64_t>(seulA.size() + seulB.size());
    const std::int64_t totalUnis = deux + differentes;
    std::cout << "DIFFERENTES " << differentes << " SUR " << totalUnis << '\n';

    return 0;
}
