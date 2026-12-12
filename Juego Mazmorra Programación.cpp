#include <iostream>
#include <string>
#include <limits>
#include <vector>
#include <fstream>
#include <sstream>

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

// Dibujar jugador
void dibujar_jugador(const vector<vector<char> >& mapa, const variable_jugador& jugador){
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
bool GuardarPartida(int siguienteNivel, const variable_jugador& jugador){

    ofstream archivo("Partidas guardadas/Partida.txt");

    archivo<<siguienteNivel<<" "<<jugador.vidas<<" "<<jugador.tesoros<<endl;
    archivo.close();

    if(archivo.fail()){
        cout<<"No se pudo guardar la partida."<<endl;
        return false;
    }

    cout<<"Partida guardada para comenzar el Nivel "<<siguienteNivel<<"."<<endl;
    return true;
}

// La opcion 1 usa los valores iniciales. La opcion 2 lee el archivo.
void iniciar_partida(bool reanudar=false){
    int nivel=1;
    variable_jugador jugador;
    jugador.vidas=3;
    jugador.tesoros=0;

    if(reanudar){

        ifstream archivo("Partidas guardadas/Partida.txt");

        if(!(archivo>>nivel>>jugador.vidas>>jugador.tesoros) ||
           nivel<1 || jugador.vidas<=0 || jugador.tesoros<0){
            cout<<"No hay una partida guardada valida."<<endl;
            return;
        }
    }

    // Este ciclo permite pasar de un nivel al siguiente.
    while(true){
        stringstream nombreNivel;
        nombreNivel<<"Nivel "<<nivel<<".txt";
        vector<vector<char> > mapa=cargarNivel(nombreNivel.str());

        if(mapa.empty()){
            cout<<"No se pudo cargar el Nivel "<<nivel<<"."<<endl;
            return;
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

        cout<<"---- NIVEL "<<nivel<<" ----"<<endl;
        bool jugando=true;

        while(jugando){
            dibujar_jugador(mapa,jugador);
            cout<<"Vidas: "<<jugador.vidas;
            cout<<"--Llaves: "<<jugador.llaves;
            cout<<"--Tesoros: "<<jugador.tesoros<<endl;

            char tecla;
            cout<<"Mover con WASD o presionar Q para salir al menu: ";

            if(!(cin>>tecla) || tecla=='q' || tecla=='Q'){
                return;
            }

            if(mover_jugador(mapa,jugador,tecla)){
                jugando=false;
            }

            if(jugador.vidas<=0){
                cout<<"Te quedaste sin vidas, fin del juego."<<endl;
                return;
            }
        }

        cout<<"\nFelicidades, terminaste el Nivel "<<nivel<<"!"<<endl;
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
                if(GuardarPartida(nivel,jugador)) return;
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
