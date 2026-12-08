#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <fstream>


using namespace std;

//---------INICIO FUNCIONES---------


int EleccionMenu;

struct variable_jugador //Definición del estado del jugador como variable compuesta
{
	int posicion_fila;
	int posicion_columna;
	int vidas;
	int llaves;
	int tesoros;
};

//Desplegar menú inicial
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

vector<vector<char>> cargarNivel(string nombreNivel) {

    vector<vector<char> > matriz;

    string ruta = "Niveles predeterminados/" + nombreNivel;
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

//Dibujar jugador

void dibujar_jugador(const vector<vector<char>>& mapa, const variable_jugador& jugador){
	for(i=0;i<(int)mapa.size();i++){
		for(j=0;j<(int)mapa[i].size();j++){

			if(i==jugador.posicion_fila && j==jugador.posicion_columna){
				cout<<'P';
			}
			else{
				cout<<mapa[i][j];	
			}
		}
	}
}


//Movimiento del jugador

void mover_jugador(const vector<vector<char>>& mapa, variable_jugador& jugador, char tecla){

	int nueva_fila=jugador.posicion_fila;
	int nueva_columna=jugador.posicion_columna;

	if(tecla=='w'||tecla=='W'){
		nueva_fila--;
	}
	else if (tecla=='s'||tecla=='S')
	{
		nueva_fila++;
	}
	else if (tecla=='d'||tecla=='D')
	{
		nueva_columna++;
	}
	else if (tecla=='s'||tecla=='S')
	{
		nueva_columna--;
	}
	else{
		cout<<"Tecla nó valida para movimiento"<<endl;
		return;
	}
	
	
	
	
}

//Opción 1 del menú: Iniciar una nueva partida

void iniciar_partida(){

	vector<vector<char>> mapa=cargarNivel("Nivel 1.txt");

	if(mapa.empty()){
		cout<<"No se pudo iniciar la partida, no hay nivel a cargar"<<endl;
		return;
	}
	variable_jugador jugador;
	jugador.posicion_fila=1;
	jugador.posicion_columna=1;
	jugador.vidas=3;
	jugador.llaves=0;
	jugador.tesoros=0;

	for(int i=0;i<(int)mapa.size();i++){
		for(int j=0;j<(int)mapa[i].size();j++){
			if(mapa[i][j]=='P'){
				jugador.posicion_fila=i;
				jugador.posicion_columna=j;
				mapa[i][j]='.';
			}
		}
	}

	bool jugando=true;
	while(jugando){
		mostrarNivel(mapa);
		cout<<"Vidas: "<<jugador.vidas;
		cout<<"--Llaves: "<<jugador.llaves;
		cout<<"--Tesoros: "<<jugador.tesoros<<endl;

		char tecla;
		cout<<"Mover con WASD o presionar Q para salir al menú: ";
		cin>>tecla;

		if(tecla=='q'||tecla=='Q'){
			jugando=false;
		}
		else{
			//poner acá la condicional para verificar si la sgte posición es una pared, tesoro, etc :v
		}
	}

}

void GuardarPartida(){
	
}

//---------FIN FUNCIONES---------

//ALGORITMO PRINCIPAL


int main () {
	bool ejecucion = true;
	
	while(ejecucion){
		
		DesplegarMenu();
		switch(EleccionMenu){
			case 1:
				iniciar_partida();
				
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
