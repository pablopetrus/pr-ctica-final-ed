/**
 * @file Estudiante.h
 * @brief TDA Estudiante.
 * @author Pablo Contreras (parte asignada en el equipo)
 *
 * @details
 * Además de sus datos, cada estudiante guarda el set de códigos de las
 * asignaturas en las que está matriculado (índice inverso), para que
 * "consultar asignaturas de un estudiante" sea directo.
 */
#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include <string>
#include <set>
#include <iostream>

/** @brief Estudiante identificado por un ID único. */
class Estudiante {
private:
    int id;                              ///< Identificador único
    std::string nombre;                  ///< Nombre completo
    std::set<std::string> asignaturas;   ///< Códigos de asignaturas matriculadas

public:
    /** @brief Constructor por defecto (necesario para algunos usos de map) */
    Estudiante();

    /**
     * @brief Constructor con id y nombre.
     * @param id Identificador único
     * @param nombre Nombre completo
     */
    Estudiante(int id, const std::string& nombre);

    /** @brief Devuelve el ID. */
    int getId() const;
    /** @brief Devuelve el nombre. */
    std::string getNombre() const;

    /**
     * @brief Añade un código de asignatura.
     * @details Usa el bool que devuelve set::insert: si ya estaba, no se duplica.
     * @param codigo Código de la asignatura
     * @return false si ya estaba (matrícula duplicada)
     */
    bool anadirAsignatura(const std::string& codigo);

    /**
     * @brief Quita un código de asignatura.
     * @details Usa el número de elementos que borra set::erase (0 o 1).
     * @param codigo Código de la asignatura
     * @return false si no estaba matriculado
     */
    bool quitarAsignatura(const std::string& codigo);

    /** @brief Asignaturas en las que está matriculado */
    const std::set<std::string>& getAsignaturas() const;

    /**
     * @brief Criterio de orden: por ID, no por nombre.
     * @param otro Estudiante con el que se compara
     * @return true si el ID de este estudiante es menor
     */
    bool operator<(const Estudiante& otro) const;

    /** @brief Muestra el estudiante por pantalla */
    void mostrar() const;
};

#endif
