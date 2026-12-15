#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

std::int64_t calculerMediane(std::vector<std::int64_t>& valeurs) {
    std::sort(valeurs.begin(), valeurs.end());
    const std::size_t indice = (valeurs.size() - 1) / 2;
    return valeurs[indice];
}

int main() {
    std::int64_t b = 0;
    std::int64_t r = 0;
    if (!(std::cin >> b >> r)) {
        return 0;
    }

    if (r <= 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (std::int64_t s = 0; s < r; ++s) {
        std::string nom;
        std::int64_t n = 0;
        std::cin >> nom >> n;

        const std::size_t nbMesures = static_cast<std::size_t>(n);
        std::vector<std::int64_t> colGpu(nbMesures);
        std::vector<std::int64_t> colCpu(nbMesures);
        std::vector<std::int64_t> colInt(nbMesures);

        for (std::size_t j = 0; j < nbMesures; ++j) {
            std::cin >> colGpu[j] >> colCpu[j] >> colInt[j];
        }

        const std::int64_t medGpu = calculerMediane(colGpu);
        const std::int64_t medCpu = calculerMediane(colCpu);
        const std::int64_t medInt = calculerMediane(colInt);
        const std::int64_t cadence = (medInt > 0) ? (1000000 / medInt) : 0;

        const bool gpuGrand = (2 * medGpu > b);
        const bool cpuGrand = (2 * medCpu > b);

        std::string verdict;
        if (gpuGrand && cpuGrand) {
            verdict = "LES_DEUX";
        } else if (gpuGrand) {
            verdict = "CARTE";
        } else if (cpuGrand) {
            verdict = "PROCESSEUR";
        } else if (medInt > b) {
            verdict = "ATTENTE";
        } else {
            verdict = "DANS_LE_BUDGET";
        }

        std::cout << nom
                  << " GPU " << medGpu
                  << " CPU " << medCpu
                  << " INTERVALLE " << medInt
                  << " CADENCE " << cadence
                  << ' ' << verdict << '\n';
    }

    return 0;
}
