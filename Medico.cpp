#include "Medico.h"
#include <iostream>

using namespace std;


// Constructor vacío
Medico::Medico() {
    id = 0;
    nombre = "";
    apellido = "";
    especialidad = "";
    matricula = "";
    telefono = "";
    idEspecialidad = 0;
}


// Constructor con parámetros
Medico::Medico(
    int id,
    string nombre,
    string apellido,
    string especialidad,
    string matricula,
    string telefono,
    int idEspecialidad
) {
    this->id = id;
    this->nombre = nombre;
    this->apellido = apellido;
    this->especialidad = especialidad;
    this->matricula = matricula;
    this->telefono = telefono;
    this->idEspecialidad = idEspecialidad;
}


// Getters
int Medico::getId() {
    return id;
}

string Medico::getNombre() {
    return nombre;
}

string Medico::getApellido() {
    return apellido;
}

string Medico::getEspecialidad() {
    return especialidad;
}

string Medico::getMatricula() {
    return matricula;
}

string Medico::getTelefono() {
    return telefono;
}

int Medico::getIdEspecialidad() {
    return idEspecialidad;
}


// Setters
void Medico::setNombre(string nombre) {
    this->nombre = nombre;
}

void Medico::setApellido(string apellido) {
    this->apellido = apellido;
}

void Medico::setEspecialidad(string especialidad) {
    this->especialidad = especialidad;
}

void Medico::setMatricula(string matricula) {
    this->matricula = matricula;
}

void Medico::setTelefono(string telefono) {
    this->telefono = telefono;
}

void Medico::setIdEspecialidad(int idEspecialidad) {
    this->idEspecialidad = idEspecialidad;
}


// Mostrar información del médico
void Medico::mostrarDatos() {
    cout << "----- DATOS DEL MEDICO -----" << endl;
    cout << "ID: " << id << endl;
    cout << "Nombre: " << nombre << " " << apellido << endl;
    cout << "Especialidad: " << especialidad << endl;
    cout << "Matricula: " << matricula << endl;
    cout << "Telefono: " << telefono << endl;
    cout << "ID Especialidad: " << idEspecialidad << endl;
}