/**
 * @file Estudiante.cpp
 * @brief Implementacion del TDA Estudiante.
 * @author Pablo Contreras (parte asignada en el equipo)
 */
#include "Estudiante.h"

#include <iostream>

Estudiante::Estudiante() : id(0) {}
Estudiante::Estudiante(int id, const std::string& nombre)
    : id(id), nombre(nombre) {}

int Estudiante::getId() const { return id; }
std::string Estudiante::getNombre() const { return nombre; }

bool Estudiante::anadirAsignatura(const std::string& codigo) {
    // insert devuelve {iterador, se_inserto}; si ya esta, no duplica.
    return asignaturas.insert(codigo).second;
}

bool Estudiante::quitarAsignatura(const std::string& codigo) {
    // erase(clave) devuelve el numero de elementos eliminados (0 o 1 en set).
    return asignaturas.erase(codigo) != 0;
}

const std::set<std::string>& Estudiante::getAsignaturas() const {
    return asignaturas;
}

bool Estudiante::operator<(const Estudiante& otro) const {
    // Dos alumnos se comparan por identificador, no por nombre.
    return id < otro.id;
}

void Estudiante::mostrar() const {
    std::cout << id << " - " << nombre << " | Asignaturas: ";
    if (asignaturas.empty()) {
        std::cout << "ninguna";
    } else {
        bool primera = true;
        for (const std::string& codigo : asignaturas) {
            if (!primera) std::cout << ", ";
            std::cout << codigo;
            primera = false;
        }
    }
    std::cout << '\n';
}
