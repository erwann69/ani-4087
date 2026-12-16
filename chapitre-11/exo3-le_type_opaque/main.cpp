#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <vector>

bool estUniteCompilation(const std::string& nom) {
    return nom.size() >= 4 && nom.substr(nom.size() - 4) == ".cpp";
}

std::string construireChemin(const std::string& depart,
                             const std::string& cible,
                             const std::map<std::string, std::string>& parent) {
    std::vector<std::string> etapes;
    std::string courant = cible;
    while (courant != depart) {
        etapes.push_back(courant);
        courant = parent.at(courant);
    }
    etapes.push_back(depart);
    std::reverse(etapes.begin(), etapes.end());

    std::string chemin;
    for (std::size_t i = 0; i < etapes.size(); ++i) {
        if (i > 0) {
            chemin += '>';
        }
        chemin += etapes[i];
    }
    return chemin;
}

int main() {
    std::int64_t e = 0;
    if (!(std::cin >> e) || e < 0) {
        return 0;
    }

    std::set<std::string> externes;
    for (std::int64_t i = 0; i < e; ++i) {
        std::string nomExt;
        std::cin >> nomExt;
        externes.insert(nomExt);
    }

    std::int64_t f = 0;
    if (!(std::cin >> f) || f < 0) {
        f = 0;
    }

    std::vector<std::string> fichiersProjet;
    std::map<std::string, std::vector<std::string>> grapheIncludes;

    for (std::int64_t i = 0; i < f; ++i) {
        std::string nomFichier;
        std::int64_t k = 0;
        std::cin >> nomFichier >> k;

        fichiersProjet.push_back(nomFichier);
        std::vector<std::string>& liste = grapheIncludes[nomFichier];
        for (std::int64_t j = 0; j < k; ++j) {
            std::string inclus;
            std::cin >> inclus;
            liste.push_back(inclus);
        }
    }

    std::int64_t touchees = 0;
    std::int64_t totalUnites = 0;

    for (const std::string& fichier : fichiersProjet) {
        if (!estUniteCompilation(fichier)) {
            continue;
        }
        ++totalUnites;

        std::queue<std::string> file;
        std::set<std::string> visites;
        std::map<std::string, std::string> parent;

        visites.insert(fichier);
        file.push(fichier);

        bool trouve = false;
        std::string cibleExterne;

        while (!file.empty() && !trouve) {
            const std::string courant = file.front();
            file.pop();

            const auto it = grapheIncludes.find(courant);
            if (it == grapheIncludes.end()) {
                continue;
            }

            for (const std::string& inclus : it->second) {
                if (!visites.insert(inclus).second) {
                    continue;
                }
                parent[inclus] = courant;

                if (externes.count(inclus) > 0) {
                    trouve = true;
                    cibleExterne = inclus;
                    break;
                }

                if (grapheIncludes.count(inclus) > 0) {
                    file.push(inclus);
                }
            }
        }

        if (trouve) {
            ++touchees;
            const std::string chemin = construireChemin(fichier, cibleExterne, parent);
            std::cout << fichier << " OUI " << chemin << '\n';
        } else {
            std::cout << fichier << " NON\n";
        }
    }

    std::cout << "TOUCHEES " << touchees << " SUR " << totalUnites << '\n';

    return 0;
}
