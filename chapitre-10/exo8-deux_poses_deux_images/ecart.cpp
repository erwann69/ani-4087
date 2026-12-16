#include <cmath>
#include <cstdint>
#include <iostream>

std::uint64_t valeurAbsolue(std::int64_t val) {
    if (val < 0) {
        return static_cast<std::uint64_t>(-(val + 1)) + 1ULL;
    }
    return static_cast<std::uint64_t>(val);
}

int main() {
    std::int64_t n = 0;
    std::int64_t d = 0;
    if (!(std::cin >> n >> d)) {
        return 0;
    }

    std::uint64_t sommePosition = 0;
    std::uint64_t sommeAngle = 0;

    for (std::int64_t t = 1; t <= n; ++t) {
        std::int64_t x1 = 0;
        std::int64_t z1 = 0;
        std::int64_t a1 = 0;
        std::int64_t x2 = 0;
        std::int64_t z2 = 0;
        std::int64_t a2 = 0;
        std::cin >> x1 >> z1 >> a1 >> x2 >> z2 >> a2;

        const double dx = static_cast<double>(x2 - x1);
        const double dz = static_cast<double>(z2 - z1);
        const double dist = std::hypot(dx, dz);
        const std::uint64_t posEcart = static_cast<std::uint64_t>(std::llround(dist));
        const std::uint64_t angEcart = valeurAbsolue(a2 - a1);

        sommePosition += posEcart;
        sommeAngle += angEcart;

        std::cout << t
                  << " POSITION " << posEcart
                  << " ANGLE " << angEcart << '\n';
    }

    if (n <= 0 || d <= 0) {
        std::cout << "AUCUNE\n";
        return 0;
    }

    const std::uint64_t nbImages = static_cast<std::uint64_t>(n);
    const std::uint64_t dureeMs = static_cast<std::uint64_t>(d);

    const std::uint64_t moyennePosition = sommePosition / nbImages;
    const std::uint64_t moyenneAngle = sommeAngle / nbImages;
    const __int128 denominateur = static_cast<__int128>(nbImages) * dureeMs;
    const std::uint64_t vitesse = static_cast<std::uint64_t>(
        static_cast<__int128>(sommeAngle) / denominateur
    );

    std::cout << "MOYENNE POSITION " << moyennePosition << '\n';
    std::cout << "MOYENNE ANGLE " << moyenneAngle << '\n';
    std::cout << "VITESSE " << vitesse << '\n';

    return 0;
}
