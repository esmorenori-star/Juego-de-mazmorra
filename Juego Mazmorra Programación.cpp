#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <fstream>
#include <sstream>
#include <chrono>
#include <algorithm>

using namespace std;

//---------INICIO FUNCIONES---------

int EleccionMenu;

struct variable_jugador
{
    int posicion_fila;
    int posicion_columna;
    int vidas;
    int llaves;
    int tesoros;
};

struct registro_ranking{
	string n_usuario;
	int nivel;
	int tesoros;
	int tiempo_s;
};

// Desplegar menu inicial
int DesplegarMenu(){
    cout<<"----JUEGO DE MAZMORRA"<<endl;
    cout<<"Menu de juego: "<<endl;
    cout<<"1. Nueva partida"<<endl;
    cout<<"2. Reanudar partida"<<endl;
    cout<<"3. Estadisticas y rankings"<<endl;
    cout<<"4. Cerrar y salir"<<endl;
    cout<<"Escribe el numero de la opcion que desees"<<endl;

    if (!(cin >> EleccionMenu)) {
        if(cin.eof()) return 4;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        EleccionMenu = 0;
    }
    cout<<endl;
    return EleccionMenu;
}

// Cargar el nivel que se va a jugar
vector<vector<char> > cargarNivel(string nombreNivel) {
    vector<vector<char> > matriz;
    string ruta = "Niveles predeterminados/" + nombreNivel;
    ifstream archivo(ruta.c_str());

    if (!archivo.is_open()) {
        cout << "Error al abrir " << ruta << endl;
        return matriz;
    }

    string linea;
    while (getline(archivo, linea)) {
        vector<char> fila;
        for (int i = 0; i < (int)linea.size(); i++) {
            fila.push_back(linea[i]);
        }
        matriz.push_back(fila);
    }
    archivo.close();
    return matriz;
}

// Mostrar el nivel cargado en la consola
void mostrarNivel(const vector<vector<char> >& matriz) {
    for (int i = 0; i < (int)matriz.size(); i++) {
        for (int j = 0; j < (int)matriz[i].size(); j++) {
            cout << matriz[i][j];
        }
        cout << endl;
    }
}

// FUNCION RECURSIVA (Niebla de guerra):
// Propaga la vision del jugador casilla por casilla segun su alcance de "vision".
// Revela las paredes con las que choca, pero no atraviesa muros para ver el otro lado.
void revelar_niebla_recursiva(const vector<vector<char> >& mapa, vector<vector<bool> >& niebla, int fila, int col, int alcance) {
    // Caso base 1: fuera de los limites del mapa o sin alcance restante
    if (fila < 0 || fila >= (int)mapa.size() || col < 0 || col >= (int)mapa[fila].size() || alcance < 0) {
        return;
    }

    // Marca la casilla actual como explorada
    niebla[fila][col] = true;

    // Caso base 2: si es una pared '#', se muestra el muro pero la luz no pasa a traves de el
    if (mapa[fila][col] == '#') {
        return;
    }

    // Llamadas recursivas hacia las 4 direcciones adyacentes reduciendo el alcance
    revelar_niebla_recursiva(mapa, niebla, fila - 1, col, alcance - 1); // Arriba
    revelar_niebla_recursiva(mapa, niebla, fila + 1, col, alcance - 1); // Abajo
    revelar_niebla_recursiva(mapa, niebla, fila, col - 1, alcance - 1); // Izquierda
    revelar_niebla_recursiva(mapa, niebla, fila, col + 1, alcance - 1); // Derecha
}

// Dibuja el mapa en consola aplicando la niebla de guerra:
// muestra 'P' para el jugador, el elemento real si ya fue explorado, o un espacio vacío si sigue oculto.
void dibujar_jugador(const vector<vector<char> >& mapa, const vector<vector<bool> >& niebla, const variable_jugador& jugador){
    for(int i=0;i<(int)mapa.size();i++){
        for(int j=0;j<(int)mapa[i].size();j++){
            if(i==jugador.posicion_fila && j==jugador.posicion_columna){
                cout<<'P';
            }
            else if(niebla[i][j]){
                cout<<mapa[i][j];
            }
            else{
                cout<<' ';
            }
        }
        cout<<endl;
    }
}

// Devuelve true solamente cuando se completa el nivel.
bool mover_jugador(vector<vector<char> >& mapa, variable_jugador& jugador, char tecla){
    int nueva_fila=jugador.posicion_fila;
    int nueva_columna=jugador.posicion_columna;

    if(tecla=='w'||tecla=='W'){
        nueva_fila--;
    }
    else if(tecla=='s'||tecla=='S'){
        nueva_fila++;
    }
    else if(tecla=='d'||tecla=='D'){
        nueva_columna++;
    }
    else if(tecla=='a'||tecla=='A'){
        nueva_columna--;
    }
    else{
        cout<<"Tecla no valida para movimiento"<<endl;
        return false;
    }

    if(nueva_fila<0 || nueva_fila>=(int)mapa.size() ||
       nueva_columna<0 || nueva_columna>=(int)mapa[nueva_fila].size()){
        cout<<"No puedes salirte del mapa."<<endl;
        return false;
    }

    char direccion=mapa[nueva_fila][nueva_columna];

    if(direccion=='#'){
        cout<<"Hay una pared, no se puede avanzar."<<endl;
        return false;
    }
    if(direccion=='E' && jugador.llaves==0){
        cout<<"Encontraste la salida, pero no tienes llaves en tu inventario."<<endl;
        return false;
    }

    jugador.posicion_fila=nueva_fila;
    jugador.posicion_columna=nueva_columna;

    if(direccion=='$'){
        jugador.tesoros++;
        mapa[nueva_fila][nueva_columna]='.';
        cout<<"Recogiste un tesoro."<<endl;
    }
    else if(direccion=='^'){
        jugador.vidas--;
        cout<<"Caiste en una trampa, -1 vida."<<endl;
    }
    else if(direccion=='K'){
        jugador.llaves++;
        mapa[nueva_fila][nueva_columna]='.';
        cout<<"Has encontrado una llave!"<<endl;
    }
    else if(direccion=='E'){
        return true;
    }
    return false;
}

// Guardar partida al terminar un nivel.
// La carpeta "Partidas guardadas" debe estar creada previamente.
bool guardarpartida(int siguientenivel, const variable_jugador& jugador){

    ofstream archivo("Partidas guardadas/Partida.txt");

    archivo<<siguientenivel<<" "<<jugador.vidas<<" "<<jugador.tesoros<<endl;
    archivo.close();

    if(archivo.fail()){
        cout<<"No se pudo guardar la partida."<<endl;
        return false;
    }

    cout<<"Partida guardada para comenzar el Nivel "<<siguientenivel<<"."<<endl;
    return true;
}
//Función para normalizar el nombre de usuario

string normalizar_usuario (const string& usuario){
	string nombre_limpio=usuario;
	for(int i=0;i<(int)nombre_limpio.size();i++){
		if (nombre_limpio[i]==' '){
			nombre_limpio[i]='_';

		}
	}
	if(nombre_limpio.empty()){
		nombre_limpio="Jugador";
	}
	return nombre_limpio;
}

//Funcion para guardar y actualizar el ranking en un archivo
void guardar_estadistica(const string& usuario,int nivel, int tesoros, int tiempo_s){

	string nombre_limpio=normalizar_usuario(usuario);

	vector<registro_ranking>registros;
	ifstream entrada("Estadisticas/ranking.txt");
	registro_ranking temp;
	while (entrada>>temp.n_usuario>>temp.nivel>>temp.tesoros>>temp.tiempo_s){
		registros.push_back(temp);
	}

	entrada.close();

	bool encontrado=false;
	for(int i=0;i<(int)registros.size();i++){
		if (registros[i].n_usuario==nombre_limpio){
			registros[i].nivel=nivel;
			registros[i].tesoros=tesoros;
			registros[i].tiempo_s=tiempo_s;
			encontrado=true;
			break;
		}
	}

	if (!encontrado){

		registro_ranking nuevo;
		nuevo.n_usuario=nombre_limpio;
		nuevo.nivel=nivel;
		nuevo.tesoros=tesoros;
		nuevo.tiempo_s=tiempo_s;
		registros.push_back(nuevo);


	}


	ofstream archivo("Estadisticas/ranking.txt");
	if(!archivo.is_open()){
		cout<<"No se pudo abrir el archivo para guardar."<<endl;
		return;
	}

	for(int i=0;i<(int)registros.size();i++){
		archivo<<registros[i].n_usuario<<" ";
		archivo<<registros[i].nivel<<" ";
		archivo<<registros[i].tesoros<<" ";
		archivo<<registros[i].tiempo_s<<endl;
	}
	
	archivo.close();
	
}


// La opcion 1 usa los valores iniciales. La opcion 2 lee el archivo.
void iniciar_partida(bool reanudar=false){
    int nivel=1;
	string usuario;
    variable_jugador jugador;
    jugador.vidas=3;
    jugador.tesoros=0;

	//Pedir nombre al usuario para ranking e inicio de conteo de tiempo
	cout<<"Ingrese su nombre de usuario"<<endl;
	cin>>usuario;
	auto inicio_tiempo = chrono::steady_clock::now();
	if(reanudar){

        ifstream archivo("Partidas guardadas/Partida.txt");

        if(!(archivo>>nivel>>jugador.vidas>>jugador.tesoros) ||
           nivel<1 || jugador.vidas<=0 || jugador.tesoros<0){
            cout<<"No hay una partida guardada valida."<<endl;
            return;
        }
    }

	//Fin de conteo de tiempo
	auto registrarfinal = [&]() {
        auto finTiempo = chrono::steady_clock::now();
        int segundos = (int)chrono::duration_cast<chrono::seconds>(finTiempo - inicio_tiempo).count();
        guardar_estadistica(usuario, nivel, jugador.tesoros, segundos);
    };


    // Este ciclo permite pasar de un nivel al siguiente.
    while(true){
        stringstream nombreNivel;
        nombreNivel<<"Nivel "<<nivel<<".txt";
        vector<vector<char> > mapa=cargarNivel(nombreNivel.str());

        if(mapa.empty()){
            cout<<"No se pudo cargar el Nivel "<<nivel<<"."<<endl;
            return;
        }

        // Matriz paralela de niebla de guerra: false = oculto, true = explorado
        vector<vector<bool> > niebla(mapa.size());
        for(int i=0;i<(int)mapa.size();i++){
            niebla[i].assign(mapa[i].size(), false);
        }

        jugador.llaves=0;
        jugador.posicion_fila=1;
        jugador.posicion_columna=1;

        for(int i=0;i<(int)mapa.size();i++){
            for(int j=0;j<(int)mapa[i].size();j++){
                if(mapa[i][j]=='P'){
                    jugador.posicion_fila=i;
                    jugador.posicion_columna=j;
                    mapa[i][j]='.';
                }
            }
        }

        // Revela de forma recursiva el campo de vision inicial (alcance de 2 casillas)
        revelar_niebla_recursiva(mapa, niebla, jugador.posicion_fila, jugador.posicion_columna, 2);

        cout<<"---- NIVEL "<<nivel<<" ----"<<endl;
        bool jugando=true;

        while(jugando){
            dibujar_jugador(mapa, niebla, jugador);
            cout<<"Vidas: "<<jugador.vidas;
            cout<<"--Llaves: "<<jugador.llaves;
            cout<<"--Tesoros: "<<jugador.tesoros<<endl;

            char tecla;
            cout<<"Mover con WASD o presionar Q para salir al menu: ";
            cout<<endl;

            if(!(cin>>tecla) || tecla=='q' || tecla=='Q'){
                return;
            }

            bool nivel_completado = mover_jugador(mapa,jugador,tecla);

            // Actualiza recursivamente la niebla tras el movimiento del jugador
            revelar_niebla_recursiva(mapa, niebla, jugador.posicion_fila, jugador.posicion_columna, 2);

            if(nivel_completado){
				registrarfinal();
                jugando=false;
            }

            if(jugador.vidas<=0){
                cout<<"Te quedaste sin vidas, fin del juego."<<endl;
		
                return;
            }
        }

        cout<<"\nFelicidades, terminaste el nivel "<<nivel<<"!"<<endl;
        nivel++;

        // Se puede guardar el avance aunque el siguiente mapa aun no exista.
        while(true){
            cout<<"1. Continuar al Nivel "<<nivel<<endl;
            cout<<"2. Guardar partida y volver al menu principal"<<endl;
            cout<<"Q. Volver al menu sin guardar"<<endl;
            cout<<"Elige una opcion: ";

            string opcion;
            if(!(cin>>opcion)) return;

            if(opcion=="1"){
                stringstream ruta;
                ruta<<"Niveles predeterminados/Nivel "<<nivel<<".txt";
                ifstream siguiente(ruta.str().c_str());

                if(!siguiente || siguiente.peek()==char_traits<char>::eof()){
                    cout<<"El Nivel "<<nivel<<" no esta disponible. Puedes guardar tu avance."<<endl;
                    continue;
                }

                break;
            }
            else if(opcion=="2"){
                if(guardarpartida(nivel,jugador)) return;
            }
            else if(opcion=="q" || opcion=="Q"){
                return;
            }
            else{
                cout<<"Opcion invalida."<<endl;
            }
        }
    }
}




//Funcion para determinar el orden del ranking
bool comparacion_ranking(const registro_ranking& a, const registro_ranking& b){
	if(a.nivel!=b.nivel) return a.nivel>b.nivel;
	if(a.tiempo_s!=b.tiempo_s) return a.tiempo_s<b.tiempo_s;
	return a.tesoros>b.tesoros;
}

//Funcion para mostrar estadisticas y rankings a peticion
void mostrar_ranking(){
	ifstream archivo("Estadisticas/ranking.txt");
	if(!archivo.is_open()){
		cout<<"No se pudo abrir el archivo del ranking o no hay estadísticas guardadas."<<endl;
		return;
	}

	vector<registro_ranking> registros;
    registro_ranking r;
    while (archivo >> r.n_usuario >> r.nivel >> r.tesoros >> r.tiempo_s) {
        registros.push_back(r);
	}
	archivo.close();

	if(registros.empty()){
		cout<<"El archivo de ranking está vacío"<<endl;
		return;
	}

	sort(registros.begin(), registros.end(), comparacion_ranking);

	//Se muestran las estadisticas

	cout<<"------ ESTADISTICAS Y RANKING ------"<<endl;
	for(int i=0;i<(int)registros.size();i++){
		int minutos = registros[i].tiempo_s / 60;
        int segundos = registros[i].tiempo_s % 60;
		cout<<i+1<<". "<<registros[i].n_usuario;
		cout<<" | Nivel: "<<registros[i].nivel;
		cout<<" | Tiempo: "<<minutos<<"m "<<segundos<<"s";
		cout<<" | Tesoros: "<<registros[i].tesoros<<endl;
		
	}
	cout<<endl;

}
//---------FIN FUNCIONES---------

// ALGORITMO PRINCIPAL
int main(){
    bool ejecucion=true;

    while(ejecucion){
        EleccionMenu=DesplegarMenu();

        switch(EleccionMenu){
            case 1:
                iniciar_partida();
                break;

            case 2:
                iniciar_partida(true);
                break;

            case 3:
				mostrar_ranking();
                break;

            case 4:
                ejecucion=false;
                cout<<"JUEGO CERRADO";
                break;

            default:
                cout<<"Comando invalido. Ingrese una opcion valida.\n"<<endl;
                break;
        }
    }
    return 0;
}
