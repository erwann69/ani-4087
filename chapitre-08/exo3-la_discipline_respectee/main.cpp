#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t n = 0;
    std::int64_t nbOrdres = 0;
    if (!(std::cin >> n >> nbOrdres)) {
        return 0;
    }

    if (n <= 0) {
        n = 1;
    }
    if (nbOrdres < 0) {
        nbOrdres = 0;
    }

    std::int64_t prochaine = 0;
    bool empruntee = false;
    std::int64_t imageCourante = 0;
    bool couranteDessinee = false;

    bool rendueDepuisSoumission = false;
    bool derniereRendueDessinee = false;

    std::int64_t soumises = 0;
    std::int64_t refus = 0;
    std::int64_t horsEmprunt = 0;

    for (std::int64_t i = 0; i < nbOrdres; ++i) {
        std::string ordre;
        std::cin >> ordre;

        if (ordre == "acquire") {
            if (empruntee) {
                std::cout << "ACQUIRE REFUSE\n";
                ++refus;
            } else {
                empruntee = true;
                imageCourante = prochaine;
                couranteDessinee = false;
                std::cout << "ACQUIRE " << imageCourante << '\n';
            }
        } else if (ordre == "draw") {
            if (empruntee) {
                couranteDessinee = true;
                std::cout << "DRAW " << imageCourante << '\n';
            } else {
                std::cout << "DRAW HORS EMPRUNT\n";
                ++horsEmprunt;
            }
        } else if (ordre == "release") {
            if (!empruntee) {
                std::cout << "RELEASE REFUSE\n";
                ++refus;
            } else {
                prochaine = (prochaine + 1) % n;
                empruntee = false;
                rendueDepuisSoumission = true;
                derniereRendueDessinee = couranteDessinee;
                std::cout << "RELEASE OK\n";
            }
        } else if (ordre == "submit") {
            if (empruntee) {
                std::cout << "SUBMIT REFUSE EMPRUNTEE\n";
                ++refus;
            } else if (!rendueDepuisSoumission) {
                std::cout << "SUBMIT REFUSE RIEN\n";
                ++refus;
            } else {
                const std::int64_t j = (prochaine + n - 1) % n;
                rendueDepuisSoumission = false;
                ++soumises;
                std::cout << "SUBMIT " << j;
                if (!derniereRendueDessinee) {
                    std::cout << " VIDE";
                }
                std::cout << '\n';
            }
        }
    }

    std::cout << "SOUMISES " << soumises << '\n';
    std::cout << "REFUS " << refus << '\n';
    std::cout << "HORS EMPRUNT " << horsEmprunt << '\n';

    return 0;
}
