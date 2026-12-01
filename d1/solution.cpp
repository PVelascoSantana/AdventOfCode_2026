#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

//Función para ordenar el mapa
bool comparar(pair<int, int> a, pair<int, int> b){
    return a.second > b.second;
}

//Función principal
pair<int, int> product_of_three(vector<int>& values, int k){
    pair<int, int> result{1, 1};
    unordered_map<int, int> freqs;

    //Ordenar frecuencias
    for(int i = 0; i < values.size(); ++i)
        freqs[values[i]]++;

    //Asignar frecuencias a un vector de pares
    vector<pair<int, int>> sorted_freqs(freqs.begin(), freqs.end());
    
    //Ordenar los pares en función de sus frecuencias usando "comparar"
    sort(sorted_freqs.begin(), sorted_freqs.end(), comparar);

    for(int i = 0; i < k && i < sorted_freqs.size(); ++i){
        result.first *= sorted_freqs[i].first; //Los k de arriba son los k más frecuentes
        result.second *= sorted_freqs[sorted_freqs.size() - 1 - i].first; //Los k de abajo son los k menos frecuentes
    }

    return result;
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

    vector<int> valores;
    int numero;

    while (fichero >> numero)
        valores.push_back(numero);

    pair<int, int> resultado = product_of_three(valores, 3);

    cout << "El producto de los tres valores más repetido es: " << resultado.first << "\n";
    cout << "El producto de los tres valores menos repetido es: " << resultado.second << "\n";

    return 0;
}