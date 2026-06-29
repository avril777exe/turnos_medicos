#include "EspecialidadDAO.h"

#include <cstdlib>

EspecialidadDAO::EspecialidadDAO(Database *database) {
    this->database = database;
}

bool EspecialidadDAO::guardar(Especialidad especialidad) {
    std::string sql =
        "INSERT INTO especialidades (nombre, descripcion) VALUES (" +
        database->textoSql(especialidad.getNombre()) + "," +
        database->textoSql(especialidad.getDescripcion()) + ");";

    return database->ejecutar(sql);
}

std::vector<Especialidad> EspecialidadDAO::listar() {
    std::vector<Especialidad> especialidades;
    std::string sql = "SELECT id, nombre, IFNULL(descripcion, '') FROM especialidades ORDER BY nombre;";

    std::vector<std::vector<std::string>> filas = database->consultar(sql);
    for (std::vector<std::string> fila : filas) {
        if (fila.size() >= 3) {
            especialidades.push_back(Especialidad(std::atoi(fila[0].c_str()), fila[1], fila[2]));
        }
    }

    return especialidades;
}
