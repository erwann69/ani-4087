#include <algorithm>
#include <cstdio>
#include <vector>

int main() {
    long long intervalle = 0;
    long long borne = 0;
    if (std::scanf("%lld %lld", &intervalle, &borne) != 2) {
        return 0;
    }

    long long n = 0;
    if (std::scanf("%lld", &n) != 1) {
        return 0;
    }

    if (n <= 0) {
        std::printf("RECUS 0\n");
        std::printf("DOUBLONS 0\n");
        std::printf("ATTENDUS 0\n");
        std::printf("PERDUS 0\n");
        std::printf("TAUX 0.00\n");
        std::printf("RAFALE 0\n");
        std::printf("SILENCE 0\n");
        std::printf("VERDICT FLUIDE\n");
        return 0;
    }

    std::vector<long long> paquets(static_cast<std::size_t>(n));
    for (long long i = 0; i < n; ++i) {
        if (std::scanf("%lld", &paquets[static_cast<std::size_t>(i)]) != 1) {
            return 0;
        }
    }

    std::sort(paquets.begin(), paquets.end());
    paquets.erase(std::unique(paquets.begin(), paquets.end()), paquets.end());

    const long long recus = static_cast<long long>(paquets.size());
    const long long doublons = n - recus;
    const long long attendus = paquets.back() - paquets.front() + 1;
    const long long perdus = attendus - recus;

    const long long taux_cent = (2 * perdus * 10000 + attendus) / (2 * attendus);

    long long rafale = 0;
    for (std::size_t i = 1; i < paquets.size(); ++i) {
        const long long trou = paquets[i] - paquets[i - 1] - 1;
        if (trou > rafale) {
            rafale = trou;
        }
    }

    const long long silence = (rafale + 1) * intervalle;
    const char* verdict = (silence > borne) ? "FIGE" : "FLUIDE";

    std::printf("RECUS %lld\n", recus);
    std::printf("DOUBLONS %lld\n", doublons);
    std::printf("ATTENDUS %lld\n", attendus);
    std::printf("PERDUS %lld\n", perdus);
    std::printf("TAUX %lld.%02lld\n", taux_cent / 100, taux_cent % 100);
    std::printf("RAFALE %lld\n", rafale);
    std::printf("SILENCE %lld\n", silence);
    std::printf("VERDICT %s\n", verdict);
    return 0;
}
