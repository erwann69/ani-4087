#include <cmath>
#include <cstdio>
#include <vector>

namespace {

struct Pose {
    long long t;
    long long x;
    long long l;
};

long long ModPos(long long v, long long m) {
    return ((v % m) + m) % m;
}

double Ramener360(double angle) {
    double r = std::fmod(angle, 360.0);
    if (r < 0.0) {
        r += 360.0;
    }
    return r;
}

}  // namespace

int main() {
    long long n = 0;
    if (std::scanf("%lld", &n) != 1 || n < 1) {
        return 0;
    }

    std::vector<Pose> poses(static_cast<std::size_t>(n));
    for (long long i = 0; i < n; ++i) {
        Pose& p = poses[static_cast<std::size_t>(i)];
        if (std::scanf("%lld %lld %lld", &p.t, &p.x, &p.l) != 3) {
            return 0;
        }
    }

    long long m = 0;
    if (std::scanf("%lld", &m) != 1) {
        return 0;
    }

    bool a_prec = false;
    long long prec_xb = 0;
    double prec_xl = 0.0;
    double saut_brut = 0.0;
    double saut_lisse = 0.0;

    for (long long i = 0; i < m; ++i) {
        long long u = 0;
        if (std::scanf("%lld", &u) != 1) {
            return 0;
        }

        // BRUT : dernière pose reçue avec t <= u, sinon la première
        std::size_t idx_brut = 0;
        for (std::size_t j = 0; j < poses.size(); ++j) {
            if (poses[j].t <= u) {
                idx_brut = j;
            } else {
                break;
            }
        }
        const long long xb = poses[idx_brut].x;
        const long long lb = poses[idx_brut].l;

        // LISSE : interpolation linéaire + chemin le plus court pour le lacet
        double xl = 0.0;
        double ll = 0.0;
        if (u <= poses.front().t) {
            xl = static_cast<double>(poses.front().x);
            ll = static_cast<double>(poses.front().l);
        } else if (u >= poses.back().t) {
            xl = static_cast<double>(poses.back().x);
            ll = static_cast<double>(poses.back().l);
        } else {
            std::size_t idx_a = 0;
            while (idx_a + 1 < poses.size() && poses[idx_a + 1].t <= u) {
                ++idx_a;
            }
            const Pose& a = poses[idx_a];
            const Pose& b = poses[idx_a + 1];
            const double f = static_cast<double>(u - a.t) /
                             static_cast<double>(b.t - a.t);
            xl = static_cast<double>(a.x) + f * static_cast<double>(b.x - a.x);
            const long long e = ModPos(b.l - a.l + 540, 360) - 180;
            ll = Ramener360(static_cast<double>(a.l) + f * static_cast<double>(e));
        }

        if (a_prec) {
            const double sb = std::fabs(static_cast<double>(xb - prec_xb));
            const double sl = std::fabs(xl - prec_xl);
            if (sb > saut_brut) {
                saut_brut = sb;
            }
            if (sl > saut_lisse) {
                saut_lisse = sl;
            }
        }
        prec_xb = xb;
        prec_xl = xl;
        a_prec = true;

        std::printf("%lld BRUT %lld %lld LISSE %.1f %.1f\n",
                    u, xb, lb, xl, ll);
    }

    std::printf("SAUT_MAX BRUT %.1f LISSE %.1f\n", saut_brut, saut_lisse);
    return 0;
}
