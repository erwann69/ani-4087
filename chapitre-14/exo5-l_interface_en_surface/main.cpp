#include <cmath>
#include <cstdio>

int main() {
    double cx = 0.0, cy = 0.0, zp = 0.0, w = 0.0, h = 0.0;
    if (std::scanf("%lf %lf %lf %lf %lf", &cx, &cy, &zp, &w, &h) != 5) {
        return 0;
    }

    long long px = 0, py = 0;
    if (std::scanf("%lld %lld", &px, &py) != 2) {
        return 0;
    }

    long long r = 0;
    if (std::scanf("%lld", &r) != 1) {
        return 0;
    }

    long long touches = 0;

    for (long long i = 1; i <= r; ++i) {
        long long ox = 0, oy = 0, oz = 0, dx = 0, dy = 0, dz = 0;
        if (std::scanf("%lld %lld %lld %lld %lld %lld", &ox, &oy, &oz, &dx, &dy, &dz) != 6) {
            return 0;
        }

        if (oz <= zp) {
            std::printf("%lld DOS\n", i);
        } else if (dz == 0) {
            std::printf("%lld PARALLELE\n", i);
        } else if (dz > 0) {
            std::printf("%lld OPPOSE\n", i);
        } else {
            const double dox = static_cast<double>(ox);
            const double doy = static_cast<double>(oy);
            const double doz = static_cast<double>(oz);
            const double ddx = static_cast<double>(dx);
            const double ddy = static_cast<double>(dy);
            const double ddz = static_cast<double>(dz);

            const double t = (zp - doz) / ddz;
            const double x = dox + t * ddx;
            const double y = doy + t * ddy;

            const double u = (x - (cx - w * 0.5)) / w;
            const double v = ((cy + h * 0.5) - y) / h;

            if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
                std::printf("%lld HORS\n", i);
            } else {
                const long long col = static_cast<long long>(
                    std::floor(u * static_cast<double>(px)));
                const long long lig = static_cast<long long>(
                    std::floor(v * static_cast<double>(py)));
                std::printf("%lld PIXEL %lld %lld\n", i, col, lig);
                ++touches;
            }
        }
    }

    std::printf("TOUCHES %lld SUR %lld\n", touches, r);
    return 0;
}
