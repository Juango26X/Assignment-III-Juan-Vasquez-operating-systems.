//juan David Vasquez Pomar Tarea 3
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

// Clase para almacenar los resultados de cada algoritmo
class Resultado {
public:
    string nombre;
    int movimientoTotal;
    
    Resultado() {
        nombre = "";
        movimientoTotal = 0;
    }
};
//aqui todas las clases definen el funcionamiento de cada algoritmo en esta implementacion
// First Come First Served: atiende las solicitudes en el orden recibido
class FCFS {
public:
    Resultado resultado;
    
    void ejecutar(int cabezaInicial, vector<int> solicitudes) {
        resultado.nombre = "FCFS";
        resultado.movimientoTotal = 0;
        
        int cabezaActual = cabezaInicial;
        
        for (int i = 0; i < solicitudes.size(); i++) {
            resultado.movimientoTotal = resultado.movimientoTotal + abs(solicitudes[i] - cabezaActual);
            cabezaActual = solicitudes[i];
        }
    }
};

// Clase SCAN
class SCAN {
public:
    Resultado resultado;
    
    void ejecutar(int cabezaInicial, vector<int> solicitudes) {
        resultado.nombre = "SCAN";
        resultado.movimientoTotal = 0;
        
        vector<int> izquierda;
        vector<int> derecha;
        
        // Separar solicitudes
        for (int i = 0; i < solicitudes.size(); i++) {
            if (solicitudes[i] < cabezaInicial) {
                izquierda.push_back(solicitudes[i]);
            } else {
                derecha.push_back(solicitudes[i]);
            }
        }
        
        // Ordenar
        sort(izquierda.begin(), izquierda.end());
        sort(derecha.begin(), derecha.end());
        
        int cabezaActual = cabezaInicial;
        
        // Ir a la derecha
        for (int i = 0; i < derecha.size(); i++) {
            resultado.movimientoTotal = resultado.movimientoTotal + abs(derecha[i] - cabezaActual);
            cabezaActual = derecha[i];
        }
        
        // Ir al final
        if (derecha.size() > 0) {
            resultado.movimientoTotal = resultado.movimientoTotal + (4999 - cabezaActual);
            cabezaActual = 4999;
        }
        
        // Ir a la izquierda (en reversa)
        for (int i = izquierda.size() - 1; i >= 0; i--) {
            resultado.movimientoTotal = resultado.movimientoTotal + abs(izquierda[i] - cabezaActual);
            cabezaActual = izquierda[i];
        }
    }
};

// Clase C-SCAN
class CSCAN {
public:
    Resultado resultado;
    
    void ejecutar(int cabezaInicial, vector<int> solicitudes) {
        resultado.nombre = "C-SCAN";
        resultado.movimientoTotal = 0;
        
        vector<int> izquierda;
        vector<int> derecha;
        
        // Separar solicitudes
        for (int i = 0; i < solicitudes.size(); i++) {
            if (solicitudes[i] < cabezaInicial) {
                izquierda.push_back(solicitudes[i]);
            } else {
                derecha.push_back(solicitudes[i]);
            }
        }
        
        // Ordenar
        sort(izquierda.begin(), izquierda.end());
        sort(derecha.begin(), derecha.end());
        
        int cabezaActual = cabezaInicial;
        
        // Ir a la derecha
        for (int i = 0; i < derecha.size(); i++) {
            resultado.movimientoTotal = resultado.movimientoTotal + abs(derecha[i] - cabezaActual);
            cabezaActual = derecha[i];
        }
        
        // Ir al final
        if (derecha.size() > 0) {
            resultado.movimientoTotal = resultado.movimientoTotal + (4999 - cabezaActual);
            cabezaActual = 4999;
        }
        
        // Saltar al inicio (circular)
        if (izquierda.size() > 0) {
            resultado.movimientoTotal = resultado.movimientoTotal + 4999;
            cabezaActual = 0;
            
            // Atender izquierda desde el inicio
            for (int i = 0; i < izquierda.size(); i++) {
                resultado.movimientoTotal = resultado.movimientoTotal + abs(izquierda[i] - cabezaActual);
                cabezaActual = izquierda[i];
            }
        }
    }
};

// Clase principal
class Simulador {
public:
    int cabezaInicial;
    vector<int> solicitudes;
    FCFS fcfs;
    SCAN scan;
    CSCAN cscan;
    
    Simulador() {
        cabezaInicial = 2500;  // Posición inicial del cabezal del disco elegimos 2500 por default
    }
    
    void generarSolicitudes() {
        for (int i = 0; i < 1000; i++) {
            int solicitud = rand() % 5000;
            solicitudes.push_back(solicitud);
        }
    }
    
    void ejecutar() {
        cout << "\n=== SIMULADOR DE PLANIFICACION DE DISCO ===" << endl;
        cout << "Cilindros: 0 a 4999" << endl;
        cout << "Solicitudes: 1000" << endl;
        cout << "Posicion inicial: " << cabezaInicial << endl;
        cout << "\nGenerando solicitudes..." << endl;
        
        generarSolicitudes();
        
        cout << "Ejecutando algoritmos...\n" << endl;
        
        fcfs.ejecutar(cabezaInicial, solicitudes);
        scan.ejecutar(cabezaInicial, solicitudes);
        cscan.ejecutar(cabezaInicial, solicitudes);
        
        mostrarResultados();
    }
    
    void mostrarResultados() {
        cout << "========================================" << endl;
        cout << "RESULTADOS" << endl;
        cout << "========================================" << endl;
        
        cout << "\n" << fcfs.resultado.nombre << endl;
        cout << "Movimiento total: " << fcfs.resultado.movimientoTotal << " cilindros" << endl;
        
        cout << "\n" << scan.resultado.nombre << endl;
        cout << "Movimiento total: " << scan.resultado.movimientoTotal << " cilindros" << endl;
        
        cout << "\n" << cscan.resultado.nombre << endl;
        cout << "Movimiento total: " << cscan.resultado.movimientoTotal << " cilindros" << endl;
        
        cout << "\n========================================" << endl;
        cout << "COMPARACION" << endl;
        cout << "========================================" << endl;
        
        int menor = fcfs.resultado.movimientoTotal;
        string mejor = "FCFS";
        
        if (scan.resultado.movimientoTotal < menor) {
            menor = scan.resultado.movimientoTotal;
            mejor = "SCAN";
        }
        
        if (cscan.resultado.movimientoTotal < menor) {
            menor = cscan.resultado.movimientoTotal;
            mejor = "C-SCAN";
        }
        
        cout << "\nMejor algoritmo: " << mejor << endl;
        cout << "Movimiento minimo: " << menor << " cilindros" << endl;
        
        cout << "\nGrafico de comparacion:" << endl;
        mostrarGrafico();
        
        cout << "\n========================================\n" << endl;
    }
    //aqui vamos a imprimir graficamente los resultados :D
    void mostrarGrafico() {
        int maximo = fcfs.resultado.movimientoTotal;
        
        if (scan.resultado.movimientoTotal > maximo) {
            maximo = scan.resultado.movimientoTotal;
        }
        
        if (cscan.resultado.movimientoTotal > maximo) {
            maximo = cscan.resultado.movimientoTotal;
        }
        
        cout << "\nFCFS   |";
        int barras = (fcfs.resultado.movimientoTotal * 40) / maximo;
        for (int i = 0; i < barras; i++) {
            cout << "#";
        }
        cout << " " << fcfs.resultado.movimientoTotal << endl;
        
        cout << "SCAN   |";
        barras = (scan.resultado.movimientoTotal * 40) / maximo;
        for (int i = 0; i < barras; i++) {
            cout << "#";
        }
        cout << " " << scan.resultado.movimientoTotal << endl;
        
        cout << "C-SCAN |";
        barras = (cscan.resultado.movimientoTotal * 40) / maximo;
        for (int i = 0; i < barras; i++) {
            cout << "#";
        }
        cout << " " << cscan.resultado.movimientoTotal << endl;
    }
};

int main(int argc, char* argv[]) {
    srand(time(0)); // Inicializa la semilla de números aleatorios, como en el minecraft !!!
    
    Simulador simulador;
     // Se puede indicar posición inicial por argumentos del programa
    if (argc > 1) {
        int posicion = atoi(argv[1]);
        if (posicion >= 0 && posicion < 5000) {
            simulador.cabezaInicial = posicion;
        } else {
            cout << "Error: posicion debe estar entre 0 y 4999" << endl;
            return 1;
        }
    }
    
    simulador.ejecutar();
    
    return 0;
}