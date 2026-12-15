#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct Poste {
    std::string nom;
    std::int64_t cout;
};

int main() {
    std::int64_t tout = 0;
    std::int64_t n = 0;
    if (!(std::cin >> tout >> n) || n < 0) {
        return 0;
    }

    const std::size_t nbPostes = static_cast<std::size_t>(n);
    std::vector<Poste> postes(nbPostes);
    std::int64_t somme = 0;

    for (std::size_t i = 0; i < nbPostes; ++i) {
        std::int64_t t = 0;
        std::cin >> postes[i].nom >> t;
        postes[i].cout = tout - t;
        somme += postes[i].cout;
    }

    std::stable_sort(postes.begin(), postes.end(),
                     [](const Poste& a, const Poste& b) {
                         return a.cout > b.cout;
                     });

    for (std::size_t i = 0; i < nbPostes; ++i) {
        std::cout << (i + 1)
                  << ' ' << postes[i].nom
                  << ' ' << postes[i].cout << '\n';
    }

    const std::int64_t reste = tout - somme;
    std::cout << "TOTAL " << somme << '\n';
    std::cout << "RESTE " << reste << '\n';

    return 0;
}
