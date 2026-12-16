#include <cmath>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

struct Vec3 {
    std::int64_t x = 0;
    std::int64_t y = 0;
    std::int64_t z = 0;
};

struct Tete {
    Vec3 pos;
    std::int64_t k = 0;
};

std::int64_t normaliserQuart(std::int64_t k) {
    return ((k % 4) + 4) % 4;
}

std::pair<std::int64_t, std::int64_t> tournerXZ(std::int64_t x, std::int64_t z, std::int64_t k) {
    const std::int64_t quart = normaliserQuart(k);
    if (quart == 1) {
        return {z, -x};
    }
    if (quart == 2) {
        return {-x, -z};
    }
    if (quart == 3) {
        return {-z, x};
    }
    return {x, z};
}

Vec3 versSalle(const Tete& tete, const Vec3& local) {
    const auto rot = tournerXZ(local.x, local.z, tete.k);
    Vec3 salle;
    salle.x = tete.pos.x + rot.first;
    salle.y = tete.pos.y + local.y;
    salle.z = tete.pos.z + rot.second;
    return salle;
}

std::size_t chercherObjetProche(const Vec3& source, const std::vector<Vec3>& objets) {
    std::size_t meilleur = 0;
    __int128 meilleureDist2 = 22501;

    for (std::size_t i = 0; i < objets.size(); ++i) {
        const __int128 dx = static_cast<__int128>(objets[i].x) - source.x;
        const __int128 dy = static_cast<__int128>(objets[i].y) - source.y;
        const __int128 dz = static_cast<__int128>(objets[i].z) - source.z;
        const __int128 dist2 = dx * dx + dy * dy + dz * dz;

        if (dist2 <= 22500) {
            if (meilleur == 0 || dist2 < meilleureDist2) {
                meilleur = i + 1;
                meilleureDist2 = dist2;
            }
        }
    }

    return meilleur;
}

void afficherSaisie(const std::string& etiquette, std::size_t indexObjet) {
    std::cout << etiquette << ' ';
    if (indexObjet == 0) {
        std::cout << "AUCUNE\n";
    } else {
        std::cout << indexObjet << '\n';
    }
}

int main() {
    std::int64_t hCount = 0;
    std::int64_t mCount = 0;
    if (!(std::cin >> hCount >> mCount)) {
        return 0;
    }

    if (hCount < 0) {
        hCount = 0;
    }
    if (mCount < 0) {
        mCount = 0;
    }

    const std::size_t nbTetes = static_cast<std::size_t>(hCount);
    const std::size_t nbObjets = static_cast<std::size_t>(mCount);

    std::vector<Tete> tetes(nbTetes);
    for (std::size_t i = 0; i < nbTetes; ++i) {
        std::cin >> tetes[i].pos.x >> tetes[i].pos.y >> tetes[i].pos.z >> tetes[i].k;
        tetes[i].k = normaliserQuart(tetes[i].k);
    }

    std::vector<Vec3> objets(nbObjets);
    for (std::size_t i = 0; i < nbObjets; ++i) {
        std::cin >> objets[i].x >> objets[i].y >> objets[i].z;
    }

    const Vec3 localPaumeD = {180, -300, -250};
    const Vec3 localViseeD = {180, -250, -400};
    const Vec3 localPaumeG = {-180, -300, -250};
    const Vec3 localViseeG = {-180, -250, -400};

    for (std::size_t i = 0; i < nbTetes; ++i) {
        const Vec3 paumeD = versSalle(tetes[i], localPaumeD);
        const Vec3 viseeD = versSalle(tetes[i], localViseeD);
        const Vec3 paumeG = versSalle(tetes[i], localPaumeG);
        const Vec3 viseeG = versSalle(tetes[i], localViseeG);

        std::cout << "TETE " << (i + 1) << '\n';
        std::cout << "PAUME D " << paumeD.x << ' ' << paumeD.y << ' ' << paumeD.z << '\n';
        std::cout << "VISEE D " << viseeD.x << ' ' << viseeD.y << ' ' << viseeD.z << '\n';
        std::cout << "PAUME G " << paumeG.x << ' ' << paumeG.y << ' ' << paumeG.z << '\n';
        std::cout << "VISEE G " << viseeG.x << ' ' << viseeG.y << ' ' << viseeG.z << '\n';

        const std::size_t saisiePaume = chercherObjetProche(paumeD, objets);
        const std::size_t saisieVisee = chercherObjetProche(viseeD, objets);

        afficherSaisie("SAISIE PAUME", saisiePaume);
        afficherSaisie("SAISIE VISEE", saisieVisee);
    }

    const double dx = static_cast<double>(localViseeD.x - localPaumeD.x);
    const double dy = static_cast<double>(localViseeD.y - localPaumeD.y);
    const double dz = static_cast<double>(localViseeD.z - localPaumeD.z);
    const double ecart = std::sqrt(dx * dx + dy * dy + dz * dz);
    const std::int64_t ecartArrondi = static_cast<std::int64_t>(std::llround(ecart));

    std::cout << "ECART " << ecartArrondi << '\n';

    return 0;
}
