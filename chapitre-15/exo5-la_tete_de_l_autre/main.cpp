#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>

namespace {

struct Vec3 {
    double x;
    double y;
    double z;
};

struct Vec3i {
    long long x;
    long long y;
    long long z;
};

struct Quat {
    double x;
    double y;
    double z;
    double w;
};

Vec3 Cross(Vec3 p, Vec3 q) {
    return {
        p.y * q.z - p.z * q.y,
        p.z * q.x - p.x * q.z,
        p.x * q.y - p.y * q.x
    };
}

Vec3 Tourner(Vec3 v, Quat q) {
    const Vec3 u = {q.x, q.y, q.z};
    const Vec3 c1 = Cross(u, v);
    const Vec3 c2 = Cross(u, c1);
    return {
        v.x + 2.0 * q.w * c1.x + 2.0 * c2.x,
        v.y + 2.0 * q.w * c1.y + 2.0 * c2.y,
        v.z + 2.0 * q.w * c1.z + 2.0 * c2.z
    };
}

Vec3i Milliemes(Vec3 v) {
    return {
        std::llround(v.x * 1000.0),
        std::llround(v.y * 1000.0),
        std::llround(v.z * 1000.0)
    };
}

bool Egaux(Vec3i a, Vec3i b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

}  // namespace

int main() {
    std::string mode;
    if (!(std::cin >> mode)) {
        return 0;
    }

    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    const double pi = std::acos(-1.0);
    const Vec3 avant_repos = {0.0, 0.0, -1.0};
    const Vec3 haut_repos = {0.0, 1.0, 0.0};
    const bool est_wxyz = (mode == "WXYZ");
    long long erreurs = 0;

    for (long long i = 1; i <= n; ++i) {
        long long a = 0;
        long long b = 0;
        if (!(std::cin >> a >> b)) {
            return 0;
        }

        const double ha = (static_cast<double>(a) * pi / 180.0) * 0.5;
        const double hb = (static_cast<double>(b) * pi / 180.0) * 0.5;

        const Quat envoye = {
            std::cos(ha) * std::sin(hb),
            std::sin(ha) * std::cos(hb),
            -std::sin(ha) * std::sin(hb),
            std::cos(ha) * std::cos(hb)
        };

        const Quat recu = est_wxyz
            ? Quat{envoye.y, envoye.z, envoye.w, envoye.x}
            : envoye;

        const Vec3i av_env = Milliemes(Tourner(avant_repos, envoye));
        const Vec3i ha_env = Milliemes(Tourner(haut_repos, envoye));
        const Vec3i av_rec = Milliemes(Tourner(avant_repos, recu));
        const Vec3i ha_rec = Milliemes(Tourner(haut_repos, recu));

        const bool av_ok = Egaux(av_env, av_rec);
        const bool ha_ok = Egaux(ha_env, ha_rec);

        const char* verdict = "JUSTE";
        if (!av_ok) {
            verdict = "FAUX";
            ++erreurs;
        } else if (!ha_ok) {
            verdict = "RENVERSE";
            ++erreurs;
        }

        std::printf("%lld ENVOYE %lld %lld %lld %lld %lld %lld\n",
                    i, av_env.x, av_env.y, av_env.z,
                    ha_env.x, ha_env.y, ha_env.z);
        std::printf("%lld RECU %lld %lld %lld %lld %lld %lld %s\n",
                    i, av_rec.x, av_rec.y, av_rec.z,
                    ha_rec.x, ha_rec.y, ha_rec.z, verdict);
    }

    std::printf("ERREURS %lld SUR %lld\n", erreurs, n);
    return 0;
}
