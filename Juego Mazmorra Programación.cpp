#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <fstream>


using namespace std;

//Desplegar menu inicial
int EleccionMenu;

int DesplegarMenu(){
	cout<< "----JUEGO DE MAZMORRA"<<endl;
	cout<< "Menu de juego: "<<endl;
	cout<<"1. Nueva partida"<<endl;
	cout<<"2. Reanudar partida"<<endl;
	cout<<"3. Estadisticas y rankings"<<endl;
	cout<<"4. Cerrar y salir"<<endl;
	cout<<"Escribe el numero de la opcion que desees"<<endl;

	if (!(cin >> EleccionMenu)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        EleccionMenu = 0;
    }
	cout<<endl;
	return EleccionMenu;
}

//Cargar el nivel que se va a jugar

vector<vector<char> > cargarNivel(string nombreNivel) {

    vector<vector<char> > matriz;

    string ruta = "niveles predeterminados/" + nombreNivel;
	ifstream archivo(ruta.c_str());

    if (!archivo.is_open()) {
        cout << "Error al abrir el nivel." << endl;
        return matriz;
    }

    string linea;

    while (getline(archivo, linea)) {

        vector<char> fila;

        for (int i = 0; i < linea.size(); i++) {
            fila.push_back(linea[i]);
        }

        matriz.push_back(fila);
    }

    archivo.close();

    return matriz;
}

//Mostrar el nivel cargado en la consola
void mostrarNivel(const vector<vector<char> >& matriz) {

    for (int i = 0; i < matriz.size(); i++) {

        for (int j = 0; j < matriz[i].size(); j++) {
            cout << matriz[i][j];
        }

        cout << endl;
    }
}




void GuardarPartida(){
	
}


int main () {
	bool ejecucion = true;
	
	while(ejecucion){
		
		DesplegarMenu();
		switch(EleccionMenu){
			case 1:
				
				
				break;
			case 2:
				
				
				break;
			case 3:
				
				
				break;
			case 4:
				
				ejecucion = false;
				cout<<"JUEGO CERRADO";
				break;
			default:
				
				
				cout<<"Comando invalido. Ingrese una opcion valida. \n "<<endl;
				break;
		}
	}
	
}
