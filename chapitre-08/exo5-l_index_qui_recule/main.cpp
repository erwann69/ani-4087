#include <cstdint>
#include <iostream>

int main() {
    std::int64_t nbLignes = 0;
    if (!(std::cin >> nbLignes) || nbLignes < 0) {
        nbLignes = 0;
    }

    std::int64_t refusees = 0;
    std::int64_t fauxSigne = 0;
    std::int64_t fauxNonSigne = 0;

    for (std::int64_t i = 0; i < nbLignes; ++i) {
        std::uint64_t n = 0;
        std::uint64_t r = 0;
        std::cin >> n >> r;

        if (n == 0 || n > 4) {
            std::cout << n << ' ' << r << " REFUSEE\n";
            ++refusees;
        } else {
            const std::uint64_t prochaine = r % n;
            const std::uint64_t juste = (prochaine + n - 1ULL) % n;

            const int pSigne = static_cast<int>(prochaine);
            const int nSigne = static_cast<int>(n);
            const int signe = (pSigne - 1) % nSigne;

            const std::uint32_t pNonSigne = static_cast<std::uint32_t>(prochaine);
            const std::uint32_t nNonSigne = static_cast<std::uint32_t>(n);
            const std::uint32_t nonsigne = (pNonSigne - 1U) % nNonSigne;

            if (signe != static_cast<int>(juste)) {
                ++fauxSigne;
            }
            if (nonsigne != static_cast<std::uint32_t>(juste)) {
                ++fauxNonSigne;
            }

            std::cout << n
                      << ' ' << r
                      << ' ' << prochaine
                      << ' ' << juste
                      << ' ' << signe
                      << ' ' << nonsigne << '\n';
        }
    }

    std::cout << "REFUSEES " << refusees << '\n';
    std::cout << "FAUX SIGNE " << fauxSigne << '\n';
    std::cout << "FAUX NON SIGNE " << fauxNonSigne << '\n';

    return 0;
}
