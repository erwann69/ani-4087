#include <cmath>
#include <cstdio>

int main() {
    long long L = 0, C = 0;
    if (std::scanf("%lld %lld", &L, &C) != 2) {
        return 0;
    }

    const double kPi = std::acos(-1.0);
    const double D = (double)L / (double)C;

    long long px = 0, pz = 0, nx = 0, nz = 0, h = 0;
    std::scanf("%lld %lld %lld %lld %lld", &px, &pz, &nx, &nz, &h);

    long long P = 0;
    std::scanf("%lld", &P);

    long long lisibles = 0;
    double maxD = -1.0;

    for (long long i = 1; i <= P; ++i) {
        long long x = 0, z = 0;
        std::scanf("%lld %lld", &x, &z);

        const long long vx = x - px;
        const long long vz = z - pz;

        // Produit scalaire : négatif ou nul, le visiteur est derrière le panneau ou dans son plan
        if (vx * nx + vz * nz <= 0) {
            std::printf("%lld DOS\n", i);
            continue;
        }

        // Comparaison des carrés en entiers : 500 mm = 250000 mm²
        const long long d2 = vx * vx + vz * vz;
        const double d = std::sqrt((double)d2);
        if (d2 < 250000) {
            std::printf("%lld %lld TROP_PRES\n", i, std::llround(d));
            continue;
        }

        const double aDeg = 2.0 * std::atan((double)h / (2.0 * d)) * 180.0 / kPi;
        const double p = aDeg * D;

        const char *verdict = "LISIBLE";
        if (p < 12.0) {
            verdict = "ILLISIBLE";
        } else if (p < 20.0) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }

        // Toute position valide compte pour HAUTEUR_MIN, lisible ou non
        if (d > maxD) {
            maxD = d;
        }

        std::printf("%lld %lld %.1f %s\n", i, std::llround(d), p, verdict);
    }

    std::printf("LISIBLE %lld SUR %lld\n", lisibles, P);

    if (maxD < 0.0) {
        std::printf("HAUTEUR_MIN AUCUNE\n");
    } else {
        const double A = 20.0 / D;
        const double m = 2.0 * maxD * std::tan((A / 2.0) * kPi / 180.0);
        std::printf("HAUTEUR_MIN %lld\n", (long long)std::ceil(m));
    }

    return 0;
}
