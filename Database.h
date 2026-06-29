#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>

class Database {
private:
    void *entorno;
    void *conexion;
    bool conectado;

    std::string escapar(const std::string &valor);
    std::string obtenerError(short tipoHandle, void *handle);

public:
    Database();
    ~Database();

    bool abrir(const std::string &baseDatos);
    void cerrar();
    bool crearTablas();
    bool ejecutar(const std::string &sql);
    std::vector<std::vector<std::string>> consultar(const std::string &sql);
    std::string textoSql(const std::string &valor);
};

#endif
