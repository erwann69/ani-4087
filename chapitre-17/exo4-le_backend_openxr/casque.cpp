#include <cstdio>
#include <iostream>
#include <string>

namespace {

class Backend {
public:
    virtual ~Backend() = default;
    virtual const char* Nom() const = 0;
    virtual int Niveau() const = 0;
    virtual long long Cadence() const = 0;
};

class Casque : public Backend {
public:
    explicit Casque(long long hz) : hz_(hz) {}

    const char* Nom() const override {
        return "CASQUE";
    }

    int Niveau() const override {
        return 1;
    }

    long long Cadence() const override {
        return hz_;
    }

private:
    long long hz_;
};

class Simulateur : public Backend {
public:
    const char* Nom() const override {
        return "SIMULATEUR";
    }

    int Niveau() const override {
        return 2;
    }

    long long Cadence() const override {
        return 72;
    }
};

class Logiciel : public Backend {
public:
    const char* Nom() const override {
        return "LOGICIEL";
    }

    int Niveau() const override {
        return 3;
    }

    long long Cadence() const override {
        return 72;
    }
};

void Application(const Backend& b, const std::string& nom) {
    std::printf("%s NIVEAU %d BACKEND %s CADENCE %lld\n",
                nom.c_str(), b.Niveau(), b.Nom(), b.Cadence());
}

}  // namespace

int main() {
    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long nb_casque = 0;
    long long nb_simulateur = 0;
    long long nb_logiciel = 0;

    for (long long i = 0; i < n; ++i) {
        std::string nom;
        int env = 0;
        int loader = 0;
        int direct = 0;
        int liaison = 0;
        int carte = 0;
        std::string ordre;
        long long hz = 0;

        if (!(std::cin >> nom >> env >> loader >> direct >> liaison >> carte >> ordre >> hz)) {
            return 0;
        }

        const char* source = "AUCUN";
        if (env == 1) {
            source = "ENV";
        } else if (loader == 1) {
            source = "LOADER";
        } else if (direct == 1) {
            source = "DIRECT";
        }

        const bool a_runtime = (env == 1 || loader == 1 || direct == 1);
        std::printf("%s RUNTIME %s\n", nom.c_str(), source);

        bool liaison_ok = false;
        if (a_runtime) {
            if (liaison == 1 && ordre == "S") {
                std::printf("%s LIAISON REUSSIE\n", nom.c_str());
                liaison_ok = true;
            } else if (liaison == 1) {
                std::printf("%s LIAISON ECHEC_ORDRE\n", nom.c_str());
            } else {
                std::printf("%s LIAISON ECHEC\n", nom.c_str());
            }
        }

        if (liaison_ok) {
            Casque backend(hz);
            Application(backend, nom);
            ++nb_casque;
        } else if (carte == 1) {
            Simulateur backend;
            Application(backend, nom);
            ++nb_simulateur;
        } else {
            Logiciel backend;
            Application(backend, nom);
            ++nb_logiciel;
        }
    }

    std::printf("CASQUE %lld SIMULATEUR %lld LOGICIEL %lld\n",
                nb_casque, nb_simulateur, nb_logiciel);
    return 0;
}
