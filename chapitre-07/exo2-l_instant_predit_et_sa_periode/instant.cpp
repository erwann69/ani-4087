#include "NKTime/NkChrono.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace {

std::uint64_t envU64(const char* nom, std::uint64_t defaut) {
    const char* val = std::getenv(nom);
    if (val == nullptr || val[0] == '\0') {
        return defaut;
    }
    char* fin = nullptr;
    const unsigned long long lu = std::strtoull(val, &fin, 10);
    if (fin == val || lu == 0ULL) {
        return defaut;
    }
    return static_cast<std::uint64_t>(lu);
}

}  // namespace

// Intégrer dans src/main.cpp de MaSalle (à partir de etapes/etape5_salle.cpp) :
// Lire MASALLE_HZ et MASALLE_EXIT avant la boucle, puis mesurer au début de chaque image.
int main() {
    const std::uint64_t hz = envU64("MASALLE_HZ", 72ULL);
    const std::uint64_t limiteImages = envU64("MASALLE_EXIT", 700ULL);

    const std::int64_t periodeNs =
        static_cast<std::int64_t>(1e9 / static_cast<double>(hz));
    const double periodeMs = static_cast<double>(periodeNs) * 1e-6;

    const std::int64_t debutLancementNs = nkentseu::NkChrono::Now().nanoseconds;
    const std::uint64_t imagesEcartees = 30ULL;
    const std::uint64_t nbMoyenne = 600ULL;

    std::int64_t preditPrecedentNs = 0;
    bool aPreditPrecedent = false;

    double sommeReelMoinsPreditMs = 0.0;
    std::uint64_t compteurMoyenne = 0ULL;
    std::uint64_t compteurLignes = 0ULL;

    for (std::uint64_t image = 1ULL; image <= limiteImages; ++image) {
        const std::int64_t maintenantAbsNs = nkentseu::NkChrono::Now().nanoseconds;
        const std::int64_t maintenantNs = maintenantAbsNs - debutLancementNs;
        const std::int64_t preditNs = maintenantNs + periodeNs;

        if (image > imagesEcartees && aPreditPrecedent) {
            const std::int64_t diffNs = maintenantNs - preditPrecedentNs;
            const double diffMs = static_cast<double>(diffNs) * 1e-6;

            if (compteurMoyenne < nbMoyenne) {
                sommeReelMoinsPreditMs += diffMs;
                ++compteurMoyenne;
            }

            if (compteurLignes < 20ULL) {
                const double tMs = static_cast<double>(maintenantNs) * 1e-6;
                const double pMs = static_cast<double>(preditNs) * 1e-6;
                const double eMs = static_cast<double>(preditNs - maintenantNs) * 1e-6;

                std::printf(
                    "maintenant = %.3f ms, predit = %.3f ms, ecart = %.3f ms\n",
                    tMs,
                    pMs,
                    eMs
                );
                ++compteurLignes;
            }
        }

        preditPrecedentNs = preditNs;
        aPreditPrecedent = true;

        // Corps de rendu de MaSalle (etape5_salle.cpp) exécuté à chaque trame
    }

    const double moyenneDiffMs = (compteurMoyenne > 0ULL)
        ? (sommeReelMoinsPreditMs / static_cast<double>(compteurMoyenne))
        : 0.0;

    std::printf(
        "hz = %llu, periode = %.3f ms, reel - predit = %.3f ms\n",
        static_cast<unsigned long long>(hz),
        periodeMs,
        moyenneDiffMs
    );

    return 0;
}
