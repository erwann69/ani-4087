#include <array>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

struct Vue {
    std::int64_t cx;
    std::int64_t cz;
    std::int64_t k;
};

struct Objet {
    std::int64_t x;
    std::int64_t z;
    std::int64_t hx;
    std::int64_t hz;
};

std::pair<std::int64_t, std::int64_t> tournerCoin(std::int64_t dx, std::int64_t dz, std::int64_t k) {
    const std::int64_t quart = ((k % 4) + 4) % 4;
    switch (quart) {
        case 0:
            return {dx, dz};
        case 1:
            return {dz, -dx};
        case 2:
            return {-dx, -dz};
        default:
            return {-dz, dx};
    }
}

bool estEliminee(std::int64_t minX, std::int64_t maxX,
                 std::int64_t minZ, std::int64_t maxZ,
                 const Vue& vue, std::int64_t f) {
    const std::array<std::pair<std::int64_t, std::int64_t>, 4> coins = {{
        {minX, minZ},
        {minX, maxZ},
        {maxX, minZ},
        {maxX, maxZ}
    }};

    bool tousDehorsDroite = true;
    bool tousDehorsGauche = true;
    bool tousDehorsFond = true;

    for (const auto& coin : coins) {
        const std::int64_t dx = coin.first - vue.cx;
        const std::int64_t dz = coin.second - vue.cz;
        const auto repere = tournerCoin(dx, dz, vue.k);
        const std::int64_t rx = repere.first;
        const std::int64_t rz = repere.second;

        if (!(rx + rz > 0)) {
            tousDehorsDroite = false;
        }
        if (!(rz - rx > 0)) {
            tousDehorsGauche = false;
        }
        if (!(rz < -f)) {
            tousDehorsFond = false;
        }
    }

    return tousDehorsDroite || tousDehorsGauche || tousDehorsFond;
}

int main() {
    std::int64_t f = 0;
    std::int64_t v = 0;
    if (!(std::cin >> f >> v)) {
        return 0;
    }

    if (v <= 0) {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }

    const std::size_t nbVues = static_cast<std::size_t>(v);
    std::vector<Vue> vues(nbVues);
    for (std::size_t i = 0; i < nbVues; ++i) {
        std::cin >> vues[i].cx >> vues[i].cz >> vues[i].k;
    }

    std::int64_t n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    const std::size_t nbObjets = static_cast<std::size_t>(n);
    std::vector<Objet> objets(nbObjets);
    for (std::size_t i = 0; i < nbObjets; ++i) {
        std::cin >> objets[i].x >> objets[i].z >> objets[i].hx >> objets[i].hz;
    }

    for (std::size_t j = 0; j < nbVues; ++j) {
        std::int64_t justeElimines = 0;
        std::int64_t justeDessines = 0;
        std::int64_t oubliElimines = 0;
        std::int64_t oubliDessines = 0;

        for (const Objet& obj : objets) {
            if (estEliminee(obj.x - obj.hx, obj.x + obj.hx,
                            obj.z - obj.hz, obj.z + obj.hz,
                            vues[j], f)) {
                ++justeElimines;
            } else {
                ++justeDessines;
            }

            if (estEliminee(-obj.hx, obj.hx,
                            -obj.hz, obj.hz,
                            vues[j], f)) {
                ++oubliElimines;
            } else {
                ++oubliDessines;
            }
        }

        const std::size_t numVue = j + 1;
        std::cout << "VUE " << numVue
                  << " JUSTE ELIMINES " << justeElimines
                  << " DESSINES " << justeDessines << '\n';
        std::cout << "VUE " << numVue
                  << " OUBLI ELIMINES " << oubliElimines
                  << " DESSINES " << oubliDessines << '\n';
    }

    return 0;
}
