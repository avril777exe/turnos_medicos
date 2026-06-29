#ifndef USUARIO_H
#define USUARIO_H

#include <string>

using namespace std;

class Usuario {

private:
    int id;
    string nombreUsuario;
    string contrasenaHash;
    string rol;
    string ultimoAcceso;

public:

    // Constructor vacío
    Usuario();

    // Constructor con parámetros
    Usuario(
        int id,
        string nombreUsuario,
        string contrasenaHash,
        string rol,
        string ultimoAcceso
    );

    // Getters
    int getId();
    string getNombreUsuario();
    string getContrasenaHash();
    string getRol();
    string getUltimoAcceso();


    // Setters
    void setNombreUsuario(string nombreUsuario);
    void setContrasenaHash(string contrasenaHash);
    void setRol(string rol);
    void setUltimoAcceso(string ultimoAcceso);


    // Métodos propios
    bool esAdministrador();
    bool esRecepcionista();
    void mostrarDatos();
};

#endif