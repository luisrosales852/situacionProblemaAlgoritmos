/*
 Albert Constantino Salazar A01664787
 Luis Alvaro Rosales Salazar A01255674
 Aaron Vicente Oliva Aleman A00843136
 Natalia Jaramillo - Cartulina
 */

#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>

using namespace std;

// Estructura para almacenar una orden
struct Orden {
    int mes;
    int dia;
    char hora[9]; // Para formato HH:MM:SS
    char tipo; //Tipo de orden
    char lugar[100]; 
    char descripcion[100];
    int numero; //Precio
};

// Clase para manejar las órdenes
class GestorOrdenes {
private:
    Orden* ordenes;
    int capacidad;
    int cantidad;
    
    // Función auxiliar para convertir mes a número
int mesANumero(const char* mes) {
    if (strcmp(mes, "ene") == 0 || strcmp(mes, "Ene") == 0) return 1;
    if (strcmp(mes, "feb") == 0 || strcmp(mes, "Feb") == 0) return 2;
    if (strcmp(mes, "mar") == 0 || strcmp(mes, "Mar") == 0) return 3;
    if (strcmp(mes, "abr") == 0 || strcmp(mes, "Abr") == 0) return 4;
    if (strcmp(mes, "may") == 0 || strcmp(mes, "May") == 0) return 5;
    if (strcmp(mes, "jun") == 0 || strcmp(mes, "Jun") == 0) return 6;
    if (strcmp(mes, "jul") == 0 || strcmp(mes, "Jul") == 0) return 7;
    if (strcmp(mes, "ago") == 0 || strcmp(mes, "Ago") == 0) return 8;
    if (strcmp(mes, "sep") == 0 || strcmp(mes, "Sep") == 0) return 9;
    if (strcmp(mes, "oct") == 0 || strcmp(mes, "Oct") == 0) return 10;
    if (strcmp(mes, "nov") == 0 || strcmp(mes, "Nov") == 0) return 11;
    if (strcmp(mes, "dic") == 0 || strcmp(mes, "Dic") == 0) return 12;
    return 0;
}

int charToDigit(char c) {
    switch(c) {
        case '0': return 0;
        case '1': return 1;
        case '2': return 2;
        case '3': return 3;
        case '4': return 4;
        case '5': return 5;
        case '6': return 6;
        case '7': return 7;
        case '8': return 8;
        case '9': return 9;
        default: return 0;
    }
}


    int horaASegundos(const char* hora) {
        int h = 0, m = 0, s = 0;
        int pos = 0;
        
        // Extraer horas (hasta encontrar ':')
        while (hora[pos] != ':') {
            h = h * 10 + charToDigit(hora[pos]);
            pos++;
        }
        pos++; // Salta el :
        
        // Extraer minutos (hasta encontrar el segundo ':')
        while (hora[pos] != ':') {
            m = m * 10 + charToDigit(hora[pos]);
            pos++;
        }
        pos++; // Saltar el ':'
        
        // Extraer segundos (hasta el final)
        while (hora[pos] != '\0') {
            s = s * 10 + charToDigit(hora[pos]);
            pos++;
        }
        
        return (h * 3600) + (m * 60) + s;
    }
    
    // Función para comparar dos órdenes por fecha y hora
    int compararOrdenes(const Orden& a, const Orden& b) {
        // Comparamos por mes
        if (a.mes != b.mes) {
            return a.mes - b.mes;
        }
        
        // Comparamos por día
        if (a.dia != b.dia) {
            return a.dia - b.dia;
        }
        
        // Comparamos por hora
        int horaA = horaASegundos(a.hora);
        int horaB = horaASegundos(b.hora);
        return horaA - horaB;
    }
    
    // Partición para Quick Sort
    int particion(int inicio, int fin) {
        Orden pivote = ordenes[fin];
        int i = inicio - 1;
        
        for (int j = inicio; j < fin; j = j + 1) {
            if (compararOrdenes(ordenes[j], pivote) <= 0) {
                i = i + 1;
                // Se intercambia ordenes[i] y ordenes[j]
                Orden temp = ordenes[i];
                ordenes[i] = ordenes[j];
                ordenes[j] = temp;
            }
        }
        
        // Se coloca el pivote en su posición correcta
        Orden temp = ordenes[i + 1];
        ordenes[i + 1] = ordenes[fin];
        ordenes[fin] = temp;
        
        return i + 1;
    }
    
    // Quick Sort
    void quickSort(int inicio, int fin) {
        if (inicio < fin) {
            int pi = particion(inicio, fin);
            quickSort(inicio, pi - 1);
            quickSort(pi + 1, fin);
        }
    }
    
public:
    // Constructor
    GestorOrdenes() {
        ordenes = new Orden[10000];
        cantidad = 0;
    }
    
    // Destructor
    ~GestorOrdenes() {
        delete[] ordenes;
    }
    
    // Leer archivo de entrada
    bool leerArchivo(const char* nombreArchivo) {
        ifstream archivo(nombreArchivo);
        if (!archivo.is_open()) {
            cout << "Error: No se pudo abrir el archivo " << nombreArchivo << endl;
            return false;
        }
        
        char linea[100];
        while (archivo.getline(linea, 300)) {
            if (cantidad >= capacidad) {
                // Redimensionar el arreglo si es necesario
                capacidad *= 2;
                Orden* nuevo = new Orden[capacidad];
                for (int i = 0; i < cantidad; i = i + 1) {
                    nuevo[i] = ordenes[i];
                }
                delete[] ordenes;
                ordenes = nuevo;
            }
            
            // Parsear la línea
            Orden& orden = ordenes[cantidad];
            
            // Leer mes
            int pos = 0;
            char charMes[4];
            while (linea[pos] != ' ') {
                charMes[pos] = linea[pos];
                pos++;
            }
            pos++; // Saltar espacio
            orden.mes = mesANumero(charMes);
            
            // Leer día
            char diaStr[3];
            int j = 0;
            while (linea[pos] != ' ' && j < 2) {
                diaStr[j] = linea[pos];
                j++;
                pos++;
            }
            diaStr[j] = '\0';
            orden.dia = atoi(diaStr);
            pos++; // Saltar espacio
            
            // Leer hora
            j = 0;
            while (linea[pos] != ' ' && j < 8) {
                orden.hora[j] = linea[pos];
                j++;
                pos++;
            }
            orden.hora[j] = '\0';
            pos++; // Saltar espacio
            
            // Leer tipo (R:)
            orden.tipo = linea[pos];
            pos += 2; // Saltar 'R:'
            
            // Leer lugar hasta 'O:'
            j = 0;
            while (!(linea[pos] == ' ' && linea[pos+1] == 'O' && linea[pos+2] == ':')) {
                if (j < 99) {
                    orden.lugar[j] = linea[pos];
                    j++;
                }
                pos++;
            }
            orden.lugar[j] = '\0';
            
            // Saltar ' O:'
            pos += 3;
            
            // Leer descripción hasta '('
            j = 0;
            while (linea[pos] != '(') {
                if (j < 99) {
                    orden.descripcion[j] = linea[pos];
                    j++;
                }
                pos++;
            }

            orden.descripcion[j] = '\0';
            
            // Leer número entre paréntesis
            pos++; // Saltar '('
            char numStr[10];
            j = 0;
            while (linea[pos] != ')') {
                numStr[j] = linea[pos];
                j++;
                pos++;
            }
            numStr[j] = '\0';
            orden.numero = atoi(numStr);
            
            
            cantidad++;
        }
        
        archivo.close();
        cout << "Se leyeron " << cantidad << " registros del archivo." << endl;
        return true;
    }
    
    // Ordenar las órdenes usando Quick Sort
    void ordenar() {
        if (cantidad > 0) {
            quickSort(0, cantidad - 1);
            cout << "Registros ordenados exitosamente." << endl;
        }
    }
    
    // Mostrar las primeras n órdenes
    void mostrarPrimeras(int n) {
        cout << "\nPrimeros " << n << " registros ordenados:" << endl;
        cout << "===========================================" << endl;

        int limite = (n < cantidad) ? n : cantidad;
        for (int i = 0; i < limite; i = i + 1) {
            mostrarOrden(ordenes[i], i + 1);
        }
    }
    
    // Mostrar una orden individual
    void mostrarOrden(const Orden& orden, int indice) {
        cout << indice << ". " << orden.mes << " " << orden.dia << " ";
        cout << orden.hora << " " << orden.tipo << ":" << orden.lugar;
        cout << " O:" << orden.descripcion << "(" << orden.numero << ")" << endl;
    }
    
    // Guardar todas las órdenes ordenadas en archivo de salida
    void guardarEnArchivo(const char* nombreArchivo) {
        ofstream archivo(nombreArchivo);
        if (!archivo.is_open()) {
            cout << "Error: No se pudo crear el archivo " << nombreArchivo << endl;
            return;
        }
        
        for (int i = 0; i < cantidad; i = i + 1) {
            archivo << ordenes[i].mes << " " << ordenes[i].dia << " ";
            archivo << ordenes[i].hora << " " << ordenes[i].tipo << ":";
            archivo << ordenes[i].lugar << " O:" << ordenes[i].descripcion;
            archivo << "(" << ordenes[i].numero << ")" << endl;
        }
        
        archivo.close();
        cout << "Archivo " << nombreArchivo << " guardado exitosamente con " << cantidad << " registros." << endl;
    }
    
    // Buscar órdenes en un rango de fechas
    void buscarPorRangoFechas() {
        char mesInicio[4], mesFin[4];
        int diaInicio, diaFin;
        
        cout << "\n=== BÚSQUEDA POR RANGO DE FECHAS ===" << endl;
        cout << "Ingrese fecha de inicio:" << endl;
        cout << "  Mes (ej: Jun): ";
        cin >> mesInicio;
        cout << "  Dia: ";
        cin >> diaInicio;
        
        cout << "Ingrese fecha de fin:" << endl;
        cout << "  Mes (ej: Nov): ";
        cin >> mesFin;
        cout << "  Dia: ";
        cin >> diaFin;
        
        // Convertir a números para comparación
        int mesInicioNum = mesANumero(mesInicio);
        int mesFinNum = mesANumero(mesFin);
        
        cout << "\nResultados de la busqueda:" << endl;
        
        int encontrados = 0;
        int* indices = new int[cantidad];
        
        for (int i = 0; i < cantidad; i = i + 1) {
            int mesActual = ordenes[i].mes;
            
            bool dentroRango = false;
            
            // Verificar si está dentro del rango
            if (mesActual > mesInicioNum && mesActual < mesFinNum) {
                dentroRango = true;
            } else if (mesActual == mesInicioNum && mesActual == mesFinNum) {
                dentroRango = (ordenes[i].dia >= diaInicio && ordenes[i].dia <= diaFin);
            } else if (mesActual == mesInicioNum) {
                dentroRango = (ordenes[i].dia >= diaInicio);
            } else if (mesActual == mesFinNum) {
                dentroRango = (ordenes[i].dia <= diaFin);
            }
            
            if (dentroRango) {
                indices[encontrados] = i;
                encontrados = encontrados + 1;
                mostrarOrden(ordenes[i], encontrados);
            }
        }
        
        if (encontrados == 0) {
            cout << "No se encontraron registros en el rango especificado." << endl;
        } else {
            cout << "\nTotal de registros encontrados: " << encontrados << endl;
            
            // Opción de guardar en archivo
            char opcion;
            cout << "\n¿Desea guardar estos resultados en un archivo? (s/n): ";
            cin >> opcion;
            
            if (opcion == 's' || opcion == 'S') {
                char nombreArchivo[100];
                cout << "Ingrese el nombre del archivo: ";
                cin >> nombreArchivo;
                
                ofstream archivo(nombreArchivo);
                if (archivo.is_open()) {
                    for (int i = 0; i < encontrados; i = i + 1) {
                        int idx = indices[i];
                        archivo << ordenes[idx].mes << " " << ordenes[idx].dia << " ";
                        archivo << ordenes[idx].hora << " " << ordenes[idx].tipo << ":";
                        archivo << ordenes[idx].lugar << " O:" << ordenes[idx].descripcion;
                        archivo << "(" << ordenes[idx].numero << ")" << endl;
                    }
                    archivo.close();
                    cout << "Resultados guardados en " << nombreArchivo << endl;
                } else {
                    cout << "Error al crear el archivo." << endl;
                }
            }
        }
        
        delete[] indices;
    }
};

// Función principal
int main() {
    cout << "=== SISTEMA DE GESTIÓN DE ÓRDENES ===" << endl;
    cout << "======================================" << endl << endl;
    
    GestorOrdenes gestor;
    
    // 1. Leer archivo de entrada
    if (!gestor.leerArchivo("ordenes.txt")) {
        return 1;
    }
    
    // 2. Ordenar por fecha usando Quick Sort
    gestor.ordenar();
    
    // 3. Mostrar primeros 10 registros y guardar todos en salida.txt
    gestor.mostrarPrimeras(10);
    gestor.guardarEnArchivo("salida.txt");
    
    // 4 y 5. Búsqueda por rango de fechas
    char continuar;
    do {
        gestor.buscarPorRangoFechas();
        
        cout << "\n¿Desea realizar otra búsqueda? (s/n): ";
        cin >> continuar;
    } while (continuar == 's' || continuar == 'S');
    
    cout << "\n=== PROGRAMA FINALIZADO ===" << endl;
    
    return 0;
}