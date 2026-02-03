#include <iostream>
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

using namespace std;

/*3 - Predikcija konačnog rezultata tenis meča
Teniski meč se igra i na osnovu trenutnog rezultata želimo odrediti vjerovatnoću da će
određeni igrač pobijediti. Pretpostavimo da imamo brojeve p1 i p2 koji predstavljaju
vjerovatnoću da će igrač 1 osvojiti poen na svom servisu i vjerovatnoću da će igrač 2 osvojiti
poen na svom servisu u svakom poenu do kraja igre. Možete prvo pretpostaviti da imate ove
vjerovatnoće kao input. Kasnije možete sami naći aproksimaciju te vjerovatnoće (npr. u
odnosu na to kako je igrač igrao na svom servisu do sad u meču ili generalno koliko je taj
igrač dobar) te testirati svoj algoritam na stvarnim mečevima.*/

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

bool jeKrajGema(const Stanje& s) {
    int a = s.poeniIgrac1;
    int b = s.poeniIgrac2;

    if (a >= 4 && (a - b) >= 2) {
        return true;
    }

    if (b >= 4 && (b - a) >= 2) {
        return true;
    }

    return false;
}

bool jeDeuce(const Stanje& s) {

    return s.poeniIgrac1 >= 3 && s.poeniIgrac2 >= 3 && s.poeniIgrac1 == s.poeniIgrac2;
}

bool jePrednostIgrac1(const Stanje& s) {
    if (s.poeniIgrac1 >= 4 && (s.poeniIgrac1 - s.poeniIgrac2) == 1) {
        return true;
    }
    return false;
}

bool jePrednostIgrac2(const Stanje& s) {
    if (s.poeniIgrac2 >= 4 && (s.poeniIgrac2 - s.poeniIgrac1) == 1) {
        return true;
    }
    return false;
}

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
        size_t h1 = hash<int>()(k.poeniIgrac1);
        size_t h2 = hash<int>()(k.poeniIgrac2);
        size_t h3 = hash<int>()(k.serviraIgrac1 ? 1 : 0);

        size_t h = h1;
        h = h * 1315423911u + h2;
        h = h * 1315423911u + h3;
        return h;
    }
};

double vjerovatnocaDeuce(double p) {
    double q = 1.0 - p;
    double p2 = p * p;
    double q2 = q * q;
    double nazivnik = p2 + q2;
    if (nazivnik == 0.0) {
        return 0.5;
    }
    return p2 / nazivnik;
}

double vjerovatnocaPobjedeGemaDP(const Stanje& s, double p1, double p2, unordered_map<KljucGema, double, HashKljucGema>& memo) {
    KljucGema kljuc;
    kljuc.poeniIgrac1 = s.poeniIgrac1;
    kljuc.poeniIgrac2 = s.poeniIgrac2;
    kljuc.serviraIgrac1 = s.serviraIgrac1;

    auto it = memo.find(kljuc);
    if (it != memo.end()) {
        return it->second;
    }

    if (jeKrajGema(s)) {
        if (s.poeniIgrac1 >= 4 && (s.poeniIgrac1 - s.poeniIgrac2) >= 2) {
            memo[kljuc] = 1.0;
            return 1.0;
        } else {
            memo[kljuc] = 0.0;
            return 0.0;
        }
    }

    double p;
    if (s.serviraIgrac1) {
        p = p1;
    } else {
        p = 1.0 - p2;
    }

    if (jeDeuce(s)) {
        double wd = vjerovatnocaDeuce(p);
        memo[kljuc] = wd;
        return wd;
    }

    if (jePrednostIgrac1(s)) {
        double wd = vjerovatnocaDeuce(p);
        double rezultat = p * 1.0 + (1.0 - p) * wd;
        memo[kljuc] = rezultat;
        return rezultat;
    }

    if (jePrednostIgrac2(s)) {
        double wd = vjerovatnocaDeuce(p);
        double rezultat = p * wd + (1.0 - p) * 0.0;
        memo[kljuc] = rezultat;
        return rezultat;
    }

    Stanje sDobio = s;
    sDobio.poeniIgrac1 = sDobio.poeniIgrac1 + 1;

    Stanje sIzgubio = s;
    sIzgubio.poeniIgrac2 = sIzgubio.poeniIgrac2 + 1;

    double rezultat = p * vjerovatnocaPobjedeGemaDP(sDobio, p1, p2, memo)
                    + (1.0 - p) * vjerovatnocaPobjedeGemaDP(sIzgubio, p1, p2, memo);

    memo[kljuc] = rezultat;
    return rezultat;
}

double vjerovatnocaPobjedeGema(const Stanje& s, double p1, double p2) {
    std::unordered_map<KljucGema, double, HashKljucGema> memo;
    return vjerovatnocaPobjedeGemaDP(s, p1, p2, memo);
}

void zavrsiGem(Stanje& s, bool igrac1DobioGem) {
    if (igrac1DobioGem) {
        s.gemoviIgrac1 = s.gemoviIgrac1 + 1;
    } else {
        s.gemoviIgrac2 = s.gemoviIgrac2 + 1;
    }

    s.poeniIgrac1 = 0;
    s.poeniIgrac2 = 0;

    if (s.serviraIgrac1) {
        s.serviraIgrac1 = false;
    } else {
        s.serviraIgrac1 = true;
    }
}

bool jeTieBreak(const Stanje& s) {
    if (s.gemoviIgrac1 == 6 && s.gemoviIgrac2 == 6) {
        return true;
    }
    return false;
}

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

bool jeKrajTieBreaka(const Stanje& s) {
    int a = s.poeniTieBreakIgrac1;
    int b = s.poeniTieBreakIgrac2;

    if (a >= 7 && (a - b) >= 2) return true;
    if (b >= 7 && (b - a) >= 2) return true;

    return false;
}

bool serviraIgrac1UTieBreaku(const Stanje& s) {
    bool osnovniServer = s.serviraIgrac1;
    int i = s.poeniTieBreakIgrac1 + s.poeniTieBreakIgrac2;

    if (i == 0) {
        return osnovniServer;
    }

    int blok = (i - 1) / 2;

    if (blok % 2 == 0) {
        if (osnovniServer) return false;
        return true;
    } else {
        return osnovniServer;
    }
}


double vjerovatnocaPobjedeTieBreakaDP(
    const Stanje& s,
    double p1,
    double p2,
    std::unordered_map<KljucTieBreak, double, HashKljucTieBreak>& memo
) {
    KljucTieBreak kljuc;
    kljuc.poeniTB1 = s.poeniTieBreakIgrac1;
    kljuc.poeniTB2 = s.poeniTieBreakIgrac2;
    kljuc.osnovniServerIgrac1 = s.serviraIgrac1;

    auto it = memo.find(kljuc);
    if (it != memo.end()) {
        return it->second;
    }

    if (jeKrajTieBreaka(s)) {
        if (s.poeniTieBreakIgrac1 >= 7 && (s.poeniTieBreakIgrac1 - s.poeniTieBreakIgrac2) >= 2) {
            memo[kljuc] = 1.0;
            return 1.0;
        } else {
            memo[kljuc] = 0.0;
            return 0.0;
        }
    }

    int ukupno = s.poeniTieBreakIgrac1 + s.poeniTieBreakIgrac2;
    if (ukupno >= 40) {
        memo[kljuc] = 0.5;
        return 0.5;
    }

    bool servira1 = serviraIgrac1UTieBreaku(s);

    double p;
    if (servira1) {
        p = p1;
    } else {
        p = 1.0 - p2;
    }

    Stanje sDobio = s;
    sDobio.poeniTieBreakIgrac1 = sDobio.poeniTieBreakIgrac1 + 1;

    Stanje sIzgubio = s;
    sIzgubio.poeniTieBreakIgrac2 = sIzgubio.poeniTieBreakIgrac2 + 1;

    double rezultat =
        p * vjerovatnocaPobjedeTieBreakaDP(sDobio, p1, p2, memo)
      + (1.0 - p) * vjerovatnocaPobjedeTieBreakaDP(sIzgubio, p1, p2, memo);

    memo[kljuc] = rezultat;
    return rezultat;
}

double vjerovatnocaPobjedeTieBreaka(const Stanje& pocetnoTB, double p1, double p2) {
    std::unordered_map<KljucTieBreak, double, HashKljucTieBreak> memo;
    return vjerovatnocaPobjedeTieBreakaDP(pocetnoTB, p1, p2, memo);
}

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

bool jeKrajSetaBezTieBreaka(const Stanje& s) {
    int a = s.gemoviIgrac1;
    int b = s.gemoviIgrac2;

    if (a >= 6 && (a - b) >= 2) return true;
    if (b >= 6 && (b - a) >= 2) return true;

    return false;
}


double vjerovatnocaPobjedeSetaDP(
    const Stanje& s,
    double p1,
    double p2,
    double vjerovatnocaP1DobijaGemKadServiraP1,
    double vjerovatnocaP1DobijaGemKadServiraP2,
    std::unordered_map<KljucSeta, double, HashKljucSeta>& memo
) {

    KljucSeta kljuc;
    kljuc.gemoviIgrac1 = s.gemoviIgrac1;
    kljuc.gemoviIgrac2 = s.gemoviIgrac2;
    kljuc.serviraIgrac1 = s.serviraIgrac1;

    auto it = memo.find(kljuc);
    if (it != memo.end()) {
        return it->second;
    }

    if (jeKrajSetaBezTieBreaka(s)) {
        if (s.gemoviIgrac1 >= 6 && (s.gemoviIgrac1 - s.gemoviIgrac2) >= 2) {
            memo[kljuc] = 1.0;
            return 1.0;
        } else {
            memo[kljuc] = 0.0;
            return 0.0;
        }
    }

    if (jeTieBreak(s)) {
        Stanje tb = s;
        tb.uTieBreaku = true;
        tb.poeniTieBreakIgrac1 = 0;
        tb.poeniTieBreakIgrac2 = 0;

        double rez = vjerovatnocaPobjedeTieBreaka(tb, p1, p2);

        memo[kljuc] = rez;
        return rez;
    }

    double q;
    if (s.serviraIgrac1) {
        q = vjerovatnocaP1DobijaGemKadServiraP1;
    } else {
        q = vjerovatnocaP1DobijaGemKadServiraP2;
    }

    Stanje sDobio = s;
    sDobio.gemoviIgrac1 = sDobio.gemoviIgrac1 + 1;
    if (sDobio.serviraIgrac1) sDobio.serviraIgrac1 = false;
    else sDobio.serviraIgrac1 = true;

    Stanje sIzgubio = s;
    sIzgubio.gemoviIgrac2 = sIzgubio.gemoviIgrac2 + 1;
    if (sIzgubio.serviraIgrac1) sIzgubio.serviraIgrac1 = false;
    else sIzgubio.serviraIgrac1 = true;

    double rezultat =
        q * vjerovatnocaPobjedeSetaDP(sDobio, p1, p2, vjerovatnocaP1DobijaGemKadServiraP1, vjerovatnocaP1DobijaGemKadServiraP2, memo)
      + (1.0 - q) * vjerovatnocaPobjedeSetaDP(sIzgubio, p1, p2, vjerovatnocaP1DobijaGemKadServiraP1, vjerovatnocaP1DobijaGemKadServiraP2, memo);

    memo[kljuc] = rezultat;
    return rezultat;
}

double vjerovatnocaPobjedeSeta(const Stanje& s, double p1, double p2) {
    Stanje startGem1;
    startGem1.poeniIgrac1 = 0;
    startGem1.poeniIgrac2 = 0;
    startGem1.serviraIgrac1 = true;

    Stanje startGem2;
    startGem2.poeniIgrac1 = 0;
    startGem2.poeniIgrac2 = 0;
    startGem2.serviraIgrac1 = false;

    double vjerovatnocaP1DobijaGemKadServiraP1 = vjerovatnocaPobjedeGema(startGem1, p1, p2);
    double vjerovatnocaP1DobijaGemKadServiraP2 = vjerovatnocaPobjedeGema(startGem2, p1, p2);

    std::unordered_map<KljucSeta, double, HashKljucSeta> memo;
    return vjerovatnocaPobjedeSetaDP(s, p1, p2,
    vjerovatnocaP1DobijaGemKadServiraP1,
    vjerovatnocaP1DobijaGemKadServiraP2,
    memo);
}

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
        size_t h = hash<int>()(k.setoviIgrac1);
        h = h * 1315423911u + hash<int>()(k.setoviIgrac2);
        h = h * 1315423911u + hash<int>()(k.serviraIgrac1 ? 1 : 0);
        return h;
    }
};

double vjerovatnocaPobjedeMecaDP(
    int s1,
    int s2,
    bool serviraIgrac1,
    int potrebniSetovi,
    double vjerovatnocaSetaServis1,
    double vjerovatnocaSetaServis2,
    unordered_map<KljucMeca, double, HashKljucMeca>& memo
) {
    if (s1 == potrebniSetovi) return 1.0;
    if (s2 == potrebniSetovi) return 0.0;

    KljucMeca k{ s1, s2, serviraIgrac1 };
    auto it = memo.find(k);
    if (it != memo.end()) return it->second;

    double q = serviraIgrac1 ? vjerovatnocaSetaServis1
                             : vjerovatnocaSetaServis2;

    double rezultat =
        q * vjerovatnocaPobjedeMecaDP(
                s1 + 1, s2,
                !serviraIgrac1,
                potrebniSetovi,
                vjerovatnocaSetaServis1,
                vjerovatnocaSetaServis2,
                memo
            )
      + (1.0 - q) * vjerovatnocaPobjedeMecaDP(
                s1, s2 + 1,
                !serviraIgrac1,
                potrebniSetovi,
                vjerovatnocaSetaServis1,
                vjerovatnocaSetaServis2,
                memo
            );

    memo[k] = rezultat;
    return rezultat;
}

double vjerovatnocaPobjedeMeca(
    const Stanje& s,
    int bestOf,
    double p1,
    double p2
) {
    int potrebniSetovi = (bestOf == 5) ? 3 : 2;

    if (s.setoviIgrac1 >= potrebniSetovi) return 1.0;
    if (s.setoviIgrac2 >= potrebniSetovi) return 0.0;

    Stanje pocetnoZaSljedeciSet1;
    pocetnoZaSljedeciSet1.gemoviIgrac1 = 0;
    pocetnoZaSljedeciSet1.gemoviIgrac2 = 0;
    pocetnoZaSljedeciSet1.poeniIgrac1 = 0;
    pocetnoZaSljedeciSet1.poeniIgrac2 = 0;
    pocetnoZaSljedeciSet1.uTieBreaku = false;
    pocetnoZaSljedeciSet1.poeniTieBreakIgrac1 = 0;
    pocetnoZaSljedeciSet1.poeniTieBreakIgrac2 = 0;
    pocetnoZaSljedeciSet1.serviraIgrac1 = true;

    Stanje pocetnoZaSljedeciSet2 = pocetnoZaSljedeciSet1;
    pocetnoZaSljedeciSet2.serviraIgrac1 = false;

    double S1 = vjerovatnocaPobjedeSeta(pocetnoZaSljedeciSet1, p1, p2);
    double S2 = vjerovatnocaPobjedeSeta(pocetnoZaSljedeciSet2, p1, p2);

    unordered_map<KljucMeca, double, HashKljucMeca> memo;

    double PsetTrenutni = vjerovatnocaPobjedeSeta(s, p1, p2);

    bool serverSljedeciSet = !s.serviraIgrac1;

    double akoDobijeSet = vjerovatnocaPobjedeMecaDP(
        s.setoviIgrac1 + 1,
        s.setoviIgrac2,
        serverSljedeciSet,
        potrebniSetovi,
        S1, S2,
        memo
    );

    double akoIzgubiSet = vjerovatnocaPobjedeMecaDP(
        s.setoviIgrac1,
        s.setoviIgrac2 + 1,
        serverSljedeciSet,
        potrebniSetovi,
        S1, S2,
        memo
    );

    return PsetTrenutni * akoDobijeSet + (1.0 - PsetTrenutni) * akoIzgubiSet;
}


std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace((unsigned char)s[start])) {
        start++;
    }

    size_t end = s.size();
    while (end > start && std::isspace((unsigned char)s[end - 1])) {
        end--;
    }

    return s.substr(start, end - start);
}


bool ucitajPBaseH2H(
    const std::string& filename,
    const std::string& igrac1,
    const std::string& igrac2,
    double& p1_base,
    double& p2_base
) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ne mogu otvoriti fajl: " << filename << std::endl;
        return false;
    }

    std::string line;
    std::getline(file, line); // preskoči header

    // alfabetno sortiraj imena (kao u CSV)
    std::string a = igrac1 < igrac2 ? igrac1 : igrac2;
    std::string b = igrac1 < igrac2 ? igrac2 : igrac1;

    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string csv_p1, csv_p2, csv_p1base, csv_p2base;

        std::getline(ss, csv_p1, ',');
        std::getline(ss, csv_p2, ',');
        std::getline(ss, csv_p1base, ',');
        std::getline(ss, csv_p2base, ',');

        csv_p1 = trim(csv_p1);
        csv_p2 = trim(csv_p2);

        if (csv_p1 == a && csv_p2 == b) {
            double base1 = std::stod(csv_p1base);
            double base2 = std::stod(csv_p2base);

            // mapiraj nazad na redoslijed koji je korisnik unio
            if (igrac1 == a) {
                p1_base = base1;
                p2_base = base2;
            } else {
                p1_base = base2;
                p2_base = base1;
            }

            return true;
        }
    }

    return false; // nije pronađen par
}




int main() {
    std::string igrac1, igrac2;

    std::cout << "Unesi ime igraca 1: ";
    std::getline(std::cin, igrac1);

    std::cout << "Unesi ime igraca 2: ";
    std::getline(std::cin, igrac2);

    double p1_base, p2_base;

    bool ok = ucitajPBaseH2H(
        "h2h_2024_pbase_simple.csv",
        igrac1,
        igrac2,
        p1_base,
        p2_base
    );

    if (!ok) {
        std::cerr << "H2H podaci nisu pronadjeni, koristi se default." << std::endl;
        p1_base = 0.62;
        p2_base = 0.62;
    }

    std::cout << "p1_base = " << p1_base << std::endl;
    std::cout << "p2_base = " << p2_base << std::endl;

    Stanje s;
    s.gemoviIgrac1 = 3;
    s.gemoviIgrac2 = 2;
    cout<<vjerovatnocaPobjedeMeca(s, 5, p1_base, p2_base);

    getch();
    return 0;
    
}