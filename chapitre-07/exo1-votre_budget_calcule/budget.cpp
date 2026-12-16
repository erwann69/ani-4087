#include "NKTime/NkChrono.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace {

void afficherBudgets() {
    const double cadences[3] = {72.0, 90.0, 120.0};
    for (int i = 0; i < 3; ++i) {
        const double budgetMs = 1000.0 / cadences[i];
        std::printf("budget %.0f Hz : %.3f ms\n", cadences[i], budgetMs);
    }
}

bool estSansAttente() {
    const char* val = std::getenv("NK_VK_MAILBOX");
    if (val == nullptr) {
        return false;
    }
    return std::strcmp(val, "1") == 0;
}

std::int64_t lireLimiteArret() {
    const char* val = std::getenv("MASALLE_EXIT");
    if (val == nullptr) {
        return 1040;
    }
    const std::int64_t limite = std::strtoll(val, nullptr, 10);
    if (limite <= 0) {
        return 1040;
    }
    return limite;
}

void afficherBilan(const std::vector<double>& intervallesMs, bool sansAttente) {
    if (intervallesMs.empty()) {
        return;
    }

    double somme = 0.0;
    double maximum = intervallesMs[0];
    for (std::size_t i = 0; i < intervallesMs.size(); ++i) {
        somme += intervallesMs[i];
        if (intervallesMs[i] > maximum) {
            maximum = intervallesMs[i];
        }
    }

    std::vector<double> tries = intervallesMs;
    std::sort(tries.begin(), tries.end());

    const std::size_t n = tries.size();
    double mediane = tries[n / 2];
    if (n % 2 == 0) {
        mediane = 0.5 * (tries[n / 2 - 1] + tries[n / 2]);
    }

    const double moyenne = somme / static_cast<double>(n);
    const char* etiquette = sansAttente ? "sans attente" : "ecran";

    std::printf(
        "%s : moyenne %.3f ms, mediane %.3f ms, max %.3f ms\n",
        etiquette,
        moyenne,
        mediane,
        maximum
    );
}

}  // namespace

// Intégrer dans src/main.cpp de MaSalle (à partir de etapes/etape5_salle.cpp) :
// 1. Appeler afficherBudgets() avant l'ouverture de la fenêtre.
// 2. Au tout début de chaque itération de la boucle principale, appeler enregistrerDebutImage().
int main() {
    afficherBudgets();

    const bool sansAttente = estSansAttente();
    const std::int64_t limiteImages = lireLimiteArret();
    const std::int64_t imagesEcartees = 30;
    const std::size_t cibleMesures = 1000;

    std::vector<double> intervallesMs;
    intervallesMs.reserve(cibleMesures);

    std::int64_t precedentNs = 0;
    bool aPrecedent = false;

    for (std::int64_t image = 1; image <= limiteImages; ++image) {
        const std::int64_t maintenantNs = nkentseu::NkChrono::Now().nanoseconds;

        if (image > imagesEcartees) {
            if (aPrecedent && intervallesMs.size() < cibleMesures) {
                const std::int64_t deltaNs = maintenantNs - precedentNs;
                const double deltaMs = static_cast<double>(deltaNs) * 1e-6;
                intervallesMs.push_back(deltaMs);
            }
            precedentNs = maintenantNs;
            aPrecedent = true;
        }

        // Corps de rendu de MaSalle (etape5_salle.cpp) exécuté à chaque trame
    }

    afficherBilan(intervallesMs, sansAttente);
    return 0;
}
