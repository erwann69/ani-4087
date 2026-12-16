#include "NKMath/NkQuat.h"

#include <cmath>
#include <cstdint>
#include <cstdio>

namespace {

constexpr double kPi = 3.14159265358979323846;

double Lacet(double t, double amplitude, double duree) {
    if (t <= 0.0) {
        return 0.0;
    }
    if (t >= duree) {
        return amplitude;
    }
    return amplitude * 0.5 * (1.0 - std::cos(kPi * t / duree));
}

NkQuatf PoseDepuisLacet(double lacetDeg) {
    return NkQuatf::RotateY(NkAngle(static_cast<float32>(lacetDeg))).Normalized();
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

double AngleErreurDeg(const NkQuatf& a, const NkQuatf& b) {
    NkQuatf diff = (b * a.Conjugate()).Normalized();
    if (diff.w < 0.f) {
        diff = NkQuatf(-diff.x, -diff.y, -diff.z, -diff.w);
    }
    return static_cast<double>(diff.Angle().Deg());
}

void EvaluerGeste(const char* etiquette, double amplitudeDeg, double dureeSec) {
    constexpr double hz = 72.0;
    constexpr double periodeSec = 1.0 / hz;
    const float32 dtFloat = static_cast<float32>(periodeSec);

    double sommeAvec = 0.0;
    double sommeSans = 0.0;
    std::int64_t nbEchantillons = 0;

    for (std::int64_t k = 0; static_cast<double>(k) * periodeSec < dureeSec; ++k) {
        const double tPrev = static_cast<double>(k - 1) * periodeSec;
        const double tCurr = static_cast<double>(k) * periodeSec;
        const double tNext = static_cast<double>(k + 1) * periodeSec;

        const NkQuatf posePrev = PoseDepuisLacet(Lacet(tPrev, amplitudeDeg, dureeSec));
        const NkQuatf poseCurr = PoseDepuisLacet(Lacet(tCurr, amplitudeDeg, dureeSec));
        const NkQuatf poseVraieNext = PoseDepuisLacet(Lacet(tNext, amplitudeDeg, dureeSec));

        const NkVec3f vitesse = VitesseAngulaire(posePrev, poseCurr, dtFloat);
        const NkQuatf posePrediteNext = Extrapoler(poseCurr, vitesse, dtFloat);

        sommeAvec += AngleErreurDeg(posePrediteNext, poseVraieNext);
        sommeSans += AngleErreurDeg(poseCurr, poseVraieNext);
        ++nbEchantillons;
    }

    const double moyAvec = (nbEchantillons > 0)
        ? (sommeAvec / static_cast<double>(nbEchantillons))
        : 0.0;
    const double moySans = (nbEchantillons > 0)
        ? (sommeSans / static_cast<double>(nbEchantillons))
        : 0.0;
    const double rapport = (moyAvec > 1e-12) ? (moySans / moyAvec) : 0.0;

    std::printf(
        "%s (%.0f deg en %.0f ms) : avec %.3f deg, sans %.3f deg, rapport %.2f\n",
        etiquette,
        amplitudeDeg,
        dureeSec * 1000.0,
        moyAvec,
        moySans,
        rapport
    );
}

}  // namespace

// Intégrer dans src/main.cpp de MaSalle (à partir de etapes/etape5_salle.cpp) :
// Appeler EvaluerGeste au démarrage avant l'ouverture de la fenêtre.
int main() {
    EvaluerGeste("rapide", 90.0, 0.400);
    EvaluerGeste("lent", 30.0, 1.000);
    EvaluerGeste("demi-tour", 180.0, 0.300);
    return 0;
}
