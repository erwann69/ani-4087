#include <cstdint>
#include <iostream>
#include <string>

struct Pose {
    std::int64_t x = 0;
    std::int64_t y = 0;
    std::int64_t z = 0;
    std::int64_t k = 0;
};

std::int64_t normaliserQuart(std::int64_t k) {
    return ((k % 4) + 4) % 4;
}

Pose composerAvecAncre(const Pose& ancre, const Pose& p) {
    const std::int64_t quart = normaliserQuart(ancre.k);
    std::int64_t rx = p.x;
    std::int64_t rz = p.z;

    if (quart == 1) {
        rx = p.z;
        rz = -p.x;
    } else if (quart == 2) {
        rx = -p.x;
        rz = -p.z;
    } else if (quart == 3) {
        rx = -p.z;
        rz = p.x;
    }

    Pose resultat;
    resultat.x = ancre.x + rx;
    resultat.y = ancre.y + p.y;
    resultat.z = ancre.z + rz;
    resultat.k = normaliserQuart(ancre.k + p.k);
    return resultat;
}

int main() {
    Pose ancre;
    if (!(std::cin >> ancre.x >> ancre.y >> ancre.z >> ancre.k)) {
        return 0;
    }
    ancre.k = normaliserQuart(ancre.k);

    std::int64_t n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::int64_t justes = 0;
    std::int64_t fausses = 0;

    for (std::int64_t i = 1; i <= n; ++i) {
        std::string espaceDemande;
        std::string espaceCouche;
        Pose p;
        std::cin >> espaceDemande >> espaceCouche >> p.x >> p.y >> p.z >> p.k;
        p.k = normaliserQuart(p.k);

        const Pose vrai = (espaceDemande == "L") ? composerAvecAncre(ancre, p) : p;
        const Pose cru = (espaceCouche == "L") ? composerAvecAncre(ancre, p) : p;

        const std::int64_t dx = cru.x - vrai.x;
        const std::int64_t dy = cru.y - vrai.y;
        const std::int64_t dz = cru.z - vrai.z;
        const std::int64_t dk = normaliserQuart(cru.k - vrai.k);

        if (dx == 0 && dy == 0 && dz == 0 && dk == 0) {
            ++justes;
        } else {
            ++fausses;
        }

        std::cout << i << " CRU "
                  << cru.x << ' ' << cru.y << ' ' << cru.z << ' ' << cru.k << '\n';
        std::cout << i << " ECART "
                  << dx << ' ' << dy << ' ' << dz << ' ' << dk << '\n';
    }

    std::cout << "JUSTES " << justes << '\n';
    std::cout << "FAUSSES " << fausses << '\n';

    return 0;
}
