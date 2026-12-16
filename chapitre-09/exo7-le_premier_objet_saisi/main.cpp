#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

struct Pose {
    std::int64_t x = 0;
    std::int64_t y = 0;
    std::int64_t k = 0;
};

std::int64_t normaliserQuart(std::int64_t k) {
    return ((k % 4) + 4) % 4;
}

std::pair<std::int64_t, std::int64_t> tournerVecteur(std::int64_t u,
                                                    std::int64_t v,
                                                    std::int64_t k) {
    const std::int64_t quart = normaliserQuart(k);
    if (quart == 1) {
        return {-v, u};
    }
    if (quart == 2) {
        return {-u, -v};
    }
    if (quart == 3) {
        return {v, -u};
    }
    return {u, v};
}

Pose composerPoses(const Pose& a, const Pose& b) {
    const auto rot = tournerVecteur(b.x, b.y, a.k);
    Pose resultat;
    resultat.x = a.x + rot.first;
    resultat.y = a.y + rot.second;
    resultat.k = normaliserQuart(a.k + b.k);
    return resultat;
}

Pose inverserPose(const Pose& a) {
    const std::int64_t kPrime = normaliserQuart(4 - normaliserQuart(a.k));
    const auto rot = tournerVecteur(-a.x, -a.y, kPrime);
    Pose resultat;
    resultat.x = rot.first;
    resultat.y = rot.second;
    resultat.k = kPrime;
    return resultat;
}

int main() {
    std::int64_t m = 0;
    std::int64_t tCount = 0;
    if (!(std::cin >> m >> tCount)) {
        return 0;
    }

    if (m < 0) {
        m = 0;
    }
    if (tCount < 0) {
        tCount = 0;
    }

    const std::size_t nbObjets = static_cast<std::size_t>(m);
    std::vector<Pose> objets(nbObjets);
    for (std::size_t i = 0; i < nbObjets; ++i) {
        std::cin >> objets[i].x >> objets[i].y >> objets[i].k;
        objets[i].k = normaliserQuart(objets[i].k);
    }

    int precedentB = 0;
    std::size_t objetTenu = 0;
    Pose attache;

    std::int64_t saisies = 0;
    std::int64_t ratees = 0;

    for (std::int64_t t = 1; t <= tCount; ++t) {
        Pose paume;
        int b = 0;
        std::cin >> paume.x >> paume.y >> paume.k >> b;
        paume.k = normaliserQuart(paume.k);

        const bool estAppui = (b == 1 && precedentB == 0);
        const bool estRelachement = (b == 0 && precedentB == 1);
        precedentB = b;

        bool appuiRate = false;

        if (estAppui) {
            std::size_t meilleurIndex = 0;
            __int128 meilleureDist2 = 22501;

            for (std::size_t i = 0; i < nbObjets; ++i) {
                const __int128 dx = static_cast<__int128>(objets[i].x) - paume.x;
                const __int128 dy = static_cast<__int128>(objets[i].y) - paume.y;
                const __int128 dist2 = dx * dx + dy * dy;

                if (dist2 <= 22500) {
                    if (meilleurIndex == 0 || dist2 < meilleureDist2) {
                        meilleurIndex = i + 1;
                        meilleureDist2 = dist2;
                    }
                }
            }

            if (meilleurIndex != 0) {
                objetTenu = meilleurIndex;
                const Pose invPaume = inverserPose(paume);
                attache = composerPoses(invPaume, objets[objetTenu - 1]);
                ++saisies;
            } else {
                objetTenu = 0;
                appuiRate = true;
                ++ratees;
            }
        } else if (estRelachement) {
            objetTenu = 0;
        }

        if (appuiRate) {
            std::cout << t << " RATE\n";
        } else if (objetTenu != 0) {
            const Pose nouvellePose = composerPoses(paume, attache);
            objets[objetTenu - 1] = nouvellePose;
            std::cout << t
                      << " TIENT " << objetTenu
                      << ' ' << nouvellePose.x
                      << ' ' << nouvellePose.y
                      << ' ' << nouvellePose.k << '\n';
        } else {
            std::cout << t << " LIBRE\n";
        }
    }

    std::cout << "SAISIES " << saisies << '\n';
    std::cout << "RATEES " << ratees << '\n';

    for (std::size_t i = 0; i < nbObjets; ++i) {
        std::cout << "OBJET " << (i + 1)
                  << ' ' << objets[i].x
                  << ' ' << objets[i].y
                  << ' ' << objets[i].k << '\n';
    }

    return 0;
}
