#include <cstdio>

namespace {

struct Vec {
    long long x;
    long long z;
};

const Vec kAvant[4] = { {0, -1}, {-1, 0}, {0, 1}, {1, 0} };
const Vec kDroite[4] = { {1, 0}, {0, -1}, {-1, 0}, {0, 1} };

long long Quart(long long k) {
    return ((k % 4) + 4) % 4;
}

// Décalage tourné de k quarts de tour (k entre 0 et 3)
Vec Tourner(Vec v, long long k) {
    if (k == 0) {
        return v;
    }
    if (k == 1) {
        return { v.z, -v.x };
    }
    if (k == 2) {
        return { -v.x, -v.z };
    }
    return { -v.z, v.x };
}

long long Abs(long long v) {
    return v < 0 ? -v : v;
}

// VU : devant la tête (F > 0) et dans l'angle de vue (|G| <= F)
bool EstVu(Vec tete, long long hk, Vec panneau) {
    const Vec v = { panneau.x - tete.x, panneau.z - tete.z };
    const long long F = v.x * kAvant[hk].x + v.z * kAvant[hk].z;
    const long long G = v.x * kDroite[hk].x + v.z * kDroite[hk].z;
    return F > 0 && Abs(G) <= F;
}

}  // namespace

int main() {
    long long mx = 0, mz = 0, bx = 0, bz = 0, tx = 0, tz = 0, ax = 0, az = 0;
    if (std::scanf("%lld %lld %lld %lld %lld %lld %lld %lld",
                   &mx, &mz, &bx, &bz, &tx, &tz, &ax, &az) != 8) {
        return 0;
    }

    long long N = 0;
    std::scanf("%lld", &N);

    long long vuMonde = 0, vuCorps = 0, vuMain = 0, vuTete = 0;

    for (long long t = 1; t <= N; ++t) {
        long long hx = 0, hz = 0, hk = 0, px = 0, pz = 0, pk = 0;
        std::scanf("%lld %lld %lld %lld %lld %lld", &hx, &hz, &hk, &px, &pz, &pk);
        hk = Quart(hk);
        pk = Quart(pk);

        const Vec tete = { hx, hz };

        // Monde : place fixe
        const Vec monde = { mx, mz };

        // Corps : suit la position de la tête, jamais son lacet
        const Vec corps = { hx + bx, hz + bz };

        // Main : position de la main, plus le décalage tourné du lacet de la main
        const Vec decalMain = Tourner({ ax, az }, pk);
        const Vec mainPanneau = { px + decalMain.x, pz + decalMain.z };

        // Tête : position de la tête, plus le décalage tourné du lacet de la tête
        const Vec decalTete = Tourner({ tx, tz }, hk);
        const Vec tetePanneau = { hx + decalTete.x, hz + decalTete.z };

        const bool vM = EstVu(tete, hk, monde);
        const bool vC = EstVu(tete, hk, corps);
        const bool vA = EstVu(tete, hk, mainPanneau);
        const bool vT = EstVu(tete, hk, tetePanneau);

        if (vM) ++vuMonde;
        if (vC) ++vuCorps;
        if (vA) ++vuMain;
        if (vT) ++vuTete;

        std::printf("%lld MONDE %lld %lld %s\n", t, monde.x, monde.z, vM ? "VU" : "HORS");
        std::printf("%lld CORPS %lld %lld %s\n", t, corps.x, corps.z, vC ? "VU" : "HORS");
        std::printf("%lld MAIN %lld %lld %s\n", t, mainPanneau.x, mainPanneau.z, vA ? "VU" : "HORS");
        std::printf("%lld TETE %lld %lld %s\n", t, tetePanneau.x, tetePanneau.z, vT ? "VU" : "HORS");
    }

    std::printf("VU MONDE %lld CORPS %lld MAIN %lld TETE %lld\n", vuMonde, vuCorps, vuMain, vuTete);
    return 0;
}
