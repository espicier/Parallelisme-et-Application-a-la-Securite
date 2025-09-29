#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstring>
#include <map>
#include <omp.h>
#include "constants.h"

extern "C" {
    #include "md5.h"
}


int main() {

    std::vector<std::string> mdp_admin_systems(5);

    std::ifstream fichier("high_frequency_passwords_list.txt");
    if (!fichier.is_open()) {
        perror("Erreur lors de l'ouverture du fichier");
        return EXIT_FAILURE;
    }

    const char * systems[5] = {SYSTEM_1, SYSTEM_2, SYSTEM_3, SYSTEM_4, SYSTEM_5};
    std::vector<long> i_system_value(5);

    std::vector<long> i_values(5);
    for (int j = 1; j < 6; j++) {
        i_values[j - 1] = 40000000 * j;
    }

    std::vector<std::string> mdp_to_test(10); // stockage des mdp les + utilisés 
    std::string ligne;
    for (int k = 0; k < 10; k++) {
        if (std::getline(fichier, ligne)) {
            mdp_to_test[k] = ligne;
        }
    }

    #pragma omp parallel shared(systems, i_system_value, i_values, mdp_to_test) {
        // DETERMINER VALEUR DE I DE CHAQUE SYSTEME
        #pragma omp for schedule(dynamic,1)
        for(int z = 0; z < 5; z++){

            std::ifstream current_system(systems[z]);
            if (!current_system.is_open()) {
                perror("Erreur lors de l'ouverture du fichier");
                return EXIT_FAILURE;
            }

            std::vector<std::string> mdp_system(10); // stockage des mdp du système
            std::string ligne;
            for (int h = 0; h < 10; h++) {
                if (std::getline(current_system, ligne)) {
                    mdp_system[h] = ligne;
                }   
            }

            // pour chaque mot de passe parmi les 3 + utilisés
            #pragma omp for scheduled(dynamic,1) shared(mdp_system)
            for(int t = 0 ; t < 3; t++){ 
                // variables suivantes private auto car dans la boucle for
                int size = mdp_to_test[t].size() + 1;
                unsigned char * valeur_initiale = new unsigned char[ size ]; 
                bool find = 0;

                std::memcpy(valeur_initiale, mdp_to_test[t].c_str(), size ); // valeur initiale = mot de passe en clair
                unsigned char mon_hash[MD5_HASHBYTES];
                unsigned char hash_suivant[MD5_HASHBYTES];
                calcul_md5(valeur_initiale , sizeof valeur_initiale , mon_hash);

                // pour chaque valeur de i
                // pas possible de paralléliser ici sous peine de risquer de faire des calculs de chaine de hachés inutiles
                for (int r = 0; r < 5; r++) {

                    // calcul de la chaine de haches
                    for (int i = 0; i < i_values[r]; i++){ 
                        calcul_md5(mon_hash, MD5_HASHBYTES, hash_suivant);
                        std::memcpy(mon_hash, hash_suivant, MD5_HASHBYTES);
                    }

                    std::string mon_hash_str = reinterpret_cast<char*>(mon_hash);
                    for(int l = 0; l < mdp_system.size() ; l++){ // parcourir mdp système
                        if(mdp_system[l].compare(mon_hash_str) == 0){ // si on trouve dans le fichier du système la valeur obtenue : bingo !
                            #pragma omp critical {
                                std::cout << "valeur de i du système" << z << "trouvée" << i_values[r] << std::endl;
                                i_system_value[z] = i_values[r];
                                find = 1;
                                break;
                            }
                        }
                    } 
                    if(find==1){
                        break;
                    }
                }
            }

            // TROUVER MDP ADMIN DE CHAQUE SYSTEME
            // pour chaque système et sa valeur de i associée

            std::ifstream current_system(systems[z]);
            if (!current_system.is_open()) {
                perror("Erreur lors de l'ouverture du fichier");
                return EXIT_FAILURE;
            }

            std::string hash_mdp_admin;
            std::getline(current_system, hash_mdp_admin); // on récupère la 1ere ligne = hash mdp administrateur

            #pragma omp for scheduled(dynamic, 1) shared(hash_mdp_admin)
            for(int a = 0; a < 10; a++){ // pour chaque mdp de la liste des plus fréquents
                std::string mdp_courant_str = mdp_to_test[a];
                const char * mdp_courant = mdp_courant_str.c_str();

                int size_init = mdp_courant_str.size() + 1;
                unsigned char * valeur_initiale_hash = new unsigned char[ size_init ]; 

                std::memcpy(valeur_initiale_hash, mdp_courant, size_init ); // valeur initiale = mot de passe en clair
                unsigned char hash_mdp[MD5_HASHBYTES];
                unsigned char hash_mdp_suivant[MD5_HASHBYTES];
                calcul_md5(valeur_initiale_hash , sizeof valeur_initiale_hash , hash_mdp);

                for(int i = 0; i < i_system_value[z]; i++){ // autant d'itérations que la valeur de i du système
                    calcul_md5(hash_mdp, MD5_HASHBYTES, hash_mdp_suivant);
                    std::memcpy(hash_mdp, hash_mdp_suivant, MD5_HASHBYTES);
                }
                std::string hash_mdp_str = reinterpret_cast<char*>(hash_mdp);
            
                if(hash_mdp_admin.compare(hash_mdp_str)==0){
                    #pragma omp critical {
                        std::cout << "mot de passe admin trouvé :" << mdp_courant_str << std::endl;
                        mdp_admin_systems[z] = mdp_courant_str;
                        break;
                    }
                }
            }


        }
    } 
    
    return EXIT_SUCCESS;

}
