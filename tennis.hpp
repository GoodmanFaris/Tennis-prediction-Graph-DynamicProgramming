#pragma once
#include <string>
#include <unordered_map>
#include <unordered_map>
#include <cmath>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>
#include <conio.h>
#include <algorithm>
#include <cctype>
#include <string>


class Stanje {
public:
    int poeniIgrac1;
    int poeniIgrac2;

    int gemoviIgrac1;
    int gemoviIgrac2;

    int setoviIgrac1;
    int setoviIgrac2;

    bool serviraIgrac1;

    bool uTieBreaku;
    int poeniTieBreakIgrac1;
    int poeniTieBreakIgrac2;

    Stanje() {
        poeniIgrac1 = 0;
        poeniIgrac2 = 0;

        gemoviIgrac1 = 0;
        gemoviIgrac2 = 0;

        setoviIgrac1 = 0;
        setoviIgrac2 = 0;

        serviraIgrac1 = true;

        uTieBreaku = false;
        poeniTieBreakIgrac1 = 0;
        poeniTieBreakIgrac2 = 0;
    }

    Stanje(int p1, int p2, bool server) {
        poeniIgrac1 = p1;
        poeniIgrac2 = p2;

        gemoviIgrac1 = 0;
        gemoviIgrac2 = 0;

        setoviIgrac1 = 0;
        setoviIgrac2 = 0;

        serviraIgrac1 = server;

        uTieBreaku = false;
        poeniTieBreakIgrac1 = 0;
        poeniTieBreakIgrac2 = 0;
    }
};

struct KljucGema {
    int poeniIgrac1;
    int poeniIgrac2;
    bool serviraIgrac1;

    bool operator==(const KljucGema& other) const {
        if (poeniIgrac1 != other.poeniIgrac1) return false;
        if (poeniIgrac2 != other.poeniIgrac2) return false;
        if (serviraIgrac1 != other.serviraIgrac1) return false;
        return true;
    }
};

struct HashKljucGema {
    size_t operator()(const KljucGema& k) const {
        size_t h1 = std::hash<int>()(k.poeniIgrac1);
        size_t h2 = std::hash<int>()(k.poeniIgrac2);
        size_t h3 = std::hash<int>()(k.serviraIgrac1 ? 1 : 0);

        size_t h = h1;
        h = h * 1315423911u + h2;
        h = h * 1315423911u + h3;
        return h;
    }
};

struct KljucTieBreak {
    int poeniTB1;
    int poeniTB2;
    bool osnovniServerIgrac1;

    bool operator==(const KljucTieBreak& other) const {
        if (poeniTB1 != other.poeniTB1) return false;
        if (poeniTB2 != other.poeniTB2) return false;
        if (osnovniServerIgrac1 != other.osnovniServerIgrac1) return false;
        return true;
    }
};

struct HashKljucTieBreak {
    std::size_t operator()(const KljucTieBreak& k) const {
        std::size_t h1 = std::hash<int>()(k.poeniTB1);
        std::size_t h2 = std::hash<int>()(k.poeniTB2);
        std::size_t h3 = std::hash<int>()(k.osnovniServerIgrac1 ? 1 : 0);

        std::size_t h = h1;
        h = h * 1315423911u + h2;
        h = h * 1315423911u + h3;
        return h;
    }
};

struct KljucSeta {
    int gemoviIgrac1;
    int gemoviIgrac2;
    bool serviraIgrac1;

    bool operator==(const KljucSeta& other) const {
        if (gemoviIgrac1 != other.gemoviIgrac1) return false;
        if (gemoviIgrac2 != other.gemoviIgrac2) return false;
        if (serviraIgrac1 != other.serviraIgrac1) return false;
        return true;
    }
};

struct HashKljucSeta {
    std::size_t operator()(const KljucSeta& k) const {
        std::size_t h1 = std::hash<int>()(k.gemoviIgrac1);
        std::size_t h2 = std::hash<int>()(k.gemoviIgrac2);
        std::size_t h3 = std::hash<int>()(k.serviraIgrac1 ? 1 : 0);

        std::size_t h = h1;
        h = h * 1315423911u + h2;
        h = h * 1315423911u + h3;
        return h;
    }
};

struct KljucMeca {
    int setoviIgrac1;
    int setoviIgrac2;
    bool serviraIgrac1;

    bool operator==(const KljucMeca& other) const {
        return setoviIgrac1 == other.setoviIgrac1 &&
               setoviIgrac2 == other.setoviIgrac2 &&
               serviraIgrac1 == other.serviraIgrac1;
    }
};

struct HashKljucMeca {
    size_t operator()(const KljucMeca& k) const {
        size_t h = std::hash<int>()(k.setoviIgrac1);
        h = h * 1315423911u + std::hash<int>()(k.setoviIgrac2);
        h = h * 1315423911u + std::hash<int>()(k.serviraIgrac1 ? 1 : 0);
        return h;
    }
};


bool jeKrajGema(const Stanje& s);
bool jeDeuce(const Stanje& s);
bool jePrednostIgrac1(const Stanje& s);
bool jePrednostIgrac2(const Stanje& s);
double vjerovatnocaDeuce(double p);
double vjerovatnocaPobjedeGemaDP(const Stanje& s, double p1, double p2, std::unordered_map<KljucGema, double, HashKljucGema>& memo);
double vjerovatnocaPobjedeGema(const Stanje& s, double p1, double p2);
void zavrsiGem(Stanje& s, bool igrac1DobioGem);
bool jeTieBreak(const Stanje& s);
bool jeKrajTieBreaka(const Stanje& s);
bool serviraIgrac1UTieBreaku(const Stanje& s);
double vjerovatnocaPobjedeTieBreakaDP(
    const Stanje& s,
    double p1,
    double p2,
    std::unordered_map<KljucTieBreak, double, HashKljucTieBreak>& memo
);
double vjerovatnocaPobjedeTieBreaka(const Stanje& pocetnoTB, double p1, double p2);
bool jeKrajSetaBezTieBreaka(const Stanje& s);
double vjerovatnocaPobjedeSetaDP(
    const Stanje& s,
    double p1,
    double p2,
    double vjerovatnocaP1DobijaGemKadServiraP1,
    double vjerovatnocaP1DobijaGemKadServiraP2,
    std::unordered_map<KljucSeta, double, HashKljucSeta>& memo
);
double vjerovatnocaPobjedeSeta(const Stanje& s, double p1, double p2);
double vjerovatnocaPobjedeMecaDP(
    int s1,
    int s2,
    bool serviraIgrac1,
    int potrebniSetovi,
    double vjerovatnocaSetaServis1,
    double vjerovatnocaSetaServis2,
    std::unordered_map<KljucMeca, double, HashKljucMeca>& memo
);
double vjerovatnocaPobjedeMeca(
    const Stanje& s,
    int bestOf,
    double p1,
    double p2
);