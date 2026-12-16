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

float32 lireTourProgramme() {
    const char* val = std::getenv("MASALLE_TOUR");
    if (val == nullptr || val[0] == '\0') {
        return 20.0f;
    }
    char* fin = nullptr;
    const float32 lu = std::strtof(val, &fin);
    if (fin == val) {
        return 20.0f;
    }
    return lu;
}

NkVec3f VitesseAngulaire(const NkQuatf& from, const NkQuatf& to, float32 dtSeconds, float32& outDeltaW) {
    if (dtSeconds <= 0.f) {
        outDeltaW = 1.f;
        return NkVec3f(0.f, 0.f, 0.f);
    }
    NkQuatf delta = (to * from.Conjugate()).Normalized();
    outDeltaW = delta.w;
    const float32 angleRad = delta.Angle().Rad();
    if (angleRad <= 1e-6f) {
        return NkVec3f(0.f, 0.f, 0.f);
    }
    return delta.Axis() * (angleRad / dtSeconds);
}

}  // namespace

// Intégrer dans src/main.cpp de MaSalle (à partir de etapes/etape5_salle.cpp) :
// Laisser tourner MASALLE_TOUR=20 sur plus de 360 degrés et imprimer chaque image.
int main() {
    const float32 tourDegParSec = lireTourProgramme();
    const std::int64_t debutNs = nkentseu::NkChrono::Now().nanoseconds;
    std::int64_t precedentNs = debutNs;
    bool aPosePrecedente = false;

    NkQuatf orientationPrecedente = NkQuatf::Identity();
    std::uint64_t numImage = 0ULL;

    while (true) {
        const std::int64_t maintenantNs = nkentseu::NkChrono::Now().nanoseconds;
        const float64 tempsSec = static_cast<float64>(maintenantNs - debutNs) * 1e-9;
        const float32 dtSeconds = static_cast<float32>(
            static_cast<float64>(maintenantNs - precedentNs) * 1e-9
        );
        precedentNs = maintenantNs;

        const float32 lacetDeg = static_cast<float32>(tempsSec) * tourDegParSec;
        const float32 lacetRad = lacetDeg * kDegToRad;
        const float32 tangageRad = 0.0f;

        const NkMat4f rotation = NkMat4f::RotationY(NkAngle::FromRad(lacetRad)) *
                                 NkMat4f::RotationX(NkAngle::FromRad(tangageRad));
        const NkQuatf orientation = NkQuatf(rotation).Normalized();

        // Mise à jour de la caméra dans MaSalle :
        // cd.target = cd.position + orientation * NkVec3f(0.f, 0.f, -1.f);

        ++numImage;
        if (aPosePrecedente) {
            float32 deltaW = 1.0f;
            const NkVec3f vitRad = VitesseAngulaire(
                orientationPrecedente,
                orientation,
                dtSeconds,
                deltaW
            );
            const NkVec3f vitDeg = vitRad * kRadToDeg;

            std::printf(
                "image %llu : lacet = %.2f deg, vitesse = (%.2f, %.2f, %.2f) deg/s, delta.w = %.6f\n",
                static_cast<unsigned long long>(numImage),
                lacetDeg,
                vitDeg.x,
                vitDeg.y,
                vitDeg.z,
                deltaW
            );
        }

        orientationPrecedente = orientation;
        aPosePrecedente = true;

        if (lacetDeg >= 365.0f) {
            break;
        }
    }

    return 0;
}
