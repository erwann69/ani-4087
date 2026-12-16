#include <array>
#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t n = 0;
    std::int64_t tCount = 0;
    std::int64_t x0 = 0;
    std::int64_t v = 0;
    if (!(std::cin >> n >> tCount >> x0 >> v)) {
        return 0;
    }

    if (n <= 0) {
        n = 1;
    }
    if (n > 4) {
        n = 4;
    }
    if (tCount < 0) {
        tCount = 0;
    }

    std::string modes;
    if (tCount > 0) {
        std::cin >> modes;
    }

    std::array<std::int64_t, 4> emplacements{};
    std::int64_t prochaine = 0;

    bool aPositionPrecedente = false;
    std::int64_t positionPrecedente = 0;

    bool aAuMoinsUnSaut = false;
    std::int64_t sautMin = 0;
    std::int64_t sautMax = 0;

    for (std::int64_t t = 1; t <= tCount; ++t) {
        const std::size_t idxMode = static_cast<std::size_t>(t - 1);
        const char mode = (idxMode < modes.size()) ? modes[idxMode] : 'D';

        const std::int64_t emprunte = prochaine;
        emplacements[static_cast<std::size_t>(emprunte)] = t;

        std::int64_t soumis = 0;
        if (mode == 'P') {
            soumis = (prochaine + n - 1) % n;
        }

        prochaine = (prochaine + 1) % n;

        if (mode == 'D') {
            soumis = (prochaine + n - 1) % n;
        } else if (mode == 'A') {
            soumis = emprunte;
        }

        const std::int64_t f = emplacements[static_cast<std::size_t>(soumis)];
        if (f == 0) {
            std::cout << t << " NOIR -\n";
            aPositionPrecedente = false;
        } else {
            const std::int64_t position = x0 + v * f;
            if (t == 1 || !aPositionPrecedente) {
                std::cout << t << ' ' << position << " -\n";
            } else {
                const std::int64_t saut = position - positionPrecedente;
                if (!aAuMoinsUnSaut) {
                    aAuMoinsUnSaut = true;
                    sautMin = saut;
                    sautMax = saut;
                } else {
                    if (saut < sautMin) {
                        sautMin = saut;
                    }
                    if (saut > sautMax) {
                        sautMax = saut;
                    }
                }
                std::cout << t << ' ' << position << ' ' << saut << '\n';
            }
            positionPrecedente = position;
            aPositionPrecedente = true;
        }
    }

    if (!aAuMoinsUnSaut) {
        std::cout << "SAUTS AUCUN\n";
    } else {
        std::cout << "SAUT MIN " << sautMin << '\n';
        std::cout << "SAUT MAX " << sautMax << '\n';
        std::cout << "TREMBLE " << (sautMin != sautMax ? "OUI" : "NON") << '\n';
    }

    return 0;
}
