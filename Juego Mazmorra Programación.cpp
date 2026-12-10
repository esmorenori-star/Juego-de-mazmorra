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
	for(int i=0;i<(int)mapa.size();i++){
		for(int j=0;j<(int)mapa[i].size();j++){

			if(i==jugador.posicion_fila && j==jugador.posicion_columna){
				cout<<'P';
			}
			else{
				cout<<mapa[i][j];	
			}
		}
		cout<<endl;
	}
}


//Movimiento del jugador

void mover_jugador(vector<vector<char>>& mapa, variable_jugador& jugador, char tecla){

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
	else if (tecla=='a'||tecla=='A')
	{
		nueva_columna--;
	}
	else{
		cout<<"Tecla no válida para movimiento"<<endl;
		return;
	}



	if( nueva_fila<0 || nueva_fila >=(int)mapa.size() || nueva_columna<0 || nueva_columna>=(int)mapa[nueva_fila].size()){
		cout<<"No puedes salirte del mapa."<<endl;
		return;
	}

	char direccion=mapa[nueva_fila][nueva_columna]; //Variable que guarda lo que hay en la posición a la que se dirige

	if(direccion=='#'){ //Colisión con pared
		cout<<"Hay una pared, no se puede avanzar."<<endl;
		return;
	}
	
	//Actualización de posición
	jugador.posicion_fila=nueva_fila;
	jugador.posicion_columna=nueva_columna;

	//Verificación de contenido de casillas

	if(direccion=='$'){
		jugador.tesoros++;
		mapa[nueva_fila][nueva_columna]='.';
		cout<<"Recogiste un tesoro."<<endl;

	}
	else if (direccion=='^')
	{
		jugador.vidas--;
		cout<<"Caíste en una trampa, -1 vida."<<endl;
	}
	else if (direccion=='K')
	{
		jugador.llaves++;
		mapa[nueva_fila][nueva_columna]='.';
		cout<<"¡Has encontrado una llave!"<<endl;
	}
	else if (direccion=='E')
	{
		if(jugador.llaves==0){
			cout<<"Encontraste la salida, pero no tienes llaves en tu inventario."<<endl;

		}else{
			cout<<"Felicidades, has encontrado la salida."<<endl;
		}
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
		dibujar_jugador(mapa,jugador);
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
			mover_jugador(mapa,jugador,tecla);

			if(jugador.vidas<=0){
				cout<<"Te quedaste sin vidas, fin del juego."<<endl;
				jugando=false;
			}
		}
	}

}
//Función para guardar los niveles ya jugados
void GuardarPartida(const string& nombreNivel){
	ifstream lectura("niveles_jugados.txt");
	string nivelRegistrado;

	while(getline(lectura,nivelRegistrado)){

		if(nivelRegistrado == nombreNivel){
			lectura.close();

			return;
		}
	}
	lectura.close();
//se abre el archivo en modo ios::app (append) para añadir el final sin borrar lo anterior
	ofstream archivo("niveles_jugados.txt", ios::app);
//se verifica que el archivo se haya abierto correctamente antes de escribir
	if(archivo.is_open()){
		archivo << nombreNivel << endl;//guarda el identificador del nivel jugado 
        archivo.close();

	}else{
		cout << "Error al abrir niveles_jugados.txt para guardar el progreso." <<endl;

	}


	
}

//---------FIN FUNCIONES---------

//ALGORITMO PRINCIPAL


int main () {
	bool ejecucion = true;// Controla si el programa sigue activo en el menú principal
	
	while(ejecucion){
		
		DesplegarMenu();// Muestra las opciones y actualiza EleccionMenu
		switch(EleccionMenu){
			case 1:// Inicia una nueva partida (y registra el nivel jugado desde iniciar_partida)
				iniciar_partida();
				
				break;
			case 2:// Pendiente: lógica para reanudar partida guardada
				
				
				break;
			case 3:// Pendiente: mostrar estadísticas y ranking del juego
				
				
				break;
			case 4:// Finaliza el bucle principal y cierra el juego
				
				ejecucion = false;
				cout<<"JUEGO CERRADO";
				break;
			default:// Captura números fuera de rango o entradas no válidas
				
				
				cout<<"Comando invalido. Ingrese una opcion valida. \n "<<endl;
				break;
		}
	}
	
}
