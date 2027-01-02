#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

struct Element {
    std::string nom;
    long long pixels;
    long long estimee;
};

struct Mesure {
    std::string nom;
    long long mm;
};

}  // namespace

int main() {
    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::vector<Element> elements(static_cast<std::size_t>(n));
    std::unordered_map<std::string, std::size_t> index_par_nom;

    for (std::size_t i = 0; i < elements.size(); ++i) {
        if (!(std::cin >> elements[i].nom >> elements[i].pixels)) {
            return 0;
        }
        elements[i].estimee = 0;
        index_par_nom[elements[i].nom] = i;
    }

    long long m = 0;
    if (!(std::cin >> m)) {
        return 0;
    }

    if (m == 0) {
        std::printf("ECHELLE INCONNUE\n");
        return 0;
    }

    std::vector<Mesure> mesures(static_cast<std::size_t>(m));
    for (std::size_t i = 0; i < mesures.size(); ++i) {
        if (!(std::cin >> mesures[i].nom >> mesures[i].mm)) {
            return 0;
        }
    }

    const long long p0 = elements[index_par_nom[mesures[0].nom]].pixels;
    const long long m0 = mesures[0].mm;

    for (std::size_t i = 0; i < elements.size(); ++i) {
        const long long p = elements[i].pixels;
        elements[i].estimee = (2 * p * m0 + p0) / (2 * p0);
        std::printf("%s %lld\n", elements[i].nom.c_str(), elements[i].estimee);
    }

    bool douteuse = false;
    for (std::size_t i = 1; i < mesures.size(); ++i) {
        const std::string& nom = mesures[i].nom;
        const long long mesuree = mesures[i].mm;
        const long long estimee = elements[index_par_nom[nom]].estimee;
        const long long diff = std::llabs(estimee - mesuree);
        const long long ecart_dix = (2000 * diff + mesuree) / (2 * mesuree);

        if (ecart_dix > 50) {
            douteuse = true;
        }

        std::printf("CONTROLE %s %lld %lld ECART %lld.%lld\n",
                    nom.c_str(),
                    estimee,
                    mesuree,
                    ecart_dix / 10,
                    ecart_dix % 10);
    }

    if (m == 1) {
        std::printf("ECHELLE NON_CONTROLEE\n");
    } else if (douteuse) {
        std::printf("ECHELLE DOUTEUSE\n");
    } else {
        std::printf("ECHELLE FIABLE\n");
    }

    return 0;
}
