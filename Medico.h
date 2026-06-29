#ifndef MEDICO_H
#define MEDICO_H

#include <string>

using namespace std;

class Medico {

private:
    int id;
    string nombre;
    string apellido;
    string especialidad;
    string matricula;
    string telefono;
    int idEspecialidad;

public:
    // Constructor vacío
    Medico();

    // Constructor con parámetros
    Medico(
        int id,
        string nombre,
        string apellido,
        string especialidad,
        string matricula,
        string telefono,
        int idEspecialidad
    );

    // Getters
    int getId();
    string getNombre();
    string getApellido();
    string getEspecialidad();
    string getMatricula();
    string getTelefono();
    int getIdEspecialidad();

    // Setters
    void setNombre(string nombre);
    void setApellido(string apellido);
    void setEspecialidad(string especialidad);
    void setMatricula(string matricula);
    void setTelefono(string telefono);
    void setIdEspecialidad(int idEspecialidad);

    // Métodos
    void mostrarDatos();
};

#endif