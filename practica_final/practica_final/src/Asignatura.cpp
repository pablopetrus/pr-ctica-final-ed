/**
 * @file Asignatura.cpp
 * @brief Implementacion del TDA Asignatura.
 * @author Pablo Contreras (parte asignada en el equipo)
 */
#include "Asignatura.h"

#include <iostream>

Asignatura::Asignatura() : creditos(0) {}

Asignatura::Asignatura(const std::string& codigo)
    : codigo(codigo), creditos(0) {}

Asignatura::Asignatura(const std::string& codigo,
                       const std::string& nombre, int creditos)
    : codigo(codigo), nombre(nombre), creditos(creditos) {}

std::string Asignatura::getCodigo() const { return codigo; }
std::string Asignatura::getNombre() const { return nombre; }
int Asignatura::getCreditos() const { return creditos; }

bool Asignatura::operator<(const Asignatura& otra) const {
    // El codigo es la identidad de la asignatura: no depende del nombre ni de ECTS.
    // set<Asignatura> considera equivalentes a y b si !(a < b) y !(b < a).
    return codigo < otra.codigo;
}

void Asignatura::mostrar() const {
    std::cout << codigo << " - " << nombre << " (" << creditos << " ECTS)\n";
}
