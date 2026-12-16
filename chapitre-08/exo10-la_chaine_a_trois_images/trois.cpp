#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::int64_t kScenarios = 0;
    if (!(std::cin >> kScenarios) || kScenarios < 0) {
        kScenarios = 0;
    }

    for (std::int64_t s = 0; s < kScenarios; ++s) {
        std::int64_t n = 0;
        std::int64_t l = 0;
        std::int64_t tCount = 0;
        if (!(std::cin >> n >> l >> tCount)) {
            break;
        }

        if (n <= 0) {
            n = 1;
        }
        if (l < 0) {
            l = 0;
        }
        if (tCount < 0) {
            tCount = 0;
        }

        const std::size_t nbTrames = static_cast<std::size_t>(tCount);
        std::vector<std::int64_t> imagesPeintes(nbTrames, 0);
        std::int64_t conflits = 0;

        for (std::int64_t u = 1; u <= tCount; ++u) {
            const std::size_t idx = static_cast<std::size_t>(u - 1);
            const std::int64_t img = (u - 1) % n;
            imagesPeintes[idx] = img;

            bool enConflit = false;
            const std::int64_t debutFenetre = (u - l > 1) ? (u - l) : 1;
            for (std::int64_t prev = u - 1; prev >= debutFenetre; --prev) {
                const std::size_t prevIdx = static_cast<std::size_t>(prev - 1);
                if (imagesPeintes[prevIdx] == img) {
                    enConflit = true;
                    break;
                }
            }

            if (enConflit) {
                ++conflits;
            }
        }

        std::cout << "CIBLES " << n << ' ' << l;
        for (std::size_t i = 0; i < nbTrames; ++i) {
            std::cout << ' ' << imagesPeintes[i];
        }
        std::cout << '\n';

        std::cout << "CONFLITS " << n << ' ' << l << ' ' << conflits << '\n';
    }

    return 0;
}
