/**
 * @file SistemaMatriculas.cpp 
 * @brief Implementación del TDA SistemaMatriculas
 * @author Lucas Aguayo (parte asignada en el equipo)
 */

#include "SistemaMatriculas.h"
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

SistemaMatriculas::SistemaMatriculas() {}

bool SistemaMatriculas::altaEstudiante(int id, const string& nombre) {
    pair <int, Estudiante> estudiante(id, Estudiante(id, nombre));
    return estudiantes.insert(estudiante).second;
}

bool SistemaMatriculas::bajaEstudiante(int id) {
    bool existe = estudiantes.erase(id);
    // borramos al estudiante de las matriculas
    if (existe) {
        for(auto it = matriculas.begin(); it != matriculas.end(); it++)
            (*it).second.erase(id);
        
        return true;
    }

    return false;
}

bool SistemaMatriculas::existeEstudiante(int id) const { 
    return estudiantes.find(id) != estudiantes.end();
}

bool SistemaMatriculas::crearAsignatura(const Asignatura& a) {
    bool existe = existeAsignatura(a.getCodigo());
    if (!existe) {
        asignaturas.insert(a);
        matriculas[a.getCodigo()];
        return true;
    }
    return false;
}
bool SistemaMatriculas::eliminarAsignatura(const string& codigo) {
    bool existe = existeAsignatura(codigo);
    if (existe) {
        auto a = asignaturas.find(Asignatura(codigo));
        asignaturas.erase(*a);
        // desmatriculamos a los alumnos
        auto m = matriculas.find(codigo);
        for (auto it = m->second.begin(); it != m->second.end(); it++) {
            auto e = estudiantes.find(*it);
            e->second.quitarAsignatura(codigo);
        }
        matriculas.erase(m);

        return true;
    }

    return false; 
}
bool SistemaMatriculas::existeAsignatura(const string& codigo) const { 
    return matriculas.find(codigo) != matriculas.end();
}

bool SistemaMatriculas::matricular(int id, const string& codigo) {
    auto itEst = estudiantes.find(id);
    auto itMat = matriculas.find(codigo);

    if (itEst == estudiantes.end() || itMat == matriculas.end())
        return false;                                   // no existe alguno de los dos

    if (!itMat->second.insert(id).second)               // second porque devuelve bool ahi
        return false;                                   // ya estaba matriculado

    itEst->second.anadirAsignatura(codigo);     
    return true;
    
}

bool SistemaMatriculas::desmatricular(int id, const string& codigo) {
    auto itEst = estudiantes.find(id);
    auto itMat = matriculas.find(codigo);

    if (itEst == estudiantes.end() || itMat == matriculas.end())
        return false;                                   // no existe alguno de los dos

    if (!itMat->second.erase(id))                        
        return false;                                   // borrado no exitoso

    itEst->second.quitarAsignatura(codigo);     
    return true;    

}

void SistemaMatriculas::listarEstudiantes() const { 
    if (estudiantes.empty()) {
        cout << "No hay estudiantes registrados." << endl;
        return;
    }

    cout << "LISTADO DE ESTUDIANTES (" << estudiantes.size() << "): " << endl;
    for (auto it = estudiantes.begin(); it != estudiantes.end(); it++)
        it->second.mostrar();

}

void SistemaMatriculas::listarAsignaturas() const { 
    if (asignaturas.empty()) {
        cout << "No hay asignaturas registradas." << endl;
        return;
    }

    cout << "LISTADO DE ASIGNATURAS (" << asignaturas.size() << "): " << endl;
    for (auto it = asignaturas.begin(); it != asignaturas.end(); it++)
        it->mostrar();

}

bool SistemaMatriculas::asignaturasDeEstudiante(int id) const {
    if (!existeEstudiante(id))
        return false;
    
    cout << "ASIGNATURAS DE ESTUDIANTE (" << id << "): " << endl; 
    set<string> asignEst = estudiantes.find(id)->second.getAsignaturas();
    for (auto it = asignEst.begin(); it != asignEst.end(); it++) {
        auto a = asignaturas.find(Asignatura(*it));
        a->mostrar();
    }

    return true;
        
}
bool SistemaMatriculas::estudiantesPorAsignatura(const string& codigo) const {
    if (!existeAsignatura(codigo))
        return false;

    cout << "ESTUDIANTES DE ASIGNATURA (" << codigo << "): " << endl; 
    set<int> estudMat = matriculas.find(codigo)->second;
    for (auto it = estudMat.begin(); it != estudMat.end(); it++) {
        auto e = estudiantes.find(*it);
        e->second.mostrar();
    }

    return true;
    
}

const map<int, Estudiante>& SistemaMatriculas::getEstudiantes() const { return estudiantes; }
const set<Asignatura>& SistemaMatriculas::getAsignaturas() const { return asignaturas; }
const map<string, set<int>>& SistemaMatriculas::getMatriculas() const { return matriculas; }

bool SistemaMatriculas::cargarFicheros(const string& fEstudiantes,
                                       const string& fAsignaturas,
                                       const string& fMatriculas) {

    ifstream fest(fEstudiantes);
    if (!fest.is_open())  // comprobacion de que se ha abierto bien
        return false;
    
    string id, nombreE;
    while(getline(fest, id, ';')) { 
        getline(fest, nombreE);
        altaEstudiante(stoi(id), nombreE);
    }


    ifstream fasig(fAsignaturas);
    if (!fasig.is_open())  // comprobacion de que se ha abierto bien
        return false;
    
    string codigo, nombreA, creditos;
    while(getline(fasig, codigo, ';')) {
        getline(fasig, nombreA, ';');
        getline(fasig, creditos);
        Asignatura a(codigo, nombreA, stoi(creditos));
        crearAsignatura(a);
    }

    ifstream fmat(fMatriculas);
    if (!fmat.is_open())  // comprobacion de que se ha abierto bien
        return false;

    string idM, codigoM;
    while(getline(fmat, idM, ';')) {
        getline(fmat, codigoM);
        matricular(stoi(idM), codigoM);
    }

    return true;
}
