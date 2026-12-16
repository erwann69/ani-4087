#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t nbOrdres = 0;
    if (!(std::cin >> nbOrdres) || nbOrdres < 0) {
        nbOrdres = 0;
    }

    std::uint64_t prochainePoignee = 101;
    std::uint64_t cibleCourante = 0;
    std::uint64_t indexZero = 0;
    std::int64_t numImage = 0;

    std::int64_t affichees = 0;
    std::int64_t noires = 0;
    std::int64_t perimees = 0;

    for (std::int64_t i = 0; i < nbOrdres; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "cible") {
            std::int64_t w = 0;
            std::int64_t h = 0;
            std::cin >> w >> h;

            cibleCourante = prochainePoignee;
            ++prochainePoignee;

            std::cout << "CIBLE " << cibleCourante
                      << ' ' << w
                      << ' ' << h << '\n';
        } else if (ordre == "chaine") {
            indexZero = 0;
        } else if (ordre == "enregistre") {
            indexZero = cibleCourante;
        } else if (ordre == "image") {
            ++numImage;
            if (indexZero == 0) {
                std::cout << "IMAGE " << numImage << " NOIR\n";
                ++noires;
            } else if (indexZero == cibleCourante) {
                std::cout << "IMAGE " << numImage
                          << " AFFICHE " << indexZero << '\n';
                ++affichees;
            } else {
                std::cout << "IMAGE " << numImage
                          << " PERIMEE " << indexZero << '\n';
                ++perimees;
            }
        }
    }

    std::cout << "AFFICHEES " << affichees << '\n';
    std::cout << "NOIRES " << noires << '\n';
    std::cout << "PERIMEES " << perimees << '\n';

    return 0;
}
