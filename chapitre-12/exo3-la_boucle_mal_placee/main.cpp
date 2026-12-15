#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t v = 0;
    std::int64_t dt = 0;
    std::int64_t t = 0;

    if (!(std::cin >> v >> dt >> t)) {
        return 0;
    }

    const std::int64_t attendue = t * v * dt;
    std::cout << "ATTENDUE " << attendue << '\n';

    std::int64_t n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::int64_t fausses = 0;

    for (std::int64_t i = 1; i <= n; ++i) {
        std::int64_t e = 1;
        std::string d;
        std::int64_t k = 1;
        std::cin >> e >> d >> k;

        const std::int64_t u = (d == "DEDANS") ? e : 1;
        const std::int64_t position = static_cast<std::int64_t>(
            (static_cast<__int128>(t) * u * v * dt) / k
        );

        std::string verdict;
        if (u == k) {
            verdict = "JUSTE";
        } else if (u > k) {
            verdict = "TROP_VITE";
            ++fausses;
        } else {
            verdict = "TROP_LENT";
            ++fausses;
        }

        std::cout << i
                  << " MAJ " << u
                  << " POSITION " << position
                  << ' ' << verdict << '\n';
    }

    std::cout << "FAUSSES " << fausses << '\n';

    return 0;
}
