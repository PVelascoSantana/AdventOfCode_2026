#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>

using namespace std;

const string terreno = "roygbv";

vector<char> optimiza_recorrido(vector<char>& recorrido){
    vector<char> optimizado(recorrido.size());
    vector<int> frecuencias(6);

    //Crear un mapa de frecuencias
    for(int i = 0; i < recorrido.size(); ++i)
        frecuencias[terreno.find(recorrido[i])]++;
    
    int actual = terreno.find('r');

    for(int i = 0; i < optimizado.size(); ++i){
        for(int j = 0; j < terreno.length(); ++j){
            int candidato = (actual - j + 6) % 6;

            if(frecuencias[candidato] > 0){
                optimizado[i] = terreno[candidato];
                frecuencias[candidato]--;
                actual = candidato;
                break;
            }
        }
    }

    return optimizado;
}

int distancia_recorrida(vector<char>& recorrido){
    int distancia_total = 0;
    int actual = terreno.find('r');

    for(int i = 0; i < recorrido.size(); ++i){
        int siguiente = terreno.find(recorrido[i]);
        int distancia = (siguiente - actual + 6) % 6;
        
        if(distancia == 0) distancia = 6;

        distancia_total += distancia;
        actual = siguiente;
    }

    return distancia_total;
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

    vector<char> valores;
    char siguiente;

    while (fichero >> siguiente)
        valores.push_back(siguiente);

    int distancia_total = distancia_recorrida(valores);

    cout << "La distancia total recorrida es: " << distancia_total << "\n";

    vector<char> optimizado = optimiza_recorrido(valores);

    int distancia_total_op = distancia_recorrida(optimizado);

    cout << "La distancia total recorrida es: " << distancia_total_op << "\n";

    return 0;
}