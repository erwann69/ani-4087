#include <cstdio>

namespace {

// Pas de rotation : la moitié de l'écart, tronquée vers zéro, et au moins 1 en valeur absolue.
long long Pas(long long ecart) {
    long long pas = ecart / 2;
    if (pas == 0 && ecart != 0) {
        pas = (ecart > 0) ? 1 : -1;
    }
    return pas;
}

long long ValeurAbsolue(long long v) {
    return v < 0 ? -v : v;
}

}  // namespace

int main() {
    long long A = 0, T = 0, K = 0;
    if (std::scanf("%lld %lld %lld", &A, &T, &K) != 3) {
        return 0;
    }

    long long lacetM = 0, lacetT = 0;
    long long ecartM = A;
    long long ecartT = A;
    long long lectureM = -1, lectureT = -1;

    for (long long i = 0; i <= K; ++i) {
        if (i > 0) {
            // Monde : le compteur reste fixe, l'écart dépend du lacet
            lacetM += Pas(ecartM);
            ecartM = A - lacetM;

            // Tête : l'écart vaut toujours A, il ne fond jamais
            lacetT += Pas(ecartT);
            ecartT = A;
        }

        if (lectureM < 0 && ValeurAbsolue(ecartM) <= T) {
            lectureM = i;
        }
        if (lectureT < 0 && ValeurAbsolue(ecartT) <= T) {
            lectureT = i;
        }

        std::printf("%lld %lld %lld %lld %lld\n", i, lacetM, ecartM, lacetT, ecartT);
    }

    if (lectureM >= 0) {
        std::printf("MONDE LU %lld\n", lectureM);
    } else {
        std::printf("MONDE JAMAIS\n");
    }

    if (lectureT >= 0) {
        std::printf("TETE LU %lld\n", lectureT);
    } else {
        std::printf("TETE JAMAIS\n");
    }

    return 0;
}
