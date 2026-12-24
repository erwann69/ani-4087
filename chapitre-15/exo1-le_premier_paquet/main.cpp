#include <cstdint>
#include <cstdio>

namespace {

std::uint32_t LireU32BigEndian(const unsigned int b[4]) {
    return (static_cast<std::uint32_t>(b[0]) << 24) |
           (static_cast<std::uint32_t>(b[1]) << 16) |
           (static_cast<std::uint32_t>(b[2]) << 8) |
           static_cast<std::uint32_t>(b[3]);
}

}  // namespace

int main() {
    std::uint32_t mon_id = 0;
    if (std::scanf("%u", &mon_id) != 1) {
        return 0;
    }

    long long nb_paquets = 0;
    if (std::scanf("%lld", &nb_paquets) != 1) {
        return 0;
    }

    long long recus = 0;
    long long soi = 0;
    long long invalides = 0;

    for (long long i = 1; i <= nb_paquets; ++i) {
        long long n = 0;
        if (std::scanf("%lld", &n) != 1) {
            return 0;
        }

        unsigned int octets[8] = {0};
        for (long long j = 0; j < n; ++j) {
            unsigned int val = 0;
            if (std::scanf("%x", &val) != 1) {
                return 0;
            }
            if (j < 8) {
                octets[j] = val;
            }
        }

        if (n != 8) {
            std::printf("%lld INVALIDE\n", i);
            ++invalides;
        } else {
            const std::uint32_t id = LireU32BigEndian(octets);
            const std::uint32_t compteur = LireU32BigEndian(octets + 4);
            if (id == mon_id) {
                std::printf("%lld SOI\n", i);
                ++soi;
            } else {
                std::printf("%lld %u %u\n", i, id, compteur);
                ++recus;
            }
        }
    }

    std::printf("RECUS %lld SOI %lld INVALIDES %lld\n", recus, soi, invalides);
    return 0;
}
