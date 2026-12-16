#include <cstdint>
#include <iostream>
#include <string>

std::uint64_t valeurAbsolue(std::int64_t val) {
    if (val < 0) {
        return static_cast<std::uint64_t>(-(val + 1)) + 1ULL;
    }
    return static_cast<std::uint64_t>(val);
}

int main() {
    std::int64_t w = 0;
    std::int64_t tCount = 0;
    if (!(std::cin >> w >> tCount)) {
        return 0;
    }

    std::int64_t fausses = 0;
    std::uint64_t pireCasque = 0;
    std::uint64_t pireSimulateur = 0;

    for (std::int64_t t = 1; t <= tCount; ++t) {
        std::int64_t p = 0;
        std::int64_t s = 0;
        std::int64_t a = 0;
        std::string mode;
        std::cin >> p >> s >> a >> mode;

        const std::int64_t lacetRendu = w * p;
        const std::int64_t poseSoumise = (mode == "R") ? lacetRendu : (w * s);

        const std::int64_t casque = poseSoumise - lacetRendu;
        const std::int64_t simulateur = (w * a) - lacetRendu;

        if (casque != 0) {
            ++fausses;
        }

        const std::uint64_t absCasque = valeurAbsolue(casque);
        if (absCasque > pireCasque) {
            pireCasque = absCasque;
        }

        const std::uint64_t absSimulateur = valeurAbsolue(simulateur);
        if (absSimulateur > pireSimulateur) {
            pireSimulateur = absSimulateur;
        }

        std::cout << t
                  << " CASQUE " << casque
                  << " SIMULATEUR " << simulateur << '\n';
    }

    std::cout << "FAUSSES " << fausses << '\n';
    std::cout << "PIRE CASQUE " << pireCasque << '\n';
    std::cout << "PIRE SIMULATEUR " << pireSimulateur << '\n';

    return 0;
}
