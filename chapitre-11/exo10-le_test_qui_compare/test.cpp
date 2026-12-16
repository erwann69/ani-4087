#include <cstdint>
#include <iostream>
#include <utility>

std::pair<std::int64_t, std::int64_t> calculerDroite(std::int64_t lacet) {
    const std::int64_t quart = ((lacet % 4) + 4) % 4;
    switch (quart) {
        case 0:
            return {1, 0};
        case 1:
            return {0, -1};
        case 2:
            return {-1, 0};
        default:
            return {0, 1};
    }
}

int main() {
    std::int64_t hz = 0;
    std::int64_t ipd = 0;
    std::int64_t n = 0;
    if (!(std::cin >> hz >> ipd >> n)) {
        return 0;
    }

    std::int64_t x = 0;
    std::int64_t y = 0;
    std::int64_t z = 0;
    std::int64_t k0 = 0;
    std::int64_t dk = 0;
    std::int64_t vx = 0;
    if (!(std::cin >> x >> y >> z >> k0 >> dk >> vx)) {
        return 0;
    }

    if (hz <= 1) {
        hz = 72;
    }

    const std::int64_t periode = 1000000000 / hz;
    const std::int64_t demiIpd = ipd / 2;

    std::cout << "PERIODE " << periode << '\n';

    for (std::int64_t t = 1; t <= n; ++t) {
        const std::int64_t lacet = ((k0 + (t - 1) * dk) % 4 + 4) % 4;
        const auto droite = calculerDroite(lacet);

        const std::int64_t teteX = x + (t - 1) * vx;
        const std::int64_t teteY = y;
        const std::int64_t teteZ = z;

        const std::int64_t gx = teteX - demiIpd * droite.first;
        const std::int64_t gy = teteY;
        const std::int64_t gz = teteZ - demiIpd * droite.second;

        const std::int64_t dx = teteX + demiIpd * droite.first;
        const std::int64_t dy = teteY;
        const std::int64_t dz = teteZ + demiIpd * droite.second;

        const std::int64_t instant = t * periode;

        std::cout << t
                  << " G " << gx << ' ' << gy << ' ' << gz
                  << " D " << dx << ' ' << dy << ' ' << dz
                  << " I " << instant << '\n';
    }

    return 0;
}
