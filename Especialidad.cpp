#include "Especialidad.h"
#include <iostream>

using namespace std;


// Constructor vacío
Especialidad::Especialidad() {
    id = 0;
    nombre = "";
    descripcion = "";
}


// Constructor con parámetros
Especialidad::Especialidad(
    int id,
    string nombre,
    string descripcion
) {
    this->id = id;
    this->nombre = nombre;
    this->descripcion = descripcion;
}


// Getters
int Especialidad::getId() {
    return id;
}

string Especialidad::getNombre() {
    return nombre;
}

string Especialidad::getDescripcion() {
    return descripcion;
}


// Setters
void Especialidad::setNombre(string nombre) {
    this->nombre = nombre;
}

void Especialidad::setDescripcion(string descripcion) {
    this->descripcion = descripcion;
}


// Mostrar datos de la especialidad
void Especialidad::mostrarDatos() {
    cout << "----- ESPECIALIDAD -----" << endl;
    cout << "ID: " << id << endl;
    cout << "Nombre: " << nombre << endl;
    cout << "Descripcion: " << descripcion << endl;
}