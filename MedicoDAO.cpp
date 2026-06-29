#include "MedicoDAO.h"

#include <cstdlib>

MedicoDAO::MedicoDAO(Database *database) {
    this->database = database;
}

bool MedicoDAO::guardar(Medico medico) {
    std::string sql =
        "INSERT INTO medicos "
        "(nombre, apellido, especialidad, matricula, telefono, id_especialidad) VALUES (" +
        database->textoSql(medico.getNombre()) + "," +
        database->textoSql(medico.getApellido()) + "," +
        database->textoSql(medico.getEspecialidad()) + "," +
        database->textoSql(medico.getMatricula()) + "," +
        database->textoSql(medico.getTelefono()) + "," +
        "NULL);";

    return database->ejecutar(sql);
}

std::vector<Medico> MedicoDAO::listar() {
    std::vector<Medico> medicos;
    std::string sql =
        "SELECT id, nombre, apellido, IFNULL(especialidad, ''), matricula, "
        "IFNULL(telefono, ''), IFNULL(id_especialidad, 0) "
        "FROM medicos ORDER BY apellido, nombre;";

    std::vector<std::vector<std::string>> filas = database->consultar(sql);
    for (std::vector<std::string> fila : filas) {
        if (fila.size() >= 7) {
            medicos.push_back(Medico(
                std::atoi(fila[0].c_str()),
                fila[1],
                fila[2],
                fila[3],
                fila[4],
                fila[5],
                std::atoi(fila[6].c_str())
            ));
        }
    }

    return medicos;
}
