#include <iostream>
#include "tennis.hpp"
#include "tennis.cpp"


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
    int gemoviIgrac1, gemoviIgrac2;
    int setoviIgrac1, setoviIgrac2;
    
    std::cout<<"Trenutno stanje meca:"<<std::endl;
    std::cout<<"Gemovi igrac 1: ";
    std::cin>>gemoviIgrac1;
    std::cout<<"Gemovi igrac 2: ";
    std::cin>>gemoviIgrac2;
    std::cout<<"Setovi igrac 1: ";
    std::cin>>setoviIgrac1;
    std::cout<<"Setovi igrac 2: ";
    std::cin>>setoviIgrac2;

    std::cout<<"igra best of 5 ili best of 3? (unesi 5 ili 3): ";
    int bestOf;
    std::cin>>bestOf;
    std::cout<<"Servira igrac 1? (1 - da, 0 - ne): ";
    int serviraPrvi;
    std::cin>>serviraPrvi;

    std::cout<<"-------------------------------------"<<std::endl;
    
    Stanje s;
    s.gemoviIgrac1 = gemoviIgrac1;
    s.gemoviIgrac2 = gemoviIgrac2;
    s.setoviIgrac1 = setoviIgrac1;
    s.setoviIgrac2 = setoviIgrac2;
    s.serviraIgrac1 = (serviraPrvi == 1);
    std::cout<<"Vjerovatnoca pobjede igraca 1: " << vjerovatnocaPobjedeMeca(s, bestOf, p1_base, p2_base);

    getch();
    return 0;
}