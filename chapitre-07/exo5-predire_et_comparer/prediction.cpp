#include "NKEvent/NkMouseEvent.h"
#include "NKMath/NkQuat.h"
#include "NKTime/NkChrono.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

namespace {

constexpr float32 kSensibiliteSouris = 0.0022f;

float32 lireFrequenceEcran() {
    const char* val = std::getenv("MASALLE_HZ");
    if (val == nullptr || val[0] == '\0') {
        return 60.0f;
    }
    char* fin = nullptr;
    const float32 lu = std::strtof(val, &fin);
    if (fin == val || lu <= 1.0f) {
        return 60.0f;
    }
    return lu;
}

NkVec3f VitesseAngulaire(const NkQuatf& from, const NkQuatf& to, float32 dtSeconds) {
    if (dtSeconds <= 0.f) {
        return NkVec3f(0.f, 0.f, 0.f);
    }
    NkQuatf delta = (to * from.Conjugate()).Normalized();
    if (delta.w < 0.f) {
        delta = NkQuatf(-delta.x, -delta.y, -delta.z, -delta.w);
    }
    const float32 angleRad = delta.Angle().Rad();
    if (angleRad <= 1e-6f) {
        return NkVec3f(0.f, 0.f, 0.f);
    }
    return delta.Axis() * (angleRad / dtSeconds);
}

NkQuatf Extrapoler(const NkQuatf& orientation, const NkVec3f& vitesse, float32 dtSeconds) {
    const float32 speedRad = vitesse.Len();
    if (speedRad > 1e-6f) {
        const NkVec3f axis = vitesse * (1.f / speedRad);
        const NkQuatf delta(NkAngle::FromRad(speedRad * dtSeconds), axis);
        return (delta * orientation).Normalized();
    }
    return orientation;
}

float32 AngleEntreOrientationsDeg(const NkQuatf& a, const NkQuatf& b) {
    NkQuatf diff = (b * a.Conjugate()).Normalized();
    if (diff.w < 0.f) {
        diff = NkQuatf(-diff.x, -diff.y, -diff.z, -diff.w);
    }
    return diff.Angle().Deg();
}

}  // namespace

// Intégrer dans src/main.cpp de MaSalle (à partir de etapes/etape5_salle.cpp) :
// 1. Accumuler ev->As<NkMouseRawEvent>()->GetDeltaX() / GetDeltaY() dans la pompe d'événements.
// 2. Exécuter le suivi et la prédiction une fois par image sur 1000 images de mesure.
int main() {
    const float32 hzEcran = lireFrequenceEcran();
    const float32 periodeEcranSec = 1.0f / hzEcran;

    std::int64_t precedentNs = nkentseu::NkChrono::Now().nanoseconds;
    bool aOrientationPrecedente = false;
    bool aOrientationPredite = false;

    float32 lacetRad = 0.0f;
    float32 tangageRad = 0.0f;
    NkQuatf orientationPrecedente = NkQuatf::Identity();
    NkQuatf orientationPreditePrecedente = NkQuatf::Identity();

    float32 accumDeltaX = 0.0f;
    float32 accumDeltaY = 0.0f;

    const std::uint64_t imagesEcartees = 30ULL;
    const std::uint64_t cibleMesures = 1000ULL;
    std::uint64_t imageCourante = 0ULL;
    std::uint64_t nbMesures = 0ULL;
    std::uint64_t nbImmobiles = 0ULL;

    double sommeErreurAvec = 0.0;
    double maxErreurAvec = 0.0;
    double sommeErreurSans = 0.0;
    double maxErreurSans = 0.0;

    while (nbMesures < cibleMesures) {
        ++imageCourante;
        const std::int64_t maintenantNs = nkentseu::NkChrono::Now().nanoseconds;
        const float32 dtSeconds = static_cast<float32>(
            static_cast<float64>(maintenantNs - precedentNs) * 1e-9
        );
        precedentNs = maintenantNs;

        // Dans la pompe d'événements de MaSalle :
        // if (const auto* raw = ev->As<NkMouseRawEvent>()) {
        //     accumDeltaX += static_cast<float32>(raw->GetDeltaX());
        //     accumDeltaY += static_cast<float32>(raw->GetDeltaY());
        // }

        const bool estImmobile = (accumDeltaX == 0.0f && accumDeltaY == 0.0f);
        lacetRad -= accumDeltaX * kSensibiliteSouris;
        tangageRad -= accumDeltaY * kSensibiliteSouris;
        accumDeltaX = 0.0f;
        accumDeltaY = 0.0f;

        const NkMat4f rotation = NkMat4f::RotationY(NkAngle::FromRad(lacetRad)) *
                                 NkMat4f::RotationX(NkAngle::FromRad(tangageRad));
        const NkQuatf orientation = NkQuatf(rotation).Normalized();

        // Mise à jour de la caméra dans MaSalle :
        // cd.target = cd.position + orientation * NkVec3f(0.f, 0.f, -1.f);

        if (imageCourante > imagesEcartees && aOrientationPredite) {
            const float32 errAvec = AngleEntreOrientationsDeg(
                orientationPreditePrecedente,
                orientation
            );
            const float32 errSans = AngleEntreOrientationsDeg(
                orientationPrecedente,
                orientation
            );

            sommeErreurAvec += static_cast<double>(errAvec);
            if (static_cast<double>(errAvec) > maxErreurAvec) {
                maxErreurAvec = static_cast<double>(errAvec);
            }

            sommeErreurSans += static_cast<double>(errSans);
            if (static_cast<double>(errSans) > maxErreurSans) {
                maxErreurSans = static_cast<double>(errSans);
            }

            if (estImmobile) {
                ++nbImmobiles;
            }
            ++nbMesures;
        }

        if (aOrientationPrecedente) {
            const NkVec3f vitesse = VitesseAngulaire(
                orientationPrecedente,
                orientation,
                dtSeconds
            );
            orientationPreditePrecedente = Extrapoler(
                orientation,
                vitesse,
                periodeEcranSec
            );
            aOrientationPredite = true;
        }

        orientationPrecedente = orientation;
        aOrientationPrecedente = true;
    }

    const double moyAvec = sommeErreurAvec / static_cast<double>(nbMesures);
    const double moySans = sommeErreurSans / static_cast<double>(nbMesures);

    std::printf(
        "avec prediction : moyenne %.3f deg, max %.3f deg, sur %llu images\n",
        moyAvec,
        maxErreurAvec,
        static_cast<unsigned long long>(nbMesures)
    );
    std::printf(
        "sans prediction : moyenne %.3f deg, max %.3f deg, sur %llu images\n",
        moySans,
        maxErreurSans,
        static_cast<unsigned long long>(nbMesures)
    );
    std::printf(
        "images immobiles : %llu\n",
        static_cast<unsigned long long>(nbImmobiles)
    );

    return 0;
}
