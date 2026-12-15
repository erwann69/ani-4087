#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct Configuration {
    std::string nom;
    std::int64_t debit;
};

int main() {
    std::int64_t n = 0;
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    const std::size_t nbConfigs = static_cast<std::size_t>(n);
    std::vector<Configuration> configs(nbConfigs);

    for (std::size_t i = 0; i < nbConfigs; ++i) {
        std::int64_t w = 0;
        std::int64_t h = 0;
        std::int64_t y = 0;
        std::int64_t f = 0;
        std::cin >> configs[i].nom >> w >> h >> y >> f;
        configs[i].debit = w * h * y * f;
    }

    for (const Configuration& cfg : configs) {
        std::cout << cfg.nom << " DEBIT " << cfg.debit << '\n';
    }

    const std::int64_t debitReference = configs[0].debit;
    for (const Configuration& cfg : configs) {
        const std::int64_t rapport = static_cast<std::int64_t>(
            (static_cast<__int128>(cfg.debit) * 100) / debitReference
        );
        std::cout << "RAPPORT " << cfg.nom << ' ' << rapport << '\n';
    }

    std::size_t indiceMax = 0;
    for (std::size_t i = 1; i < nbConfigs; ++i) {
        if (configs[i].debit > configs[indiceMax].debit) {
            indiceMax = i;
        }
    }

    std::cout << "PLUS_GOURMAND " << configs[indiceMax].nom << '\n';

    return 0;
}
