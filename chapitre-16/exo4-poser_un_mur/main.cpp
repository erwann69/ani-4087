#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace {

struct Mur {
    long long id;
    long long x1;
    long long z1;
    long long x2;
    long long z2;
};

}  // namespace

int main() {
    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::map<long long, Mur> lieu;
    std::vector<Mur> faites;
    std::vector<Mur> defaites;

    long long prev_b = 0;
    long long start_x = 0;
    long long start_z = 0;
    long long cur_x = 0;
    long long cur_z = 0;
    long long prochain_id = 1;

    for (long long t = 1; t <= n; ++t) {
        std::string tok;
        if (!(std::cin >> tok)) {
            return 0;
        }

        const char* phase = "";
        if (tok == "ANNULER") {
            if (faites.empty()) {
                phase = "REFUSE";
            } else {
                const Mur m = faites.back();
                faites.pop_back();
                lieu.erase(m.id);
                defaites.push_back(m);
                phase = "ANNULE";
            }
        } else if (tok == "REFAIRE") {
            if (defaites.empty()) {
                phase = "REFUSE";
            } else {
                const Mur m = defaites.back();
                defaites.pop_back();
                lieu[m.id] = m;
                faites.push_back(m);
                phase = "REFAIT";
            }
        } else {
            const long long b = std::stoll(tok);
            long long x = 0;
            long long z = 0;
            if (!(std::cin >> x >> z)) {
                return 0;
            }

            if (b == 1 && prev_b == 0) {
                start_x = x;
                start_z = z;
                cur_x = x;
                cur_z = z;
                phase = "DEBUT";
            } else if (b == 1 && prev_b == 1) {
                cur_x = x;
                cur_z = z;
                phase = "APERCU";
            } else if (b == 0 && prev_b == 1) {
                const long long dx = cur_x - start_x;
                const long long dz = cur_z - start_z;
                if (dx * dx + dz * dz < 100) {
                    phase = "TROP_COURT";
                } else {
                    const Mur m = {prochain_id++, start_x, start_z, cur_x, cur_z};
                    lieu[m.id] = m;
                    faites.push_back(m);
                    defaites.clear();
                    phase = "POSE";
                }
            } else {
                phase = "VISEE";
            }
            prev_b = b;
        }

        std::printf("%lld %s %zu %zu %zu\n",
                    t, phase, lieu.size(), faites.size(), defaites.size());
    }

    if (lieu.empty()) {
        std::printf("AUCUN\n");
    } else {
        for (const auto& entry : lieu) {
            const Mur& m = entry.second;
            std::printf("MUR %lld %lld %lld %lld %lld\n",
                        m.id, m.x1, m.z1, m.x2, m.z2);
        }
    }

    return 0;
}
