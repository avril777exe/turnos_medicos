#include "Usuario.h"
#include <iostream>

using namespace std;


// Constructor vacío
Usuario::Usuario() {
    id = 0;
    nombreUsuario = "";
    contrasenaHash = "";
    rol = "";
    ultimoAcceso = "";
}


// Constructor con parámetros
Usuario::Usuario(
    int id,
    string nombreUsuario,
    string contrasenaHash,
    string rol,
    string ultimoAcceso
) {
    this->id = id;
    this->nombreUsuario = nombreUsuario;
    this->contrasenaHash = contrasenaHash;
    this->rol = rol;
    this->ultimoAcceso = ultimoAcceso;
}


// Getters
int Usuario::getId() {
    return id;
}

string Usuario::getNombreUsuario() {
    return nombreUsuario;
}

string Usuario::getContrasenaHash() {
    return contrasenaHash;
}

string Usuario::getRol() {
    return rol;
}

string Usuario::getUltimoAcceso() {
    return ultimoAcceso;
}


// Setters
void Usuario::setNombreUsuario(string nombreUsuario) {
    this->nombreUsuario = nombreUsuario;
}

void Usuario::setContrasenaHash(string contrasenaHash) {
    this->contrasenaHash = contrasenaHash;
}

void Usuario::setRol(string rol) {
    this->rol = rol;
}

void Usuario::setUltimoAcceso(string ultimoAcceso) {
    this->ultimoAcceso = ultimoAcceso;
}


// Verifica si el usuario es administrador
bool Usuario::esAdministrador() {
    return rol == "admin";
}


// Verifica si el usuario es recepcionista
bool Usuario::esRecepcionista() {
    return rol == "recepcionista";
}


// Muestra información del usuario
void Usuario::mostrarDatos() {

    cout << "----- DATOS DEL USUARIO -----" << endl;

    cout << "ID: " << id << endl;
    cout << "Usuario: " << nombreUsuario << endl;
    cout << "Rol: " << rol << endl;
    cout << "Ultimo acceso: " << ultimoAcceso << endl;
}