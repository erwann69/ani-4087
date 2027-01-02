#include <algorithm>
#include <array>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Historique {
    std::vector<long long> annuler;
    std::vector<long long> refaire;

    void Poser(long long id) {
        annuler.push_back(id);
        refaire.clear();
    }

    long long Annuler() {
        if (annuler.empty()) {
            return -1;
        }
        const long long id = annuler.back();
        annuler.pop_back();
        refaire.push_back(id);
        return id;
    }

    long long Refaire() {
        if (refaire.empty()) {
            return -1;
        }
        const long long id = refaire.back();
        refaire.pop_back();
        annuler.push_back(id);
        return id;
    }
};

void AfficherId(long long id) {
    if (id < 0) {
        std::printf("REFUSE");
    } else {
        std::printf("%lld", id);
    }
}

void AfficherPresents(const char* etiquette, std::vector<long long>& ids) {
    std::printf("PRESENTS %s", etiquette);
    if (ids.empty()) {
        std::printf(" AUCUN\n");
        return;
    }
    std::sort(ids.begin(), ids.end());
    for (long long id : ids) {
        std::printf(" %lld", id);
    }
    std::printf("\n");
}

}  // namespace

int main() {
    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    std::array<Historique, 10> par_auteur;
    std::array<long long, 10> compteurs{};
    Historique commun;
    long long surprises = 0;

    for (long long i = 1; i <= n; ++i) {
        long long auteur = 0;
        std::string action;
        if (!(std::cin >> auteur >> action)) {
            return 0;
        }

        const std::size_t idx = static_cast<std::size_t>(auteur);
        long long res_auteur = -1;
        long long res_commun = -1;

        if (action == "POSER") {
            ++compteurs[idx];
            const long long id = auteur * 1000000LL + compteurs[idx];
            par_auteur[idx].Poser(id);
            commun.Poser(id);
            res_auteur = id;
            res_commun = id;
        } else if (action == "ANNULER") {
            res_auteur = par_auteur[idx].Annuler();
            res_commun = commun.Annuler();
            if (res_commun >= 0 && (res_commun / 1000000LL) != auteur) {
                ++surprises;
            }
        } else if (action == "REFAIRE") {
            res_auteur = par_auteur[idx].Refaire();
            res_commun = commun.Refaire();
            if (res_commun >= 0 && (res_commun / 1000000LL) != auteur) {
                ++surprises;
            }
        }

        std::printf("%lld %lld %s AUTEUR ", i, auteur, action.c_str());
        AfficherId(res_auteur);
        std::printf(" COMMUN ");
        AfficherId(res_commun);
        std::printf("\n");
    }

    std::vector<long long> presents_auteur;
    for (std::size_t a = 1; a <= 9; ++a) {
        for (long long id : par_auteur[a].annuler) {
            presents_auteur.push_back(id);
        }
    }

    std::vector<long long> presents_commun = commun.annuler;

    AfficherPresents("AUTEUR", presents_auteur);
    AfficherPresents("COMMUN", presents_commun);
    std::printf("SURPRISES %lld\n", surprises);
    return 0;
}
