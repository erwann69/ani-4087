#include <cmath>
#include <cstdio>

int main() {
    long long L = 0, C = 0;
    if (std::scanf("%lld %lld", &L, &C) != 2) {
        return 0;
    }

    const double kPi = std::acos(-1.0);
    const double D = (double)L / (double)C;  // pixels par degré, sans division entière

    long long N = 0;
    std::scanf("%lld", &N);

    long long lisibles = 0;
    for (long long i = 0; i < N; ++i) {
        long long h = 0, d = 0;
        std::scanf("%lld %lld", &h, &d);

        // Angle couvert par la lettre, converti en degrés (atan travaille en radians)
        const double aDeg = 2.0 * std::atan((double)h / (2.0 * (double)d)) * 180.0 / kPi;
        const double p = aDeg * D;  // jugé sur la valeur non arrondie

        const char *verdict;
        if (p < 12.0) {
            verdict = "ILLISIBLE";
        } else if (p < 20.0) {
            verdict = "PENIBLE";
        } else {
            verdict = "LISIBLE";
            ++lisibles;
        }

        // Hauteur qui couvre exactement 20 pixels : A = 20 / D degrés
        const double A = 20.0 / D;
        const double m = 2.0 * (double)d * std::tan((A / 2.0) * kPi / 180.0);
        const long long mSup = (long long)std::ceil(m);  // arrondi à l'entier supérieur

        std::printf("%lld %lld %.1f %s %lld\n", h, d, p, verdict, mSup);
    }

    std::printf("LISIBLES %lld SUR %lld\n", lisibles, N);
    return 0;
}
