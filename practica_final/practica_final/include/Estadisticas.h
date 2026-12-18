/**
 * @file Estadisticas.h
 * @brief Módulo opcional: estadísticas de matrículas.
 * @author Víctor Sánchez (parte asignada en el equipo)
 *
 * @details
 * El constructor lee el sistema y guarda las matrículas como pares
 * (id, asignatura). Los métodos calculan las estadísticas a partir de ahí
 * y las devuelven, y el main las imprime. El objeto se crea al elegir la
 * opción del menú para que los datos estén siempre actualizados.
 *
 * Estructuras (distintas de set/map, como pide la parte opcional):
 * - vector: para datos, sinMatricula y el top n (solo se añade al final y se recorre).
 * - priority_queue: para el ranking, saca siempre la asignatura con más alumnos.
 * - list: para las asignaturas en común (no se sabe cuántas habrá).
 */
#ifndef ESTADISTICAS_H
#define ESTADISTICAS_H

#include <string>
#include <vector>
#include <utility>
#include <queue>
#include <list>
#include "SistemaMatriculas.h"

class Estadisticas {
private:
    std::vector<std::pair<int, std::string>> datos;   
    std::vector<int> sinMatricula;                    

public:
    /**
     * @brief Rellena datos con las matrículas de cada estudiante. Los que no
     *        tienen ninguna van a sinMatricula (en datos no aparecerán).
     * @param s Sistema del que se leen los datos (no se modifica)
     * @note Como el getEstudiantes devuelve un map, a la hora de ir insertando los id 
     *       en datos, siempre estará ordenado de menor a mayor por ids, permitiendo que 
     *       todas las asignaturas del mismo id salgan juntas.
     */
    Estadisticas(const SistemaMatriculas& s);

    /**
     * @brief Ranking de asignaturas de más a menos alumnos.
     * @return Cola con pares (nº alumnos, asignatura). El nº va primero para
     *         que la cola ordene por él.
     * @note Primero cuento en un map cuántas veces aparece cada asignatura en datos,
     *       para que así la priority queue ordene en base a ese recuento.
     */
    std::priority_queue<std::pair<int, std::string>> rankingAsignaturas() const;

    /**
     * @brief Las n asignaturas con más alumnos.
     * @param n Número de asignaturas que se quieren
     * @return vector con pares (nº alumnos, asignatura). Si hay menos de n, todas.
     * @note Uso el método rankingAsignaturas y saco solo los n primeros. 
     *       Devuelvo un vector porque al sacar de la priority queue ya está ordenado.
     */
    std::vector<std::pair<int, std::string>> topAsignaturas(int n) const;

    /**
     * @brief Media de asignaturas por estudiante (matrículas / estudiantes).
     * @return La media, o 0 si no hay estudiantes.
     * @note Los IDs distintos los cuento con un set, ya que así no se puede repetir un mismo id y
     *       sumo los de sinMatricula, que cuentan como 0 asignaturas.
     */
    double mediaAsignaturasPorEstudiante() const;

    /**
     * @brief IDs de los estudiantes sin ninguna matrícula.
     * @return vector con los IDs, de menor a mayor.
     */
    std::vector<int> estudiantesSinMatricula() const;

    /**
     * @brief Asignaturas que tienen en común dos estudiantes.
     * @param id1 ID del primer estudiante
     * @param id2 ID del segundo estudiante
     * @return Lista con las asignaturas comunes (vacía si no hay o si los IDs son iguales).
     * @note Lo hago en un solo recorrido: como datos está ordenado por id, las
     *       asignaturas del id menor salen siempre antes que las del mayor.
     *       Las guardo en un set y compruebo las del id mayor para ver cuáles 
     *       coinciden y añadirlas a la lista de comunes.
     */
    std::list<std::string> asignaturasEnComun(int id1, int id2) const;
};

#endif
