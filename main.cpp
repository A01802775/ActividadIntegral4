#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <fstream>
#include <sstream>
#include "Digraph.h"

using std::cout;
using std::string;
using std::pair;

/*
    Descripcion: Lee la bitácora (resultado.txt, salida de la Actividad Integral 3), genera un
    grafo dirigido como lista de adyacencias donde cada IP es un nodo y cada conexión
    IP origen -> IP destino es un arco dirigido. Al final despliega la IP con el
    grado de salida más alto.

    Este codigo estará detallladamente comentado para una mejor colaboración
    de equipo.

    Miembros Del Equipo:
    José Angel Gabriel Carrillo Gamboa A01802775
    José Maria Avilés Díaz  A01803596

    Fecha de modificacion: 02/12/2026

    Link En Línea: https://github.com/A01802775/ActividadIntegral4
    Link En Jdoodle: https://www.jdoodle.com/ga/sqwt-kpsp-cbuz

    La logica de este código fue:
    (1) Leer Archivo -> (2) Separar IP Origen e IP Destino -> (3) Insertar Arcos En El Grafo -> (4) Buscar Mayor Grado De Salida
*/

//Estructura Pre Hecha De Las Anteriores Actividades: 'crea' un nuevo formato de dato IP.
struct ip {
    int o1;
    int o2;
    int o3;
    int o4;
};

//Primer Sobre Carga De Operadores (La usamos en las anteriores actividades):
//Imprime la IP en formato o1.o2.o3.o4, si empieza con 0 imprime '-'.
std::ostream& operator<<(std::ostream &os, const ip &i) {
    if(i.o1 == 0) {
        os << "-";
    } else {
       os << i.o1 << "." << i.o2 << "." << i.o3 << "." << i.o4;
    }
    return os;
}

/*
    Segunda Sobre Carga De Operadores: IMPORTANTE
    El Digraph busca los nodos con 'node == n.first' (en get_node_index) y no
    repite vecinos gracias a std::find, que también usa ==. Sin esta sobrecarga
    el grafo no sabría cuándo dos IPs son la misma.
*/
bool operator==(const ip &ip1, const ip &ip2) {
    return ip1.o1 == ip2.o1 &&
           ip1.o2 == ip2.o2 &&
           ip1.o3 == ip2.o3 &&
           ip1.o4 == ip2.o4;
}

/*
    Función Modular (Pensada para reutilizarse): Convierte el texto "o1.o2.o3.o4" a struct ip.
    Si el texto es "-" o está vacío regresa {0, 0, 0, 0}, que es nuestra forma de decir "sin IP".
*/
ip convertir_ip(const string &texto) {
    ip resultado{0, 0, 0, 0};
    if (texto != "-" && !texto.empty()) {
        char sep = ' '; // 'sep' se traga los puntos
        std::stringstream ssIp(texto);
        ssIp >> resultado.o1 >> sep >> resultado.o2 >> sep >> resultado.o3 >> sep >> resultado.o4;
    }
    return resultado;
}

int main() {
    //Creamos Nuestro Grafo Dirigido, cada nodo es una IP.
    Digraph<ip> grafo;

    // Paso 1: Abrir El Archivo y Manejo De Errores (Este lo obtuvimos de la anterior actividad integral)
    std::ifstream archivo("resultado.txt");
    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo, revisa que resultado.txt este en la misma carpeta.\n";
        return 1;
    }

    // Paso 2: Lectura Del Archivo Linea Por Linea
    string linea = "";
    int conexiones = 0; // Cuántas conexiones válidas metimos al grafo
    while (getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (linea.empty()) continue;

        /*
            Paso 2.5: Separación De Columnas
            Formato: fecha, hora, ip origen, puerto origen, dominio origen, ip destino, puerto destino, dominio destino
            Solo nos importan la IP origen (3ra columna) y la IP destino (6ta columna).
        */
        std::stringstream ss(linea);
        string fecha_str, hora_str, ip_o_str, port_o, domain_o, ip_d_str;
        getline(ss, fecha_str, ',');
        getline(ss, hora_str, ',');
        getline(ss, ip_o_str, ',');
        getline(ss, port_o, ',');
        getline(ss, domain_o, ',');
        getline(ss, ip_d_str, ',');

        // Paso 3: Convertimos ambas IPs a struct ip con nuestra función modular.
        ip ipOrigen = convertir_ip(ip_o_str);
        ip ipDestino = convertir_ip(ip_d_str);

        /*
            NOTA: Si alguna de las dos IPs es '-' (guardada como 0.0.0.0) no es un nodo real,
            así que no la metemos al grafo; si no, 0.0.0.0 contaría como una IP más.
        */
        if (ipOrigen.o1 == 0 || ipDestino.o1 == 0) continue;

        // Paso 3.5: Insertamos el arco origen -> destino (add_edge crea los nodos si no existen).
        grafo.add_edge(ipOrigen, ipDestino);
        ++conexiones;
    }
    archivo.close();

    //grafo.print(); //**NOTA: Si quieres ver la lista de adyacencias completa usa esta linea

    // Mensaje de exito de prueba
    cout << "Grafo generado con exito.\n";
    cout << "Conexiones leidas: " << conexiones << "\n";
    cout << "Nodos (IPs) en el grafo: " << grafo.get_size() << "\n\n";

    // Paso 4: Buscar El Nodo Con Mayor Grado De Salida
    pair<ip, int> mayor = grafo.get_max_out_degree();

    // Salida
    if (mayor.second == -1) {
        cout << "El grafo esta vacio.\n";
    } else {
        cout << "IP con el mayor grado de salida: " << mayor.first << "\n";
        cout << "Grado de salida (IPs distintas a las que se conecta): " << mayor.second << "\n";
    }

    return 0;
}
