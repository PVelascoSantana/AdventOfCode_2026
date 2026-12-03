#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int cuenta_cuadrados(vector<string>& grid){
    if(grid.empty()) return 0;
    
    int total = 0;

    for(int i = 0; i < grid.size(); ++i){
        for(int j = 0; j < grid[i].length(); ++j){
            if(grid[i][j] == '#'){
                for(int k = 1; i+k < grid.size() && j+k < grid[i].length(); ++k){
                    if(grid[i+k][j] == '#' && grid[i][j+k] == '#' && grid[i+k][j+k] == '#')
                        total++;
                }
            }
        }
    }

    return total;
}

bool dentro_matriz(const vector<string>& grid, pair<int, int> p){
    return p.first >= 0 && p.first < grid.size() && p.second >= 0 && p.second < grid[p.first].size();
}

int cuenta_cuadrados_rotados(vector<string>& grid){
    if(grid.empty()) return 0;

    int total = 0;

    vector<pair<int, int>> coordenadas_a;

    for(int i = 0; i < grid.size(); ++i){
        for(int j = 0; j < grid[i].size(); ++j){
            if(grid[i][j] == '#'){
                pair<int, int> aux{i, j};
                coordenadas_a.push_back(aux);
            }
        }
    }

    if(coordenadas_a.empty()) return 0; 

    for(int i = 0; i < coordenadas_a.size(); ++i){
        for(int j = 0; j < coordenadas_a.size(); ++j){
            if(i == j) continue;

            pair<int, int> arbol_A = coordenadas_a[i];
            pair<int, int> arbol_B = coordenadas_a[j];

            pair<int, int> v_AB{(arbol_B.first - arbol_A.first), (arbol_B.second - arbol_A.second)};

            pair<int, int> rotado{-v_AB.second, v_AB.first};

            pair<int, int> arbol_C{arbol_A.first + rotado.first, arbol_A.second + rotado.second};
            pair<int, int> arbol_D{arbol_B.first + rotado.first, arbol_B.second + rotado.second};

            if(dentro_matriz(grid, arbol_C) && dentro_matriz(grid, arbol_D) && grid[arbol_C.first][arbol_C.second] == '#' && grid[arbol_D.first][arbol_D.second] == '#')
                total++;
        }
    }


    return total / 4;
}

int main(int argc, char* argv[]){
    if(argc != 2){
    cerr << "Uso: " << argv[0] << " <fichero>" << endl;
    return 1;
    }

    ifstream fichero(argv[1]);

    if(!fichero.is_open()){
        cerr << "Error al abrir el fichero" << endl;
        return 1;
    }

    vector<string> input;
    string line;

    while (getline(fichero, line))
        input.push_back(line);


    int total = cuenta_cuadrados(input);
    int total_rotados = cuenta_cuadrados_rotados(input);

    cout << "Se tienen en total: " << total << " cuadrados" << "\n";
    cout << "Se tienen en total: " << total_rotados << " cuadrados incluyendo rotados" << "\n";

    return 0;
}