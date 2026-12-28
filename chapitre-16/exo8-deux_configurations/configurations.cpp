#include <cstdio>

namespace {

void AfficherRapport(const char* etiquette, long long num, long long den) {
    if (den == 0) {
        std::printf("%s 0.00\n", etiquette);
        return;
    }
    const long long centiemes = (2 * num * 100 + den) / (2 * den);
    std::printf("%s %lld.%02lld\n", etiquette, centiemes / 100, centiemes % 100);
}

}  // namespace

int main() {
    long long f = 0;
    if (std::scanf("%lld", &f) != 1) {
        return 0;
    }

    long long sd = 0;
    long long sr = 0;
    if (std::scanf("%lld %lld", &sd, &sr) != 2) {
        return 0;
    }

    long long td = 0;
    long long tr = 0;
    if (std::scanf("%lld %lld", &td, &tr) != 2) {
        return 0;
    }

    long long n = 0;
    if (std::scanf("%lld", &n) != 1) {
        return 0;
    }

    long long sum_d = 0;
    long long sum_r = 0;
    long long fausses_alertes = 0;
    long long vrais_problemes = 0;

    for (long long i = 1; i <= n; ++i) {
        long long d = 0;
        long long r = 0;
        if (std::scanf("%lld %lld", &d, &r) != 2) {
            return 0;
        }

        sum_d += d;
        sum_r += r;

        const bool ok_d = (d * f <= 10000);
        const bool ok_r = (r * f <= 10000);

        const char* verdict = "RIEN";
        if (ok_d && ok_r) {
            verdict = "RIEN";
        } else if (!ok_d && ok_r) {
            verdict = "FAUSSE_ALERTE";
            ++fausses_alertes;
        } else if (!ok_d && !ok_r) {
            verdict = "VRAI_PROBLEME";
            ++vrais_problemes;
        } else {
            verdict = "A_VERIFIER";
            ++vrais_problemes;
        }

        std::printf("%lld %s %s %s\n",
                    i, ok_d ? "OK" : "TROP", ok_r ? "OK" : "TROP", verdict);
    }

    AfficherRapport("TAILLE", sd, sr);
    AfficherRapport("DEMARRAGE", td, tr);
    if (n > 0) {
        AfficherRapport("IMAGE", sum_d, sum_r);
    }

    std::printf("FAUSSES_ALERTES %lld VRAIS_PROBLEMES %lld\n",
                fausses_alertes, vrais_problemes);
    return 0;
}
