#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Source {
    std::string nom;
    long long x;
    long long z;
    bool trouve;
    long long lacet_trouve;
};

}  // namespace

int main() {
    long long ax = 0;
    long long az = 0;
    if (!(std::cin >> ax >> az)) {
        return 0;
    }

    long long s = 0;
    if (!(std::cin >> s)) {
        return 0;
    }

    std::vector<Source> sources(static_cast<std::size_t>(s));
    for (std::size_t i = 0; i < sources.size(); ++i) {
        if (!(std::cin >> sources[i].nom >> sources[i].x >> sources[i].z)) {
            return 0;
        }
        sources[i].trouve = false;
        sources[i].lacet_trouve = 0;
    }

    long long l = 0;
    if (!(std::cin >> l)) {
        return 0;
    }

    std::vector<long long> lacets(static_cast<std::size_t>(l));
    for (std::size_t i = 0; i < lacets.size(); ++i) {
        if (!(std::cin >> lacets[i])) {
            return 0;
        }
    }

    const double pi = std::acos(-1.0);

    for (long long lacet : lacets) {
        const double r = static_cast<double>(lacet) * pi / 180.0;
        const double droite_x = std::cos(r);
        const double droite_z = -std::sin(r);
        const double avant_x = -std::sin(r);
        const double avant_z = -std::cos(r);

        for (Source& src : sources) {
            const double vx = static_cast<double>(src.x - ax) / 1000.0;
            const double vz = static_cast<double>(src.z - az) / 1000.0;
            const double dist = std::sqrt(vx * vx + vz * vz);
            const double c = (vx * droite_x + vz * droite_z) / dist;
            const double denom = (dist > 1.0) ? dist : 1.0;
            const double att = 1.0 / denom;

            double g = att * (1.0 - c) / 2.0;
            double d = att * (1.0 + c) / 2.0;
            if (g < 0.0) {
                g = 0.0;
            }
            if (d < 0.0) {
                d = 0.0;
            }

            const char* verdict = "";
            if (d > 1.3 * g) {
                verdict = "A_DROITE";
            } else if (g > 1.3 * d) {
                verdict = "A_GAUCHE";
            } else {
                const double dot_avant = vx * avant_x + vz * avant_z;
                if (dot_avant > 0.0) {
                    verdict = "AMBIGU_DEVANT";
                    if (!src.trouve) {
                        src.trouve = true;
                        src.lacet_trouve = lacet;
                    }
                } else {
                    verdict = "AMBIGU_DERRIERE";
                }
            }

            std::printf("%lld %s %.3f %.3f %s\n",
                        lacet, src.nom.c_str(), g, d, verdict);
        }
    }

    for (const Source& src : sources) {
        if (src.trouve) {
            std::printf("%s TROUVE %lld\n",
                        src.nom.c_str(), src.lacet_trouve);
        } else {
            std::printf("%s PAS_TROUVE\n", src.nom.c_str());
        }
    }

    return 0;
}
