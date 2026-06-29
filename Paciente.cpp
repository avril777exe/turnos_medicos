#include "Paciente.h"
#include <iostream>

using namespace std;


// Constructor vacío
Paciente::Paciente() {
    id = 0;
    nombre = "";
    apellido = "";
    dni = "";
    telefono = "";
    email = "";
    fechaNacimiento = "";
    obraSocial = "";
}


// Constructor con parámetros
Paciente::Paciente(
    int id,
    string nombre,
    string apellido,
    string dni,
    string telefono,
    string email,
    string fechaNacimiento,
    string obraSocial
) {
    this->id = id;
    this->nombre = nombre;
    this->apellido = apellido;
    this->dni = dni;
    this->telefono = telefono;
    this->email = email;
    this->fechaNacimiento = fechaNacimiento;
    this->obraSocial = obraSocial;
}


// Getters
int Paciente::getId() {
    return id;
}

string Paciente::getNombre() {
    return nombre;
}

string Paciente::getApellido() {
    return apellido;
}

string Paciente::getDni() {
    return dni;
}

string Paciente::getTelefono() {
    return telefono;
}

string Paciente::getEmail() {
    return email;
}

string Paciente::getFechaNacimiento() {
    return fechaNacimiento;
}

string Paciente::getObraSocial() {
    return obraSocial;
}


// Setters
void Paciente::setNombre(string nombre) {
    this->nombre = nombre;
}

void Paciente::setApellido(string apellido) {
    this->apellido = apellido;
}

void Paciente::setDni(string dni) {
    this->dni = dni;
}

void Paciente::setTelefono(string telefono) {
    this->telefono = telefono;
}

void Paciente::setEmail(string email) {
    this->email = email;
}

void Paciente::setFechaNacimiento(string fechaNacimiento) {
    this->fechaNacimiento = fechaNacimiento;
}

void Paciente::setObraSocial(string obraSocial) {
    this->obraSocial = obraSocial;
}


// Mostrar información
void Paciente::mostrarDatos() {
    cout << "----- DATOS DEL PACIENTE -----" << endl;
    cout << "ID: " << id << endl;
    cout << "Nombre: " << nombre << " " << apellido << endl;
    cout << "DNI: " << dni << endl;
    cout << "Telefono: " << telefono << endl;
    cout << "Email: " << email << endl;
    cout << "Fecha de nacimiento: " << fechaNacimiento << endl;
    cout << "Obra social: " << obraSocial << endl;
}