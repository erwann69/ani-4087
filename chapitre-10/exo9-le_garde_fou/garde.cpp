#include <cstdint>
#include <iostream>
#include <string>

class Session {
public:
    bool Wait() {
        if (trameOuverte_) {
            ++refus_;
            return false;
        }
        return true;
    }

    bool Begin() {
        if (trameOuverte_) {
            ++refus_;
            return false;
        }
        trameOuverte_ = true;
        ++debuts_;
        return true;
    }

    bool End() {
        if (!trameOuverte_) {
            ++refus_;
            return false;
        }
        trameOuverte_ = false;
        ++fins_;
        return true;
    }

    std::int64_t debuts() const {
        return debuts_;
    }

    std::int64_t fins() const {
        return fins_;
    }

    std::int64_t refus() const {
        return refus_;
    }

    bool estOuverte() const {
        return trameOuverte_;
    }

private:
    bool trameOuverte_ = false;
    std::int64_t debuts_ = 0;
    std::int64_t fins_ = 0;
    std::int64_t refus_ = 0;
};

class GardeTrame {
public:
    explicit GardeTrame(Session& session) : session_(session) {}

    GardeTrame(const GardeTrame&) = delete;
    GardeTrame& operator=(const GardeTrame&) = delete;

    ~GardeTrame() {
        session_.End();
    }

private:
    Session& session_;
};

void executerSansGarde(const std::string& sequence,
                       Session& session,
                       std::int64_t& images) {
    for (std::size_t i = 0; i < sequence.size(); ++i) {
        const bool waitOk = session.Wait();
        session.Begin();

        char chemin = sequence[i];
        if (!waitOk && (chemin == 'N' || chemin == 'C')) {
            chemin = 'V';
        }

        if (chemin == 'N') {
            ++images;
        } else if (chemin == 'C') {
            continue;
        } else if (chemin == 'R') {
            return;
        }

        session.End();
    }
}

void executerAvecGarde(const std::string& sequence,
                       Session& session,
                       std::int64_t& images) {
    for (std::size_t i = 0; i < sequence.size(); ++i) {
        const bool waitOk = session.Wait();
        session.Begin();
        GardeTrame garde(session);

        char chemin = sequence[i];
        if (!waitOk && (chemin == 'N' || chemin == 'C')) {
            chemin = 'V';
        }

        if (chemin == 'N') {
            ++images;
        } else if (chemin == 'C') {
            continue;
        } else if (chemin == 'R') {
            return;
        }
    }
}

void afficherBilan(const std::string& etiquette,
                   const Session& session,
                   std::int64_t images) {
    std::cout << etiquette
              << " DEBUTS " << session.debuts()
              << " FINS " << session.fins()
              << " REFUS " << session.refus()
              << " IMAGES " << images
              << " OUVERTE " << (session.estOuverte() ? "OUI" : "NON")
              << '\n';
}

int main() {
    std::int64_t tCount = 0;
    if (!(std::cin >> tCount) || tCount < 0) {
        tCount = 0;
    }

    std::string sequence;
    if (tCount > 0) {
        std::cin >> sequence;
        if (static_cast<std::int64_t>(sequence.size()) > tCount) {
            sequence.resize(static_cast<std::size_t>(tCount));
        }
    }

    Session sessionSans;
    std::int64_t imagesSans = 0;
    executerSansGarde(sequence, sessionSans, imagesSans);
    afficherBilan("SANS", sessionSans, imagesSans);

    Session sessionAvec;
    std::int64_t imagesAvec = 0;
    executerAvecGarde(sequence, sessionAvec, imagesAvec);
    afficherBilan("AVEC", sessionAvec, imagesAvec);

    return 0;
}
