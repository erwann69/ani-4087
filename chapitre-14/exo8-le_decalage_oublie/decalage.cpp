#include <cmath>
#include <cstdio>

namespace {

struct Vec2 {
    long long x;
    long long z;
};

const Vec2 kDroite[4] = { {1, 0}, {0, -1}, {-1, 0}, {0, 1} };

long long Quart(long long k) {
    return ((k % 4) + 4) % 4;
}

long long Abs(long long v) {
    return v < 0 ? -v : v;
}

long long DistEntiere(Vec2 auditeur, Vec2 source) {
    const long long vx = source.x - auditeur.x;
    const long long vz = source.z - auditeur.z;
    const long long d2 = vx * vx + vz * vz;
    long long d = static_cast<long long>(std::sqrt(static_cast<double>(d2)));
    while ((d + 1) * (d + 1) <= d2) {
        ++d;
    }
    while (d * d > d2) {
        --d;
    }
    return d;
}

const char* Cote(Vec2 auditeur, Vec2 source, long long k) {
    const Vec2 d = kDroite[k];
    const long long vx = source.x - auditeur.x;
    const long long vz = source.z - auditeur.z;
    const long long r = vx * d.x + vz * d.z;
    if (r > 0) {
        return "DROITE";
    }
    if (r < 0) {
        return "GAUCHE";
    }
    return "AXE";
}

}  // namespace

int main() {
    Vec2 source = {0, 0};
    if (std::scanf("%lld %lld", &source.x, &source.z) != 2) {
        return 0;
    }

    long long n = 0;
    if (std::scanf("%lld", &n) != 1) {
        return 0;
    }

    Vec2 decalage = {0, 0};
    long long ecart_max = 0;

    for (long long t = 1; t <= n; ++t) {
        long long hx = 0, hz = 0, k = 0, mx = 0, mz = 0;
        if (std::scanf("%lld %lld %lld %lld %lld", &hx, &hz, &k, &mx, &mz) != 5) {
            return 0;
        }

        decalage.x += mx;
        decalage.z += mz;
        k = Quart(k);

        const Vec2 sans = {hx, hz};
        const Vec2 avec = {hx + decalage.x, hz + decalage.z};

        const long long dist_avec = DistEntiere(avec, source);
        const long long dist_sans = DistEntiere(sans, source);
        const long long ecart = Abs(dist_avec - dist_sans);
        if (ecart > ecart_max) {
            ecart_max = ecart;
        }

        std::printf("%lld AVEC %lld %s SANS %lld %s\n",
                    t, dist_avec, Cote(avec, source, k),
                    dist_sans, Cote(sans, source, k));
    }

    std::printf("ECART_MAX %lld\n", ecart_max);
    return 0;
}
