/**
 * @file Asignatura.h
 * @brief TDA Asignatura.
 * @author Pablo Contreras (parte asignada en el equipo)
 *
 * @details
 * Una asignatura se identifica por su código (único). El orden (operator<)
 * se define por código para poder guardarlas en un set<Asignatura> sin duplicados.
 */
#ifndef ASIGNATURA_H
#define ASIGNATURA_H

#include <string>
#include <iostream>

/** @brief Asignatura identificada por un código único. */
class Asignatura {
private:
    std::string codigo;   ///< Identificador único (p.ej. "ED")
    std::string nombre;   ///< Nombre completo
    int creditos;         ///< Créditos ECTS

public:
    /** @brief Constructor por defecto */
    Asignatura();

    /**
     * @brief Constructor solo con código.
     * @details Sirve para buscar o borrar en el set: asignaturas.find(Asignatura("ED")).
     * @param codigo Código de la asignatura
     */
    explicit Asignatura(const std::string& codigo);

    /**
     * @brief Constructor completo.
     * @param codigo Código de la asignatura
     * @param nombre Nombre completo
     * @param creditos Créditos ECTS
     */
    Asignatura(const std::string& codigo, const std::string& nombre, int creditos);

    /** @brief Devuelve el código. */
    std::string getCodigo() const;
    /** @brief Devuelve el nombre. */
    std::string getNombre() const;
    /** @brief Devuelve los créditos ECTS. */
    int getCreditos() const;

    /**
     * @brief Criterio de orden: por código (lexicográfico).
     * @details El código es la identidad de la asignatura; el nombre y los
     * créditos no influyen. Un set considera equivalentes a y b si
     * !(a < b) y !(b < a).
     * @param otra Asignatura con la que se compara
     * @return true si el código de esta asignatura es menor
     */
    bool operator<(const Asignatura& otra) const;

    /** @brief Muestra la asignatura por pantalla */
    void mostrar() const;
};

#endif
