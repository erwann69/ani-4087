#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>

std::int64_t normaliserQuart(std::int64_t k) {
    return ((k % 4) + 4) % 4;
}

std::pair<std::int64_t, std::int64_t> tournerXZ(std::int64_t x, std::int64_t z, std::int64_t k) {
    const std::int64_t quart = normaliserQuart(k);
    if (quart == 1) {
        return {z, -x};
    }
    if (quart == 2) {
        return {-x, -z};
    }
    if (quart == 3) {
        return {-z, x};
    }
    return {x, z};
}

int main() {
    std::int64_t ax = 0;
    std::int64_t ay = 0;
    std::int64_t az = 0;
    std::int64_t ak = 0;
    if (!(std::cin >> ax >> ay >> az >> ak)) {
        return 0;
    }
    ak = normaliserQuart(ak);

    std::int64_t ex = 0;
    std::int64_t ey = 0;
    std::int64_t ez = 0;
    if (!(std::cin >> ex >> ey >> ez)) {
        return 0;
    }

    std::int64_t n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    for (std::int64_t i = 1; i <= n; ++i) {
        std::string espace;
        std::int64_t px = 0;
        std::int64_t py = 0;
        std::int64_t pz = 0;
        std::int64_t pk = 0;
        std::int64_t w = 0;
        std::int64_t h = 0;
        std::cin >> espace >> px >> py >> pz >> pk >> w >> h;
        pk = normaliserQuart(pk);

        const bool estStage = (espace == "S");
        const std::string nomEspace = estStage ? "STAGE" : "LOCAL";

        std::int64_t cx = px;
        std::int64_t cy = py;
        std::int64_t cz = pz;
        std::int64_t ck = pk;

        if (!estStage) {
            const auto posTournee = tournerXZ(px, pz, ak);
            cx = ax + posTournee.first;
            cy = ay + py;
            cz = az + posTournee.second;
            ck = normaliserQuart(ak + pk);
        }

        std::cout << "PANNEAU " << i << ' ' << nomEspace << '\n';

        const std::int64_t demiW = w / 2;
        const std::int64_t demiH = h / 2;
        const std::array<std::pair<std::int64_t, std::int64_t>, 4> coinsLocaux = {{
            {-demiW, -demiH},
            {demiW, -demiH},
            {demiW, demiH},
            {-demiW, demiH}
        }};

        for (const auto& coin : coinsLocaux) {
            const auto coinTourne = tournerXZ(coin.first, 0, ck);
            const std::int64_t finalX = cx + coinTourne.first;
            const std::int64_t finalY = cy + coin.second;
            const std::int64_t finalZ = cz + coinTourne.second;
            std::cout << finalX << ' ' << finalY << ' ' << finalZ << '\n';
        }

        const double dx = static_cast<double>(cx - ex);
        const double dy = static_cast<double>(cy - ey);
        const double dz = static_cast<double>(cz - ez);
        const double dist = std::sqrt(dx * dx + dy * dy + dz * dz);
        const std::int64_t distanceArrondie = static_cast<std::int64_t>(std::llround(dist));

        std::cout << "DISTANCE " << distanceArrondie << '\n';
    }

    std::cout << "PANNEAUX " << n << '\n';

    return 0;
}
