#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

namespace {

struct Zone {
    std::string nom;
    long long x;
    long long z;
    long long r;
    long long d;
    bool armee;
    bool etait_dedans;
};

}  // namespace

int main() {
    long long nb_zones = 0;
    long long marge = 0;
    if (!(std::cin >> nb_zones >> marge)) {
        return 0;
    }

    std::vector<Zone> zones(static_cast<std::size_t>(nb_zones));
    for (long long i = 0; i < nb_zones; ++i) {
        Zone& z = zones[static_cast<std::size_t>(i)];
        if (!(std::cin >> z.nom >> z.x >> z.z >> z.r >> z.d)) {
            return 0;
        }
        z.armee = true;
        z.etait_dedans = false;
    }

    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::queue<std::size_t> file;
    bool en_cours = false;
    std::size_t zone_en_cours = 0;
    long long fin = 0;
    long long declenches = 0;
    long long sans_marge = 0;

    for (long long i = 0; i < n; ++i) {
        long long t = 0;
        long long vx = 0;
        long long vz = 0;
        if (!(std::cin >> t >> vx >> vz)) {
            return 0;
        }

        if (en_cours && fin <= t) {
            std::printf("%lld FIN %s\n", t, zones[zone_en_cours].nom.c_str());
            en_cours = false;
            if (!file.empty()) {
                zone_en_cours = file.front();
                file.pop();
                fin = t + zones[zone_en_cours].d;
                en_cours = true;
                std::printf("%lld DEBUT %s\n", t, zones[zone_en_cours].nom.c_str());
            }
        }

        for (std::size_t j = 0; j < zones.size(); ++j) {
            Zone& z = zones[j];
            const long long dx = vx - z.x;
            const long long dz = vz - z.z;
            const long long d2 = dx * dx + dz * dz;
            const long long r_loin = z.r + marge;
            const bool dedans = (d2 <= z.r * z.r);
            const bool loin = (d2 > r_loin * r_loin);

            if (dedans && !z.etait_dedans) {
                ++sans_marge;
            }
            z.etait_dedans = dedans;

            if (z.armee && dedans) {
                z.armee = false;
                ++declenches;
                if (!en_cours) {
                    zone_en_cours = j;
                    fin = t + z.d;
                    en_cours = true;
                    std::printf("%lld DEBUT %s\n", t, z.nom.c_str());
                } else {
                    file.push(j);
                    std::printf("%lld ATTENTE %s\n", t, z.nom.c_str());
                }
            } else if (!z.armee && loin) {
                z.armee = true;
            }
        }
    }

    std::printf("DECLENCHES %lld SANS_MARGE %lld EN_ATTENTE %zu\n",
                declenches, sans_marge, file.size());
    return 0;
}
