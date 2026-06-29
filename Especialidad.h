#ifndef ESPECIALIDAD_H
#define ESPECIALIDAD_H

#include <string>

using namespace std;

class Especialidad {

private:
    int id;
    string nombre;
    string descripcion;

public:
    // Constructor vacío
    Especialidad();

    // Constructor con parámetros
    Especialidad(
        int id,
        string nombre,
        string descripcion
    );

    // Getters
    int getId();
    string getNombre();
    string getDescripcion();

    // Setters
    void setNombre(string nombre);
    void setDescripcion(string descripcion);

    // Métodos
    void mostrarDatos();
};

#endif