#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Groupe {
    std::string maillage;
    std::string materiau;
    std::int64_t compte;
};

int main() {
    std::int64_t e = 0;
    std::int64_t m = 1;
    std::int64_t c = 0;
    if (!(std::cin >> e >> m >> c)) {
        return 0;
    }

    std::int64_t n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::vector<Groupe> groupes;
    std::map<std::pair<std::string, std::string>, std::size_t> indexParCle;

    for (std::int64_t i = 0; i < n; ++i) {
        std::string maillage;
        std::string materiau;
        std::cin >> maillage >> materiau;

        const auto cle = std::make_pair(maillage, materiau);
        const auto it = indexParCle.find(cle);
        if (it == indexParCle.end()) {
            indexParCle[cle] = groupes.size();
            groupes.push_back({maillage, materiau, 1});
        } else {
            ++groupes[it->second].compte;
        }
    }

    std::int64_t sommeOrdresParOeil = 0;

    if (groupes.empty()) {
        std::cout << "AUCUN GROUPE\n";
    } else {
        for (const Groupe& g : groupes) {
            const std::int64_t k = (g.compte + m - 1) / m;
            sommeOrdresParOeil += k;
            std::cout << "GROUPE " << g.maillage
                      << ' ' << g.materiau
                      << ' ' << g.compte
                      << " ORDRES " << k << '\n';
        }
    }

    const std::int64_t o1 = e * n;
    const std::int64_t x1 = o1 * c;
    const std::int64_t o2 = e * sommeOrdresParOeil;
    const std::int64_t x2 = o2 * c;
    const std::int64_t gain = x1 - x2;

    std::cout << "UN_PAR_UN " << o1 << " CPU " << x1 << '\n';
    std::cout << "INSTANCIE " << o2 << " CPU " << x2 << '\n';
    std::cout << "GAIN " << gain << '\n';

    return 0;
}
