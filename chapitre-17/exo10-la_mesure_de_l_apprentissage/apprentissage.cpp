#include <cstdio>
#include <iostream>
#include <vector>

namespace {

long long MoyenneDixiemes(const std::vector<long long>& notes) {
    long long somme = 0;
    for (long long note : notes) {
        somme += note;
    }
    const long long n = static_cast<long long>(notes.size());
    return (20 * somme + n) / (2 * n);
}

void EvaluerSeance(const char* etiquette,
                   const std::vector<long long>& lieu,
                   const std::vector<long long>& notice) {
    const long long moy_lieu = MoyenneDixiemes(lieu);
    const long long moy_notice = MoyenneDixiemes(notice);

    long long gagne = 0;
    long long perd = 0;
    for (long long a : lieu) {
        for (long long b : notice) {
            if (a > b) {
                ++gagne;
            } else if (b > a) {
                ++perd;
            }
        }
    }

    const char* verdict = "INDISTINCT";
    if (gagne > perd && gagne >= 3 * perd) {
        verdict = "LIEU";
    } else if (perd > gagne && perd >= 3 * gagne) {
        verdict = "NOTICE";
    }

    std::printf("%s LIEU %lld.%lld NOTICE %lld.%lld GAGNE %lld PERD %lld VERDICT %s\n",
                etiquette,
                moy_lieu / 10,
                moy_lieu % 10,
                moy_notice / 10,
                moy_notice % 10,
                gagne,
                perd,
                verdict);
}

}  // namespace

int main() {
    long long n_a = 0;
    long long n_b = 0;
    if (!(std::cin >> n_a >> n_b)) {
        return 0;
    }

    std::vector<long long> lieu_imm(static_cast<std::size_t>(n_a));
    std::vector<long long> lieu_diff(static_cast<std::size_t>(n_a));
    std::vector<long long> notice_imm(static_cast<std::size_t>(n_b));
    std::vector<long long> notice_diff(static_cast<std::size_t>(n_b));

    for (long long& note : lieu_imm) {
        if (!(std::cin >> note)) {
            return 0;
        }
    }
    for (long long& note : lieu_diff) {
        if (!(std::cin >> note)) {
            return 0;
        }
    }
    for (long long& note : notice_imm) {
        if (!(std::cin >> note)) {
            return 0;
        }
    }
    for (long long& note : notice_diff) {
        if (!(std::cin >> note)) {
            return 0;
        }
    }

    EvaluerSeance("IMMEDIAT", lieu_imm, notice_imm);
    EvaluerSeance("DIFFERE", lieu_diff, notice_diff);

    const long long grand = (n_a > n_b) ? n_a : n_b;
    const long long petit = (n_a < n_b) ? n_a : n_b;
    const char* equilibre = (2 * grand > 3 * petit) ? "DESEQUILIBRE" : "EQUILIBRE";

    std::printf("TAILLES %lld %lld %s\n", n_a, n_b, equilibre);
    return 0;
}
