#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t tCount = 0;
    if (!(std::cin >> tCount) || tCount < 0) {
        tCount = 0;
    }

    std::int64_t justes = 0;
    std::int64_t fautives = 0;

    for (std::int64_t t = 1; t <= tCount; ++t) {
        std::int64_t n = 0;
        if (!(std::cin >> n) || n < 0) {
            n = 0;
        }

        bool aWait = false;
        bool aBegin = false;
        bool aVues = false;
        bool aEnd = false;
        bool prisG = false;
        bool prisD = false;

        bool fauteTrouvee = false;
        std::int64_t placeFaute = 0;
        std::string codeFaute;

        for (std::int64_t p = 1; p <= n; ++p) {
            std::string appel;
            std::cin >> appel;

            if (fauteTrouvee) {
                continue;
            }

            if (aEnd) {
                fauteTrouvee = true;
                placeFaute = p;
                codeFaute = "APRES_END";
            } else if (appel == "WAIT") {
                if (aBegin) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "WAIT_APRES_BEGIN";
                } else {
                    aWait = true;
                }
            } else if (appel == "BEGIN") {
                if (!aWait) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "BEGIN_SANS_WAIT";
                } else if (aBegin) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "DOUBLE_BEGIN";
                } else {
                    aBegin = true;
                }
            } else if (appel == "VUES") {
                if (!aWait) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "VUES_SANS_WAIT";
                } else {
                    aVues = true;
                }
            } else if (appel == "PREND_G") {
                if (!aBegin) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "PREND_SANS_BEGIN";
                } else if (!aVues) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "PREND_SANS_VUES";
                } else if (prisG) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "DOUBLE_PREND";
                } else {
                    prisG = true;
                }
            } else if (appel == "PREND_D") {
                if (!aBegin) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "PREND_SANS_BEGIN";
                } else if (!aVues) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "PREND_SANS_VUES";
                } else if (prisD) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "DOUBLE_PREND";
                } else {
                    prisD = true;
                }
            } else if (appel == "LACHE_G") {
                if (!prisG) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "LACHE_SANS_PREND";
                } else {
                    prisG = false;
                }
            } else if (appel == "LACHE_D") {
                if (!prisD) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "LACHE_SANS_PREND";
                } else {
                    prisD = false;
                }
            } else if (appel == "END") {
                if (!aBegin) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "END_SANS_BEGIN";
                } else if (prisG || prisD) {
                    fauteTrouvee = true;
                    placeFaute = p;
                    codeFaute = "END_IMAGE_PRISE";
                } else {
                    aEnd = true;
                }
            }
        }

        if (!fauteTrouvee && !aEnd) {
            fauteTrouvee = true;
            placeFaute = n + 1;
            codeFaute = "SANS_END";
        }

        if (fauteTrouvee) {
            ++fautives;
            std::cout << t << " FAUTE " << placeFaute << ' ' << codeFaute << '\n';
        } else {
            ++justes;
            std::cout << t << " OK\n";
        }
    }

    std::cout << "JUSTES " << justes << '\n';
    std::cout << "FAUTIVES " << fautives << '\n';

    return 0;
}
