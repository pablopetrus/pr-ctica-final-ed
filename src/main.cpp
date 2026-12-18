/**
 * @file main.cpp
 * @brief Menú interactivo por consola del sistema de matrículas.
 * @author Victor 
 * @details
 * El main se encarga de comunicarse con el usuario: muestra el menú,
 * lee los datos y llama al método de SistemaMatriculas que corresponde.
 *
 * Decisiones que hemos tomado durante la implementación:
 * - Una opción del menú por cada funcionalidad que sale en el apartado 2.1 del
 *   guión de la práctica final (alta y baja de estudiantes, crear y eliminar asignaturas,
 *   matricular, desmatricular, listados y consultas). También hemos añadido
 *   "Estudiantes de una asignatura", ya que aparece en el código de ejemplo.
 * - Control de errores en la entrada (exigido por el enunciado):
 *   los id se leen con leerID(), que nunca deja el programa bloqueado
 *   ni en un bucle infinito si el usuario escribe algo que no sean números.
 * - Los textos se leen con getline, porque los nombres
 *   pueden tener espacios, por ejemplo "Estructuras de Datos".
 * - Las dos funciones de lectura dejan la entrada limpia al terminar
 *   (sin ningún '\\n' que pueda estropear la siguiente lectura), así que se pueden llamar en cualquier orden.
 * - Opción no válida: si el usuario introduce un número que no es correcto, se le avisará mediante un mensaje.
 * - Carga de ficheros al arrancar (apartado 7 del enunciado): así el
 *   sistema no empieza vacío y se puede probar sin teclear todos los datos.
 * - Estadísticas: Para mantener la modularización del código, hemos implementado las 5 funciones auxiliares para mostrar los
 *   datos de las estadísticas sin ensuciar el main con mucho código.
 *
 */
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <queue>
#include "SistemaMatriculas.h"
#include "Estadisticas.h"
using namespace std;

/**
 * @brief Lee un número entero, repitiendo hasta que el usuario escriba uno válido.
 * @param mensaje Texto que se muestra al usuario antes de leer, especificando para qué se usará ese id.
 * @return El número leído.
 *
 * @details
 * Se usa para los IDs de estudiante y para la opción del menú.
 * - Si el usuario escribe letras, cin >> x falla y cin se queda en estado
 *   de error (no leería nada más). cin.clear() quita ese estado para que podamos volver a leer hasta que 
 *   se introduzca algo válido y getline limpia el cin guardándolo en la variable basura que no se usara nunca. 
 * - Al final se hace otro getline para limpiar todo lo que no nos sirva que venga detrás del número ya sea un salto 
 *   de línea u otro tipo de contenido que no nos interese y que se haya tecleado por error. Si no hiciésemos esto,
 *   el salto de línea se quedaría guardado en el buffer y la siguiente lectura no se haría bien ya que se leería este salto 
 *   de línea. Por ejemplo si se escribe "5abc", se queda con el 5.
 */
int leerID(const string& mensaje) {
    int x;
    string basura;
    cout << mensaje;
    while (!(cin >> x)) {            
        cin.clear();                  
        getline(cin, basura);         
        cout << "Error: debes introducir un numero. ";
    }
    getline(cin, basura);             
    return x;
}

/**
 * @brief Lee una línea completa de texto.
 * @param mensaje Texto que se muestra al usuario antes de leer, especificando para qué se usará esa cadena de texto.
 * @return La línea escrita por el usuario, con los espacios incluidos.
 *
 * @details
 * Se usa getline en vez de cin >> porque cin >> se para en el primer
 * espacio ("Estructuras de Datos" se quedaría en "Estructuras").
 * getline también consume el '\\n', así que no deja nada pendiente.
 * Se usa para leer cualquier string que necesitemos.
 */
string leerString(const string& mensaje) {
    string s;
    cout << mensaje;
    getline(cin, s);
    return s;
}

/**
 * @brief Muestra el ranking de asignaturas de más a menos alumnos.
 * @param sistema Sistema del que se calculan las estadísticas
 */
void mostrarRanking(const SistemaMatriculas& sistema) {
    Estadisticas est(sistema);
    priority_queue<pair<int, string>> ranking = est.rankingAsignaturas();
    if (ranking.empty()) {
        cout << "No hay ninguna matricula.\n";
        return;
    }
    int posicion = 1;
    while (!ranking.empty()) {
        cout << posicion << ". " << ranking.top().second
             << " -> " << ranking.top().first << " alumnos\n";
        ranking.pop();
        posicion++;
    }
}

/**
 * @brief Pide n y muestra las n asignaturas con más alumnos.
 * @param sistema Sistema del que se calculan las estadísticas
 */
void mostrarTop(const SistemaMatriculas& sistema) {
    int n = leerID("¿Cuántas asignaturas quieres ver?: ");
    Estadisticas est(sistema);
    vector<pair<int, string>> top = est.topAsignaturas(n);
    if (top.empty()) {
        cout << "No hay asignaturas que mostrar.\n";
        return;
    }
    for (size_t i = 0; i < top.size(); i++)
        cout << i + 1 << ". " << top[i].second
             << " -> " << top[i].first << " alumnos\n";
}

/**
 * @brief Muestra la media de asignaturas por estudiante.
 * @param sistema Sistema del que se calculan las estadísticas
 */
void mostrarMedia(const SistemaMatriculas& sistema) {
    Estadisticas est(sistema);
    cout << "Media de asignaturas por estudiante: "
         << est.mediaAsignaturasPorEstudiante() << "\n";
}

/**
 * @brief Muestra los IDs de los estudiantes sin ninguna matrícula.
 * @param sistema Sistema del que se calculan las estadísticas
 */
void mostrarSinMatricula(const SistemaMatriculas& sistema) {
    Estadisticas est(sistema);
    vector<int> sin = est.estudiantesSinMatricula();
    if (sin.empty()) {
        cout << "Todos los estudiantes tienen al menos una matricula.\n";
        return;
    }
    cout << "Estudiantes sin matricula:";
    for (size_t i = 0; i < sin.size(); i++)
        cout << " " << sin[i];
    cout << "\n";
}

/**
 * @brief Pide dos IDs y muestra las asignaturas que tienen en común.
 * @param sistema Sistema del que se calculan las estadísticas
 * @note Se comprueba que los IDs sean distintos antes de llamar al método.
 */
void mostrarAsignaturasEnComun(const SistemaMatriculas& sistema) {
    int id1 = leerID("ID del primer estudiante: ");
    int id2 = leerID("ID del segundo estudiante: ");
    if (id1 == id2) {
        cout << "Error: los dos IDs deben ser distintos.\n";
        return;
    }
    Estadisticas est(sistema);
    list<string> comunes = est.asignaturasEnComun(id1, id2);
    if (comunes.empty()) {
        cout << "No tienen ninguna asignatura en comun.\n";
        return;
    }
    cout << "Asignaturas en comun:\n";
    list<string>::const_iterator it;
    for (it = comunes.begin(); it != comunes.end(); ++it)
        cout << " - " << *it << "\n";
}


/**
 * @brief Muestra por pantalla las opciones del menú principal.
 *
 * @details
 * Las opciones 1 a 9 corresponden a las funcionalidades obligatorias del
 * apartado 2.1 del guión. La 10 viene del código de ejemplo. Las opciones
 * del 11-15 son de los métodos adicionales.
 */
void mostrarMenu() {
    cout << "\nSISTEMA DE MATRÍCULAS\n"
         << "Pulse el número correspondiente a lo que desea hacer\n"
         << " 1. Alta estudiante\n"
         << " 2. Baja estudiante\n"
         << " 3. Crear asignatura\n"
         << " 4. Eliminar asignatura\n"
         << " 5. Matricular estudiante\n"
         << " 6. Desmatricular estudiante\n"
         << " 7. Listar estudiantes\n"
         << " 8. Listar asignaturas\n"
         << " 9. Asignaturas de un estudiante\n"
         << "10. Estudiantes de una asignatura\n"
         << "11. Ranking de asignaturas por numero de alumnos\n"
         << "12. Top n asignaturas con mas alumnos\n"
         << "13. Media de asignaturas por estudiante\n"
         << "14. Estudiantes sin ninguna matricula\n"
         << "15. Asignaturas en comun entre dos estudiantes\n"
         << " 0. Salir\n";
}


/**
 * @brief Programa principal: carga los datos y ejecuta el menú hasta elegir el 0 que es la salida.
 * @param argc Número de argumentos de la línea de comandos.
 * @param argv Argumentos. Si hay 3 (argc == 4), son las rutas de los ficheros
 *             de estudiantes, asignaturas y matrículas, en ese orden.
 *
 * @details
 * 1. Carga los ficheros de datos.
 *    Hemos optado por crear variables para guardar el nombre de los ficheros para que si hay modificaciones solo haya que
 *    cambiar el valor de las variables. Si la carga falla, se avisa por cerr para notificar al usuario de que 
 *    el programa sigue con el sistema vacío para que lo tenga en cuenta.
 * 2. Bucle do-while: muestra el menú, lee la opción que introduzca el usuario y, en función de lo introducido, pide los
 *    datos necesarios y llama al método necesario de SistemaMatriculas o a la función auxiliar que necesite.
 *
 * Las variables id, asignatura y nombre las declaramos antes del switch para reutilizarlas en todos los casos.
 */
int main(int argc, char* argv[]) {
    SistemaMatriculas sistema;
    int id; 
    string asignatura;
    string nombre;

    string fich_estudiantes = "data/estudiantes.txt", fich_asig = "data/asignaturas.txt", fich_matri = "data/matriculas.txt";
    if (argc == 4) { fich_estudiantes = argv[1]; fich_asig = argv[2]; fich_matri = argv[3]; }
    if (!sistema.cargarFicheros(fich_estudiantes, fich_asig, fich_matri))
        cerr << "Aviso: no se pudieron cargar los ficheros de datos.\n";

    int opcion;
    do {
        mostrarMenu();
        opcion = leerID("¿Qué opción eliges?: ");
        switch (opcion) {
            case 1: {
                id = leerID("Introduce el ID del estudiante al que desea dar de alta: ");
                nombre = leerString("Introduce el nombre del estudiante: ");
                if (sistema.altaEstudiante(id, nombre))
                    cout << "Estudiante dado de alta correctamente.\n";
                else
                    cout << "Error: ya existe un estudiante con ese ID.\n";
                break;
            }
            case 2: {
                id = leerID("Introduce el ID del estudiante al que desea dar de baja: ");
                if (sistema.bajaEstudiante(id))
                    cout << "Estudiante dado de baja correctamente.\n";
                else
                    cout << "Error: no existe ningun estudiante con ese ID.\n";
                break;
            }
            case 3: {
                asignatura = leerString("Introduce el codigo de la asignatura que desea crear: ");
                nombre = leerString("Introduce el nombre de la asignatura: ");
                int creditos = leerID("Introduce los creditos de la asignatura: ");
                if (sistema.crearAsignatura(Asignatura(asignatura, nombre, creditos)))
                    cout << "Asignatura creada correctamente.\n";
                else
                    cout << "Error: ya existe una asignatura con ese codigo.\n";
                break;
            }
            case 4: {
                asignatura = leerString("Introduce el codigo de la asignatura que desea eliminar: ");
                if (sistema.eliminarAsignatura(asignatura))
                    cout << "Asignatura eliminada correctamente.\n";
                else
                    cout << "Error: no existe ninguna asignatura con ese codigo.\n";
                break;
            }
            case 5: {
                id = leerID("Introduce el ID del estudiante que desea matricular: ");
                asignatura = leerString("Introduce el codigo de la asignatura: ");
                if (sistema.matricular(id, asignatura))
                    cout << "Estudiante matriculado correctamente.\n";
                else
                    cout << "Error: el estudiante o la asignatura no existen, o ya estaba matriculado.\n";
                break;
            }
            case 6: {
                id = leerID("Introduce el ID del estudiante que desea desmatricular: ");
                asignatura = leerString("Introduce el codigo de la asignatura: ");
                if (sistema.desmatricular(id, asignatura))
                    cout << "Estudiante desmatriculado correctamente.\n";
                else
                    cout << "Error: el estudiante o la asignatura no existen, o no estaba matriculado.\n";
                break;
            }
            case 7: sistema.listarEstudiantes(); break;
            case 8: sistema.listarAsignaturas(); break;
            case 9: {
                id = leerID("Introduce el ID del estudiante: ");
                if (!sistema.asignaturasDeEstudiante(id))
                    cout << "Error: no existe ningun estudiante con ese ID.\n";
                break;
            }
            case 10: {
                asignatura = leerString("Introduce el codigo de la asignatura: ");
                if (!sistema.estudiantesPorAsignatura(asignatura))
                    cout << "Error: no existe ninguna asignatura con ese codigo.\n";
                break;
            }

            case 11: mostrarRanking(sistema); break;
            case 12: mostrarTop(sistema); break;
            case 13: mostrarMedia(sistema); break;
            case 14: mostrarSinMatricula(sistema); break;
            case 15: mostrarAsignaturasEnComun(sistema); break;
            case 0: cout << "Has salido del menú\n"; break;
            default: cout << "Opción no válida, elige un número del 0 al 15.\n"; break;
        }
    } while (opcion != 0);

    return 0;
}
