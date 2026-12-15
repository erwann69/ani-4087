#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

namespace {

struct Point {
    long long x;
    long long z;
};

struct Segment {
    Point a;
    Point b;
};

long long Abs(long long v) {
    return v < 0 ? -v : v;
}

long long Orientation(Point a, Point b, Point c) {
    const long long val = (b.x - a.x) * (c.z - a.z) - (b.z - a.z) * (c.x - a.x);
    if (val > 0) {
        return 1;
    }
    if (val < 0) {
        return -1;
    }
    return 0;
}

bool SurSegment(Point a, Point b, Point p) {
    return p.x >= std::min(a.x, b.x) && p.x <= std::max(a.x, b.x) &&
           p.z >= std::min(a.z, b.z) && p.z <= std::max(a.z, b.z);
}

bool Coupent(Point a, Point b, Point c, Point d) {
    const long long o1 = Orientation(a, b, c);
    const long long o2 = Orientation(a, b, d);
    const long long o3 = Orientation(c, d, a);
    const long long o4 = Orientation(c, d, b);

    if (o1 != o2 && o3 != o4) {
        return true;
    }
    if (o1 == 0 && SurSegment(a, b, c)) {
        return true;
    }
    if (o2 == 0 && SurSegment(a, b, d)) {
        return true;
    }
    if (o3 == 0 && SurSegment(c, d, a)) {
        return true;
    }
    if (o4 == 0 && SurSegment(c, d, b)) {
        return true;
    }
    return false;
}

bool EstBloque(Point auditeur, Point cible, const std::vector<Segment>& murs) {
    for (const Segment& mur : murs) {
        if (Coupent(auditeur, cible, mur.a, mur.b)) {
            return true;
        }
    }
    return false;
}

}  // namespace

int main() {
    long long e = 0, sx = 0, sz = 0;
    if (std::scanf("%lld %lld %lld", &e, &sx, &sz) != 3) {
        return 0;
    }

    long long w = 0;
    if (std::scanf("%lld", &w) != 1) {
        return 0;
    }

    std::vector<Segment> murs(static_cast<std::size_t>(w));
    for (long long i = 0; i < w; ++i) {
        Segment& m = murs[static_cast<std::size_t>(i)];
        if (std::scanf("%lld %lld %lld %lld", &m.a.x, &m.a.z, &m.b.x, &m.b.z) != 4) {
            return 0;
        }
    }

    long long n = 0;
    if (std::scanf("%lld", &n) != 1) {
        return 0;
    }

    const Point cibles[3] = {
        {sx, sz},
        {sx + e, sz},
        {sx, sz + e}
    };

    long long prev_v1 = 0;
    long long prev_v3 = 0;
    long long s1 = 0;
    long long s3 = 0;

    for (long long i = 1; i <= n; ++i) {
        Point auditeur = {0, 0};
        if (std::scanf("%lld %lld", &auditeur.x, &auditeur.z) != 2) {
            return 0;
        }

        const long long r1 = EstBloque(auditeur, cibles[0], murs) ? 1 : 0;
        const long long r2 = EstBloque(auditeur, cibles[1], murs) ? 1 : 0;
        const long long r3 = EstBloque(auditeur, cibles[2], murs) ? 1 : 0;

        const long long b1 = r1;
        const long long b3 = r1 + r2 + r3;

        const long long v1 = 1000 - 700 * b1;
        const long long c1 = 1000 - 900 * b1;

        const long long v3 = std::llround(1000.0 - 700.0 * static_cast<double>(b3) / 3.0);
        const long long c3 = 1000 - 300 * b3;

        if (i > 1) {
            const long long d1 = Abs(v1 - prev_v1);
            const long long d3 = Abs(v3 - prev_v3);
            if (d1 > s1) {
                s1 = d1;
            }
            if (d3 > s3) {
                s3 = d3;
            }
        }
        prev_v1 = v1;
        prev_v3 = v3;

        std::printf("%lld UN %lld %lld %lld TROIS %lld %lld %lld\n",
                    i, b1, v1, c1, b3, v3, c3);
    }

    std::printf("SAUT_MAX UN %lld TROIS %lld\n", s1, s3);
    return 0;
}
