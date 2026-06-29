#ifndef PACIENTE_H
#define PACIENTE_H

#include <string>

using namespace std;

class Paciente {

private:
    int id;
    string nombre;
    string apellido;
    string dni;
    string telefono;
    string email;
    string fechaNacimiento;
    string obraSocial;

public:
    // Constructor vacío
    Paciente();

    // Constructor con parámetros
    Paciente(
        int id,
        string nombre,
        string apellido,
        string dni,
        string telefono,
        string email,
        string fechaNacimiento,
        string obraSocial
    );

    // Getters
    int getId();
    string getNombre();
    string getApellido();
    string getDni();
    string getTelefono();
    string getEmail();
    string getFechaNacimiento();
    string getObraSocial();

    // Setters
    void setNombre(string nombre);
    void setApellido(string apellido);
    void setDni(string dni);
    void setTelefono(string telefono);
    void setEmail(string email);
    void setFechaNacimiento(string fechaNacimiento);
    void setObraSocial(string obraSocial);

    // Métodos
    void mostrarDatos();
};

#endif