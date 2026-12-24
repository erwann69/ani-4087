#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace {

struct Vec2 {
    long long x;
    long long z;
};

const Vec2 kAvant[4] = { {0, -1}, {-1, 0}, {0, 1}, {1, 0} };
const Vec2 kDroite[4] = { {1, 0}, {0, -1}, {-1, 0}, {0, 1} };

long long Quart(long long k) {
    return ((k % 4) + 4) % 4;
}

long long Abs(long long v) {
    return v < 0 ? -v : v;
}

}  // namespace

int main() {
    long long m = 0;
    std::string mode;
    if (!(std::cin >> m >> mode)) {
        return 0;
    }

    long long ex = 0;
    long long ey = 0;
    long long ez = 0;
    if (!(std::cin >> ex >> ey >> ez)) {
        return 0;
    }

    long long c = 0;
    if (!(std::cin >> c) || c < 1) {
        return 0;
    }

    std::vector<std::string> couleurs(static_cast<std::size_t>(c));
    for (long long i = 0; i < c; ++i) {
        if (!(std::cin >> couleurs[static_cast<std::size_t>(i)])) {
            return 0;
        }
    }

    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    const bool filtre = (mode == "FILTRE");
    std::map<long long, std::size_t> rang_par_id;
    long long dessines = 0;
    bool ecran_uni = false;

    for (long long i = 0; i < n; ++i) {
        long long id = 0;
        long long hx = 0;
        long long hy = 0;
        long long hz = 0;
        long long k = 0;
        if (!(std::cin >> id >> hx >> hy >> hz >> k)) {
            return 0;
        }

        if (filtre && id == m) {
            std::printf("%lld SOI IGNORE\n", id);
            continue;
        }

        if (rang_par_id.find(id) == rang_par_id.end()) {
            const std::size_t rang = rang_par_id.size();
            rang_par_id[id] = rang % static_cast<std::size_t>(c);
        }
        const std::string& couleur = couleurs[rang_par_id[id]];

        const long long q = Quart(k);
        const Vec2 av = kAvant[q];
        const Vec2 dr = kDroite[q];

        const long long rx = hx + 100 * av.x;
        const long long ry = hy;
        const long long rz = hz + 100 * av.z;

        const long long vx = ex - hx;
        const long long vy = ey - hy;
        const long long vz = ez - hz;
        const long long g = vx * dr.x + vz * dr.z;
        const long long f = vx * av.x + vz * av.z;

        if (Abs(g) < 90 && Abs(vy) < 110 && Abs(f) < 100) {
            ecran_uni = true;
        }

        ++dessines;
        std::printf("%lld COULEUR %s REGARD %lld %lld %lld\n",
                    id, couleur.c_str(), rx, ry, rz);
    }

    std::printf("DESSINES %lld CUBES %lld\n", dessines, 3 * dessines);
    std::printf("ECRAN %s\n", ecran_uni ? "UNI" : "NORMAL");
    return 0;
}
