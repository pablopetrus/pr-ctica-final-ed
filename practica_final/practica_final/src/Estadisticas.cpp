/**
 * @file Estadisticas.cpp
 * @brief Implementación del módulo de estadísticas (la documentación está en Estadisticas.h).
 * @author Víctor Sánchez (parte asignada en el equipo)
 */

#include <string>
#include <vector>
#include <utility>
#include <queue>
#include <map>
#include <set>
#include "list"
#include "SistemaMatriculas.h"
#include "Estadisticas.h"

using namespace std;

    Estadisticas::Estadisticas(const SistemaMatriculas& s) {
        const map<int, Estudiante>& estudiantes = s.getEstudiantes();
        const map<string, set<int>>& matriculas = s.getMatriculas();

        map<int, Estudiante>::const_iterator ite;
        for (ite = estudiantes.begin(); ite != estudiantes.end(); ++ite) {
            int id = ite->first;
            bool tieneAsignaturas = false;

            map<string, set<int>>::const_iterator it;
            for (it = matriculas.begin(); it != matriculas.end(); ++it) {
                if (it->second.count(id) > 0) {          
                    pair<int, string> p(id, it->first);  
                    datos.push_back(p);
                    tieneAsignaturas = true;
                }
            }

            if (!tieneAsignaturas)
                sinMatricula.push_back(id);
        }
    }

   
    priority_queue<pair<int, string>> Estadisticas::rankingAsignaturas() const {

        map<string, int> conteo;
        for (size_t i = 0; i < datos.size(); i++) {
            conteo[datos[i].second]++;
        }

        
        priority_queue<pair<int, string>> cola;
        map<string, int>::const_iterator it;
        for (it = conteo.begin(); it != conteo.end(); ++it) {
            pair<int, string> p(it->second, it->first);  
            cola.push(p);
        }

        return cola;
    }
    
   
    vector<pair<int, string>> Estadisticas::topAsignaturas(int n) const {
        priority_queue<pair<int, string>> cola = rankingAsignaturas();
        vector<pair<int, string>> top;
        int tam = 0;

        while (!cola.empty() && tam < n) {   
            top.push_back(cola.top());
            cola.pop();
            tam++;
        }
        return top;
    }
    double Estadisticas::mediaAsignaturasPorEstudiante() const {
        double media = 0.0;
        set<int> ids;                                 
        for (size_t i = 0; i < datos.size(); i++)
            ids.insert(datos[i].first);

        int totalEstudiantes = ids.size() + sinMatricula.size();

        if (totalEstudiantes == 0)
            return media;                                

        media = (double) datos.size() / totalEstudiantes;
        return media;
    }  
    
    std::vector<int> Estadisticas::estudiantesSinMatricula() const  {
        return sinMatricula;
    }  

    list<string> Estadisticas::asignaturasEnComun(int id1, int id2) const {

        int menor = id1, mayor = id2;
        if (id1 > id2) {
            menor = id2;
            mayor = id1;
        }

        set<string> asigMenor;
        list<string> comunes;
        for (size_t i = 0; i < datos.size(); i++) {
            if (datos[i].first == menor)
                asigMenor.insert(datos[i].second);         
            else if (datos[i].first == mayor && asigMenor.count(datos[i].second) > 0)
                comunes.push_back(datos[i].second);            
        }
        return comunes;
    }


