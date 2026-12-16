#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t n = 0;
    std::int64_t nbTrames = 0;
    if (!(std::cin >> n >> nbTrames)) {
        return 0;
    }

    if (nbTrames < 0) {
        nbTrames = 0;
    }

    bool empruntee = false;
    std::int64_t reussies = 0;
    std::int64_t refusees = 0;
    std::int64_t liberations = 0;
    std::int64_t premiereFuite = 0;

    for (std::int64_t t = 1; t <= nbTrames; ++t) {
        std::string typeTrame;
        std::cin >> typeTrame;

        if (empruntee) {
            ++refusees;
            std::cout << t << " BLOQUEE\n";
        } else {
            ++reussies;
            if (typeTrame == "normal") {
                ++liberations;
                empruntee = false;
                std::cout << t << " OK\n";
            } else if (typeTrame == "sortie") {
                empruntee = true;
                if (premiereFuite == 0) {
                    premiereFuite = t;
                }
                std::cout << t << " FUITE\n";
            } else if (typeTrame == "double") {
                ++refusees;
                ++liberations;
                empruntee = false;
                std::cout << t << " DOUBLE\n";
            }
        }
    }

    const std::int64_t ecart = reussies - liberations;

    std::cout << "REUSSIES " << reussies << '\n';
    std::cout << "REFUSEES " << refusees << '\n';
    std::cout << "LIBERATIONS " << liberations << '\n';
    std::cout << "ECART " << ecart << '\n';
    if (premiereFuite == 0) {
        std::cout << "PREMIERE FUITE AUCUNE\n";
    } else {
        std::cout << "PREMIERE FUITE " << premiereFuite << '\n';
    }

    return 0;
}
