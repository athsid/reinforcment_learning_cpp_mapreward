#include <iostream>
#include <fstream>
#include <vector>
#include <utility>
#include <random>
#include <algorithm>

#define MAP_DEF_SIZE 10
#define REWARD_DEF_N 1
#define HOLE_DEF_N   5

typedef struct {
    int next_state;
    float reward;
    bool done;
} StepResult;

class Case{

private :
    bool hole;
    bool reward;
    bool player;

public :
    Case();
    void set_player(bool b){player=b;}
    void set_hole(bool b){hole=b;}
    void set_reward(bool b){reward=b;}
    bool is_occupied(){return player or hole or reward;}
    bool is_player(){return player;}
    bool is_reward(){return reward;}
    bool is_hole(){return hole;}
    ~Case();
};

Case::Case(){
    hole = false;
    reward = false;
    player = false;
}


Case::~Case(){}



class Map {

private:

    std::vector<std::vector<Case>> grid;
    int size;


public: 
    Map(int size = MAP_DEF_SIZE, int n_reward = REWARD_DEF_N, int n_holes = HOLE_DEF_N);
    Map(std::string fichier_name);
    void show(bool save = false);
    
    int get_state_index(int x, int y) {return y*size+x;}
    ~Map();
};

Map::Map(int size, int n_reward, int n_holes){

    //Initialiser le générateur avec un grain (seed) basé sur le temps
    std::random_device rd;  
    std::mt19937 gen(rd()); 

    //resize la grid
    grid.resize(size, std::vector<Case>(size));
    this->size = size;

    //poser le joueur en 0,0
    grid[0][0].set_player(true);

    //Définir la distribution (bornes incluses)
    std::uniform_int_distribution<> distrib(0, size - 1);

    // poser les rewards quelque part au hasard
    for(int i = 0; i<n_reward; i++){

        int x = 0, y = 0;
        while(grid[x][y].is_occupied()){
            x = distrib(gen);
            y = distrib(gen);
        }
        grid[x][y].set_reward(true);
    }

    // poser les holes quelque part au hasard
    for(int i = 0; i<n_holes; i++){

        int x = 0, y = 0;
        while(grid[x][y].is_occupied()){
            x = distrib(gen);
            y = distrib(gen);
        }
        grid[x][y].set_hole(true);
    }

}

Map::Map(std::string fichier_name) {
    std::ifstream fichier(fichier_name);
    if (!fichier.is_open()) {
        std::cerr << "Erreur : Impossible d'ouvrir " << fichier_name << std::endl;
        return;
    }

    std::vector<Case> ligneActuelle;
    char c1, c2;

    while (fichier.get(c1)) {
        // Si on croise un retour à la ligne, on a fini une rangée
        if (c1 == '\n') {
            if (!ligneActuelle.empty()) {
                grid.push_back(ligneActuelle);
                ligneActuelle.clear();
            }
            continue;
        }

        // On lit le deuxième caractère du binôme (l'espace ou le code)
        if (fichier.get(c2)) {
            Case nouvelleCase;

            // Analyse du premier caractère (ton switch !)
            switch (c1) {
                case 'P':
                    nouvelleCase.set_player(true);
                    break;
                case 'H':
                    nouvelleCase.set_hole(true);
                    break;
                case 'R':
                    nouvelleCase.set_reward(true);
                    break;
                case 'V': // Joueur sur une Victoire/Reward
                    nouvelleCase.set_player(true);
                    nouvelleCase.set_reward(true);
                    break;
                case '*':
                    // Case vide, rien à faire (déjà false par défaut)
                    break;
            }
            
            ligneActuelle.push_back(nouvelleCase);
        }

        //modifier la taille de la map
        this->size = grid.size();
    }
    
    // Sécurité pour la dernière ligne si le fichier ne finit pas par \n
    if (!ligneActuelle.empty()) {
        grid.push_back(ligneActuelle);
    }

    fichier.close();
}

void Map::show(bool save){
    std::string print = "";

    for (std::vector<Case> x : grid){
        for (Case y : x){
            if (y.is_player() && y.is_reward()){print += "V ";}
            else if (y.is_player() && y.is_hole()){print += "H ";}
            else if (y.is_player()){print += "P ";}
            else if (y.is_hole()){print += "H ";}
            else if (y.is_reward()){print += "R ";}
            else{print += "* ";}
        }
        print += "\n";
    }
    std::cout<<print;

    if(save){
        std::ofstream fichier("map.txt");
        fichier<<print;
        fichier.close();
    }
}

Map::~Map(){}

int main(){

    Map map = Map("map.txt");
    map.show(true);

    

    return 0;
}