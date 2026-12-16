#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct Dimension {
    std::int64_t w = 0;
    std::int64_t h = 0;
};

int main() {
    std::int64_t l = 0;
    std::int64_t h = 0;
    std::int64_t f = 0;
    std::int64_t n = 0;
    if (!(std::cin >> l >> h >> f >> n)) {
        return 0;
    }

    if (f <= 0) {
        f = 1;
    }
    if (n < 0) {
        n = 0;
    }

    bool offscreenAllume = false;
    std::vector<Dimension> cibles;
    std::size_t cibleCourante = 0;
    std::int64_t zoneW = l;
    std::int64_t zoneH = h;

    std::vector<bool> tamponBloque(static_cast<std::size_t>(f), false);
    std::int64_t numImage = 0;
    std::int64_t imagesAffichees = 0;
    bool bloque = false;

    for (std::int64_t i = 0; i < n; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "allume") {
            std::string nom;
            std::cin >> nom;
            if (!bloque && nom == "OFFSCREEN") {
                offscreenAllume = true;
            }
        } else if (ordre == "cible") {
            std::int64_t w = 0;
            std::int64_t ch = 0;
            std::cin >> w >> ch;
            if (!bloque) {
                if (!offscreenAllume) {
                    std::cout << "CIBLE NULLE\n";
                } else {
                    cibles.push_back({w, ch});
                    std::cout << "CIBLE " << cibles.size()
                              << ' ' << w << ' ' << ch << '\n';
                }
            }
        } else if (ordre == "vers") {
            std::int64_t k = 0;
            std::cin >> k;
            if (!bloque) {
                if (k >= 0 && static_cast<std::size_t>(k) <= cibles.size()) {
                    cibleCourante = static_cast<std::size_t>(k);
                } else {
                    std::cout << "VERS REFUSE\n";
                }
            }
        } else if (ordre == "taille") {
            std::int64_t w = 0;
            std::int64_t th = 0;
            std::cin >> w >> th;
            if (!bloque) {
                zoneW = w;
                zoneH = th;
            }
        } else if (ordre == "image") {
            if (!bloque) {
                ++numImage;
                const std::size_t tampon = static_cast<std::size_t>((numImage - 1) % f);
                if (tamponBloque[tampon]) {
                    bloque = true;
                    std::cout << "BLOQUE " << numImage << '\n';
                } else {
                    ++imagesAffichees;
                    if (cibleCourante == 0) {
                        std::cout << "IMAGE " << numImage << " FENETRE\n";
                    } else {
                        std::cout << "IMAGE " << numImage
                                  << " CIBLE " << cibleCourante << '\n';
                        const Dimension& cible = cibles[cibleCourante - 1];
                        if (zoneW > cible.w || zoneH > cible.h) {
                            tamponBloque[tampon] = true;
                        }
                    }
                }
            }
        }
    }

    std::cout << "IMAGES " << imagesAffichees << '\n';
    std::cout << "ETAT " << (bloque ? "BLOQUE" : "LIBRE") << '\n';

    return 0;
}
