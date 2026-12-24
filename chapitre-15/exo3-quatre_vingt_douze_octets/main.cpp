#include <cstdio>
#include <iostream>
#include <string>

namespace {

struct TypeInfo {
    long long taille;
    long long alignement;
};

TypeInfo InfoType(const std::string& nom) {
    if (nom == "U8" || nom == "BOOL") {
        return {1, 1};
    }
    if (nom == "U16") {
        return {2, 2};
    }
    if (nom == "U32" || nom == "F32") {
        return {4, 4};
    }
    if (nom == "F64") {
        return {8, 8};
    }
    if (nom == "VEC3") {
        return {12, 4};
    }
    if (nom == "QUAT") {
        return {16, 4};
    }
    if (nom == "POSE") {
        return {28, 4};
    }
    return {0, 1};
}

long long Aligner(long long valeur, long long alignement) {
    const long long reste = valeur % alignement;
    if (reste == 0) {
        return valeur;
    }
    return valeur + (alignement - reste);
}

}  // namespace

int main() {
    long long k = 0;
    if (!(std::cin >> k)) {
        return 0;
    }

    long long brut = 0;
    long long pos = 0;
    long long max_align = 1;

    for (long long i = 1; i <= k; ++i) {
        std::string type;
        if (!(std::cin >> type)) {
            return 0;
        }
        const TypeInfo info = InfoType(type);
        const long long decalage = Aligner(pos, info.alignement);
        std::printf("%lld %s %lld\n", i, type.c_str(), decalage);

        pos = decalage + info.taille;
        brut += info.taille;
        if (info.alignement > max_align) {
            max_align = info.alignement;
        }
    }

    const long long structure = (k == 0) ? 0 : Aligner(pos, max_align);
    const long long datagramme = structure + 28;

    std::printf("BRUT %lld\n", brut);
    std::printf("STRUCTURE %lld\n", structure);
    std::printf("DATAGRAMME %lld\n", datagramme);

    long long l = 0;
    if (!(std::cin >> l)) {
        return 0;
    }

    for (long long i = 0; i < l; ++i) {
        long long p = 0;
        long long h = 0;
        if (!(std::cin >> p >> h)) {
            return 0;
        }
        const long long octets = structure * p * h;
        const long long dixiemes = (octets * 10 + 512) / 1024;
        std::printf("%lld %lld %lld %lld.%lld\n",
                    p, h, octets, dixiemes / 10, dixiemes % 10);
    }

    return 0;
}
