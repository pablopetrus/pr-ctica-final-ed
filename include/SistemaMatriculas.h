/**
 * @file SistemaMatriculas.h
 * @brief Clase principal del sistema de matrículas.
 * @author Lucas Aguayo (parte asignada en el equipo)
 *
 * @details
 * Contrato: todas las operaciones que modifican el sistema devuelven bool
 * (true = correcta, false = error) y NO imprimen mensajes de error; eso lo
 * hace el menú (main.cpp). Los listados sí imprimen.
 */
#ifndef SISTEMA_MATRICULAS_H
#define SISTEMA_MATRICULAS_H

#include <map>
#include <set>
#include <string>
#include "Estudiante.h"
#include "Asignatura.h"

/**
 * @brief Gestiona estudiantes, asignaturas y matrículas manteniendo
 *        coherentes las relaciones entre ellos.
 */
class SistemaMatriculas {
private:
    std::map<int, Estudiante> estudiantes;               ///< ID -> Estudiante (búsqueda O(log n), listado ordenado por ID)
    std::set<Asignatura> asignaturas;                    ///< Asignaturas sin duplicados, ordenadas por código
    std::map<std::string, std::set<int>> matriculas;     ///< Código asignatura -> IDs matriculados

public:
    /** @brief Constructor por defecto: crea un sistema vacío. */
    SistemaMatriculas();

    /* ----- Estudiantes ----- */

    /**
     * @brief Da de alta un estudiante.
     * @param id Identificador del estudiante
     * @param nombre Nombre del estudiante
     * @return false si ya existe un estudiante con ese id
     */
    bool altaEstudiante(int id, const std::string& nombre);

    /**
     * @brief Da de baja un estudiante.
     * @details Borra también su id de todas las asignaturas en las que estaba matriculado.
     * @param id Identificador del estudiante
     * @return false si no existe
     */
    bool bajaEstudiante(int id);

    /**
     * @brief Comprueba si existe un estudiante.
     * @param id Identificador del estudiante
     * @return true si existe
     */
    bool existeEstudiante(int id) const;

    /* ----- Asignaturas ----- */

    /**
     * @brief Crea una asignatura.
     * @details Se mantiene la regla de que toda asignatura que existe tiene su
     * entrada en matriculas, para comprobar de forma más limpia si una
     * asignatura existe (buscando su código en matriculas). Por eso, al crear
     * una asignatura también se crea su entrada en matriculas, aunque tenga un
     * set vacío asociado.
     * @param a Asignatura a crear
     * @return false si ya existe una con ese código
     */
    bool crearAsignatura(const Asignatura& a);

    /**
     * @brief Elimina una asignatura y desmatricula a todos sus alumnos.
     * @details Para buscar la asignatura a eliminar se hace un find con una
     * asignatura "de mentira" que solo tiene ese código. Como se ha comprobado
     * antes que existe, devuelve el iterador a su posición y se elimina después
     * con erase.
     * @param codigo Código de la asignatura
     * @return false si no existe
     */
    bool eliminarAsignatura(const std::string& codigo);

    /**
     * @brief Comprueba si existe una asignatura.
     * @param codigo Código de la asignatura
     * @return true si existe
     */
    bool existeAsignatura(const std::string& codigo) const;

    /* ----- Matrículas ----- */

    /**
     * @brief Matricula a un estudiante en una asignatura.
     * @details Si no existe la asignatura o el alumno, no se hace nada.
     * @param id Identificador del estudiante
     * @param codigo Código de la asignatura
     * @return false si no existe el alumno o la asignatura, o si ya estaba matriculado
     */
    bool matricular(int id, const std::string& codigo);

    /**
     * @brief Desmatricula a un estudiante de una asignatura.
     * @details Misma lógica que matricular, pero con erase en vez de insert.
     * @param id Identificador del estudiante
     * @param codigo Código de la asignatura
     * @return false si no existe el alumno o la asignatura, o si no estaba matriculado
     */
    bool desmatricular(int id, const std::string& codigo);

    /* ----- Consultas ----- */

    /**
     * @brief Muestra los estudiantes ordenados por ID.
     * @details El map nos da la ventaja de que, al recorrerlo, ya nos da los
     * estudiantes ordenados por su clave (el ID).
     */
    void listarEstudiantes() const;

    /** @brief Muestra las asignaturas ordenadas por código. */
    void listarAsignaturas() const;

    /**
     * @brief Muestra las asignaturas en las que está matriculado un estudiante.
     * @param id Identificador del estudiante
     * @return false si el estudiante no existe
     */
    bool asignaturasDeEstudiante(int id) const;

    /**
     * @brief Muestra los estudiantes matriculados en una asignatura.
     * @param codigo Código de la asignatura
     * @return false si la asignatura no existe
     */
    bool estudiantesPorAsignatura(const std::string& codigo) const;

    /* ----- Acceso de solo lectura (para los módulos opcionales) ----- */

    /** @brief Devuelve el map de estudiantes (solo lectura). */
    const std::map<int, Estudiante>& getEstudiantes() const;
    /** @brief Devuelve el set de asignaturas (solo lectura). */
    const std::set<Asignatura>& getAsignaturas() const;
    /** @brief Devuelve el map de matrículas (solo lectura). */
    const std::map<std::string, std::set<int>>& getMatriculas() const;

    /* ----- Ficheros ----- */

    /**
     * @brief Carga los tres ficheros de data/ (formato descrito en readme.txt).
     * @details Se recorre cada línea del fichero con un bucle. La condición del
     * bucle es leer el primer campo; si se lee bien, se leen los demás campos y
     * se procesa la información llamando a altaEstudiante, crearAsignatura o
     * matricular.
     * @param fEstudiantes Ruta del fichero de estudiantes
     * @param fAsignaturas Ruta del fichero de asignaturas
     * @param fMatriculas Ruta del fichero de matrículas
     * @return false si algún fichero no se puede abrir
     */
    bool cargarFicheros(const std::string& fEstudiantes,
                        const std::string& fAsignaturas,
                        const std::string& fMatriculas);
};

#endif
