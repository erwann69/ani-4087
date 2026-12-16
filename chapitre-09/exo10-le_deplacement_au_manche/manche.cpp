#include <cstdint>
#include <iostream>
#include <set>
#include <string>

std::int64_t normaliserQuart(std::int64_t k) {
    return ((k % 4) + 4) % 4;
}

int main() {
    std::int64_t v = 0;
    std::int64_t tCount = 0;
    if (!(std::cin >> v >> tCount)) {
        return 0;
    }

    if (tCount < 0) {
        tCount = 0;
    }

    std::int64_t posX = 0;
    std::int64_t posZ = 0;
    std::int64_t diagonales = 0;

    for (std::int64_t t = 1; t <= tCount; ++t) {
        std::int64_t k = 0;
        std::int64_t n = 0;
        std::cin >> k >> n;
        k = normaliserQuart(k);

        std::set<std::string> tenues;
        for (std::int64_t i = 0; i < n; ++i) {
            std::string cmd;
            std::cin >> cmd;
            tenues.insert(cmd);
        }

        std::int64_t x = 0;
        if (tenues.find("F_DROITE") != tenues.end()) {
            ++x;
        }
        if (tenues.find("F_GAUCHE") != tenues.end()) {
            --x;
        }

        std::int64_t y = 0;
        if (tenues.find("F_HAUT") != tenues.end()) {
            ++y;
        }
        if (tenues.find("F_BAS") != tenues.end()) {
            --y;
        }

        if (x != 0 && y != 0) {
            ++diagonales;
        }

        std::int64_t ax = 0;
        std::int64_t az = -1;
        std::int64_t dx = 1;
        std::int64_t dz = 0;

        if (k == 1) {
            ax = -1;
            az = 0;
            dx = 0;
            dz = -1;
        } else if (k == 2) {
            ax = 0;
            az = 1;
            dx = -1;
            dz = 0;
        } else if (k == 3) {
            ax = 1;
            az = 0;
            dx = 0;
            dz = 1;
        }

        posX += v * (y * ax + x * dx);
        posZ += v * (y * az + x * dz);

        std::cout << t << ' ' << x << ',' << y << ' ' << posX << ' ' << posZ << '\n';
    }

    std::cout << "DECALAGE " << posX << ' ' << posZ << '\n';
    std::cout << "DIAGONALES " << diagonales << '\n';

    return 0;
}
