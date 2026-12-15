#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct StatsCompteur {
    std::int64_t mediane;
    std::int64_t maximum;
};

StatsCompteur calculerStats(std::vector<std::int64_t>& valeurs) {
    std::sort(valeurs.begin(), valeurs.end());
    const std::size_t indiceMediane = (valeurs.size() - 1) / 2;
    return {valeurs[indiceMediane], valeurs.back()};
}

int main() {
    std::int64_t n = 0;
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    const std::size_t nbImages = static_cast<std::size_t>(n);
    std::array<std::vector<std::int64_t>, 5> colonnes;
    for (auto& col : colonnes) {
        col.resize(nbImages);
    }

    for (std::size_t i = 0; i < nbImages; ++i) {
        for (std::size_t c = 0; c < 5; ++c) {
            std::cin >> colonnes[c][i];
        }
    }

    const std::array<std::string, 5> noms = {
        "GPU", "CPU", "ORDRES", "ELIMINES", "LOTS"
    };

    std::array<StatsCompteur, 5> resultats{};
    for (std::size_t c = 0; c < 5; ++c) {
        resultats[c] = calculerStats(colonnes[c]);
        std::cout << noms[c]
                  << " MEDIANE " << resultats[c].mediane
                  << " MAX " << resultats[c].maximum << '\n';
    }

    const std::int64_t medianeGpu = resultats[0].mediane;
    const std::int64_t medianeCpu = resultats[1].mediane;

    if (medianeGpu > medianeCpu) {
        std::cout << "LIMITE CARTE\n";
    } else if (medianeCpu > medianeGpu) {
        std::cout << "LIMITE PROCESSEUR\n";
    } else {
        std::cout << "LIMITE EGALITE\n";
    }

    return 0;
}
