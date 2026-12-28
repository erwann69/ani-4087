#include <cstdio>
#include <iostream>
#include <string>

int main() {
    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    const long long seuil = 102400;
    long long total = 0;
    long long gain = 0;
    long long listes = 0;

    for (long long i = 0; i < n; ++i) {
        std::string chemin;
        long long octets = 0;
        std::string type;
        if (!(std::cin >> chemin >> octets >> type)) {
            return 0;
        }

        total += octets;

        if (type == "TEXTURE") {
            long long livree = 0;
            long long employee = 0;
            if (!(std::cin >> livree >> employee)) {
                return 0;
            }
            if (octets > seuil) {
                ++listes;
                if (livree > employee) {
                    const long long ratio = livree / employee;
                    const long long r = ratio * ratio;
                    gain += octets - (octets / r);
                    std::printf("%s %lld REDUIRE %lld\n",
                                chemin.c_str(), octets, r);
                } else {
                    std::printf("%s %lld NECESSAIRE\n",
                                chemin.c_str(), octets);
                }
            }
        } else if (type == "EXECUTABLE") {
            std::string config;
            if (!(std::cin >> config)) {
                return 0;
            }
            if (octets > seuil) {
                ++listes;
                const char* verdict = (config == "Release")
                    ? "NECESSAIRE"
                    : "REFAIRE_EN_RELEASE";
                std::printf("%s %lld %s\n",
                            chemin.c_str(), octets, verdict);
            }
        } else {
            if (octets > seuil) {
                ++listes;
                std::printf("%s %lld A_JUSTIFIER\n",
                            chemin.c_str(), octets);
            }
        }
    }

    if (listes == 0) {
        std::printf("AUCUN\n");
    }

    const long long apres = total - gain;
    std::printf("TOTAL %lld\n", total);
    std::printf("GAIN %lld\n", gain);
    std::printf("APRES %lld\n", apres);
    return 0;
}
