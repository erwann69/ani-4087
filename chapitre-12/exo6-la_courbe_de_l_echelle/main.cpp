#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::string mode;
    std::int64_t param1 = 0;
    std::int64_t param2 = 0;
    if (!(std::cin >> mode >> param1 >> param2)) {
        return 0;
    }

    const std::int64_t wRec = (mode == "SIM") ? (param1 / 2) : param1;
    const std::int64_t hRec = param2;

    std::int64_t a = 0;
    std::int64_t b = 0;
    std::int64_t t = 0;
    if (!(std::cin >> a >> b >> t)) {
        return 0;
    }

    std::int64_t n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    std::cout << "RECOMMANDE " << wRec << ' ' << hRec << '\n';

    bool aUneMeilleure = false;
    std::int64_t meilleure = 0;

    for (std::int64_t i = 0; i < n; ++i) {
        std::int64_t sBrut = 0;
        std::cin >> sBrut;

        const std::int64_t s = std::clamp<std::int64_t>(sBrut, 20, 200);
        const std::int64_t w = std::max<std::int64_t>(64, (wRec * s) / 100);
        const std::int64_t h = std::max<std::int64_t>(64, (hRec * s) / 100);
        const std::int64_t p = w * h;

        const std::int64_t coutPixels = static_cast<std::int64_t>(
            (static_cast<__int128>(b) * p) / 1000000
        );
        const std::int64_t gpu = a + coutPixels;

        const bool ok = (gpu <= t);
        if (ok && (!aUneMeilleure || s > meilleure)) {
            aUneMeilleure = true;
            meilleure = s;
        }

        std::cout << s
                  << ' ' << w
                  << ' ' << h
                  << ' ' << p
                  << ' ' << gpu
                  << ' ' << (ok ? "OK" : "TROP") << '\n';
    }

    if (aUneMeilleure) {
        std::cout << "MEILLEURE " << meilleure << '\n';
    } else {
        std::cout << "MEILLEURE AUCUNE\n";
    }

    return 0;
}
