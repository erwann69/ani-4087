#include <array>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::int64_t hz = 0;
    if (!(std::cin >> hz)) {
        return 0;
    }

    if (hz <= 1) {
        hz = 72;
    }
    const std::int64_t periode = 1000000000 / hz;

    std::string modePose;
    std::cin >> modePose;

    std::array<std::int64_t, 5> pose = {0, 0, 0, 1700, 0};
    if (modePose == "FIXE") {
        for (std::size_t i = 0; i < 5; ++i) {
            std::cin >> pose[i];
        }
    }

    std::int64_t tCount = 0;
    if (!(std::cin >> tCount) || tCount < 0) {
        tCount = 0;
    }

    const std::size_t nbImages = static_cast<std::size_t>(tCount);
    std::vector<std::int64_t> horlogeA(nbImages);
    std::vector<std::int64_t> horlogeB(nbImages);

    for (std::size_t i = 0; i < nbImages; ++i) {
        std::cin >> horlogeA[i];
    }
    for (std::size_t i = 0; i < nbImages; ++i) {
        std::cin >> horlogeB[i];
    }

    std::cout << "PERIODE " << periode << '\n';
    std::cout << "POSE"
              << ' ' << pose[0]
              << ' ' << pose[1]
              << ' ' << pose[2]
              << ' ' << pose[3]
              << ' ' << pose[4] << '\n';

    std::int64_t premierBrutDiff = 0;
    std::int64_t premierRelatifDiff = 0;

    if (nbImages > 0) {
        const std::int64_t preditA1 = horlogeA[0] + periode;
        const std::int64_t preditB1 = horlogeB[0] + periode;

        for (std::size_t i = 0; i < nbImages; ++i) {
            const std::int64_t t = static_cast<std::int64_t>(i + 1);
            const std::int64_t preditA = horlogeA[i] + periode;
            const std::int64_t preditB = horlogeB[i] + periode;

            const std::int64_t brut = preditB - preditA;
            const std::int64_t relatif = (preditB - preditB1) - (preditA - preditA1);
            const std::int64_t scripte = t * periode;

            if (premierBrutDiff == 0 && brut != 0) {
                premierBrutDiff = t;
            }
            if (premierRelatifDiff == 0 && relatif != 0) {
                premierRelatifDiff = t;
            }

            std::cout << t
                      << " BRUT " << brut
                      << " RELATIF " << relatif
                      << " SCRIPTE " << scripte << '\n';
        }
    }

    if (premierBrutDiff == 0) {
        std::cout << "BRUT IDENTIQUE\n";
    } else {
        std::cout << "BRUT DIFFERENT " << premierBrutDiff << '\n';
    }

    if (premierRelatifDiff == 0) {
        std::cout << "RELATIF IDENTIQUE\n";
    } else {
        std::cout << "RELATIF DIFFERENT " << premierRelatifDiff << '\n';
    }

    return 0;
}
