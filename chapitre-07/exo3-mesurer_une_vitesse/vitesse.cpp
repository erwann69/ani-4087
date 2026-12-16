#include "NKEvent/NkMouseEvent.h"
#include "NKMath/NkQuat.h"
#include "NKTime/NkChrono.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace {

constexpr float32 kPi = 3.14159265358979323846f;
constexpr float32 kDegToRad = kPi / 180.0f;
constexpr float32 kRadToDeg = 180.0f / kPi;
constexpr float32 kSensibiliteSouris = 0.0022f;

bool lireTourProgramme(float32& tourDegParSec) {
    const char* val = std::getenv("MASALLE_TOUR");
    if (val == nullptr || val[0] == '\0') {
        tourDegParSec = 0.0f;
        return false;
    }
    char* fin = nullptr;
    const float32 lu = std::strtof(val, &fin);
    if (fin == val || lu == 0.0f) {
        tourDegParSec = 0.0f;
        return false;
    }
    tourDegParSec = lu;
    return true;
}

std::uint64_t lireLimiteImages(std::uint64_t defaut) {
    const char* val = std::getenv("MASALLE_EXIT");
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

NkVec3f VitesseAngulaire(const NkQuatf& from, const NkQuatf& to, float32 dtSeconds) {
    if (dtSeconds <= 0.f) {
        return NkVec3f(0.f, 0.f, 0.f);
    }
    NkQuatf delta = (to * from.Conjugate()).Normalized();
    // Les deux hemispheres du quaternion codent la meme rotation ; on
    // force le chemin court, sinon un delta minuscule peut se lire
    // comme un tour presque complet dans l'autre sens.
    if (delta.w < 0.f) {
        delta = NkQuatf(-delta.x, -delta.y, -delta.z, -delta.w);
    }
    const float32 angleRad = delta.Angle().Rad();
    if (angleRad <= 1e-6f) {
        return NkVec3f(0.f, 0.f, 0.f);
    }
    return delta.Axis() * (angleRad / dtSeconds);
}

}  // namespace

// Intégrer dans src/main.cpp de MaSalle (à partir de etapes/etape5_salle.cpp) :
// 1. Accumuler ev->As<NkMouseRawEvent>()->GetDeltaX() / GetDeltaY() dans la pompe d'événements.
// 2. À chaque image, mettre à jour lacetRad, tangageRad, orientation et cd.target.
int main() {
    float32 tourDegParSec = 0.0f;
    const bool modeProgramme = lireTourProgramme(tourDegParSec);
    const std::uint64_t limiteImages = lireLimiteImages(120ULL);

    const std::int64_t debutNs = nkentseu::NkChrono::Now().nanoseconds;
    std::int64_t precedentNs = debutNs;
    bool aPosePrecedente = false;

    float32 lacetRad = 0.0f;
    float32 tangageRad = 0.0f;
    NkQuatf orientationPrecedente = NkQuatf::Identity();

    float32 accumDeltaX = 0.0f;
    float32 accumDeltaY = 0.0f;

    std::uint64_t compteurSerie = 0ULL;
    const std::uint64_t imagesEcartees = 30ULL;
    const std::uint64_t cibleMesures = 20ULL;

    std::printf("%s\n", modeProgramme ? "serie programme" : "serie souris");

    for (std::uint64_t image = 1ULL; image <= limiteImages; ++image) {
        const std::int64_t maintenantNs = nkentseu::NkChrono::Now().nanoseconds;
        const float64 tempsSec = static_cast<float64>(maintenantNs - debutNs) * 1e-9;
        const float32 dtSeconds = static_cast<float32>(
            static_cast<float64>(maintenantNs - precedentNs) * 1e-9
        );
        precedentNs = maintenantNs;

        // Dans la pompe d'événements de MaSalle :
        // if (const auto* raw = ev->As<NkMouseRawEvent>()) {
        //     accumDeltaX += static_cast<float32>(raw->GetDeltaX());
        //     accumDeltaY += static_cast<float32>(raw->GetDeltaY());
        // }

        if (modeProgramme) {
            lacetRad = static_cast<float32>(tempsSec) * (tourDegParSec * kDegToRad);
            tangageRad = 0.0f;
        } else {
            lacetRad -= accumDeltaX * kSensibiliteSouris;
            tangageRad -= accumDeltaY * kSensibiliteSouris;
        }
        accumDeltaX = 0.0f;
        accumDeltaY = 0.0f;

        const NkMat4f rotation = NkMat4f::RotationY(NkAngle::FromRad(lacetRad)) *
                                 NkMat4f::RotationX(NkAngle::FromRad(tangageRad));
        const NkQuatf orientation = NkQuatf(rotation).Normalized();

        // Mise à jour de la caméra dans MaSalle :
        // cd.target = cd.position + orientation * NkVec3f(0.f, 0.f, -1.f);

        if (aPosePrecedente && image > imagesEcartees && compteurSerie < cibleMesures) {
            const NkVec3f vitRad = VitesseAngulaire(
                orientationPrecedente,
                orientation,
                dtSeconds
            );
            const NkVec3f vitDeg = vitRad * kRadToDeg;
            const float32 dtMs = dtSeconds * 1000.0f;

            ++compteurSerie;
            std::printf(
                "image %llu : dt = %.2f ms, vitesse = (%.2f, %.2f, %.2f) deg/s\n",
                static_cast<unsigned long long>(compteurSerie),
                dtMs,
                vitDeg.x,
                vitDeg.y,
                vitDeg.z
            );
        }

        orientationPrecedente = orientation;
        aPosePrecedente = true;
    }

    return 0;
}
