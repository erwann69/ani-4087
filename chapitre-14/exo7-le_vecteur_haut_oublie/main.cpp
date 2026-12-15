#include <cstdio>

namespace {

struct Vec3 {
    long long x;
    long long y;
    long long z;
};

long long Dot(Vec3 a, Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 Cross(Vec3 a, Vec3 b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

bool EstNul(Vec3 v) {
    return v.x == 0 && v.y == 0 && v.z == 0;
}

}  // namespace

int main() {
    long long n = 0;
    if (std::scanf("%lld", &n) != 1) {
        return 0;
    }

    long long incomplets = 0;

    for (long long i = 1; i <= n; ++i) {
        Vec3 f = {0, 0, 0};
        Vec3 u = {0, 0, 0};
        Vec3 s = {0, 0, 0};
        if (std::scanf("%lld %lld %lld %lld %lld %lld %lld %lld %lld",
                       &f.x, &f.y, &f.z, &u.x, &u.y, &u.z, &s.x, &s.y, &s.z) != 9) {
            return 0;
        }

        const Vec3 r = Cross(f, u);
        const bool r_nul = EstNul(r);
        const bool u_nul = EstNul(u);

        const char* cote = "MILIEU";
        if (r_nul) {
            cote = "SANS_DROITE";
        } else {
            const long long rv = Dot(s, r);
            if (rv > 0) {
                cote = "DROITE";
            } else if (rv < 0) {
                cote = "GAUCHE";
            }
        }

        const char* haut = "NIVEAU";
        if (u_nul) {
            haut = "INCONNU";
        } else {
            const long long uv = Dot(s, u);
            if (uv > 0) {
                haut = "DESSUS";
            } else if (uv < 0) {
                haut = "DESSOUS";
            }
        }

        const long long fv = Dot(s, f);
        const char* avant = "TRAVERS";
        if (fv > 0) {
            avant = "DEVANT";
        } else if (fv < 0) {
            avant = "DERRIERE";
        }

        if (r_nul || u_nul) {
            ++incomplets;
        }

        std::printf("%lld %s %s %s\n", i, cote, haut, avant);
    }

    std::printf("INCOMPLETS %lld SUR %lld\n", incomplets, n);
    return 0;
}
