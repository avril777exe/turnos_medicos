#include "PacienteDAO.h"

#include <cstdlib>

PacienteDAO::PacienteDAO(Database *database) {
    this->database = database;
}

bool PacienteDAO::guardar(Paciente paciente) {
    std::string sql =
        "INSERT INTO pacientes "
        "(nombre, apellido, dni, telefono, email, fecha_nacimiento, obra_social) VALUES (" +
        database->textoSql(paciente.getNombre()) + "," +
        database->textoSql(paciente.getApellido()) + "," +
        database->textoSql(paciente.getDni()) + "," +
        database->textoSql(paciente.getTelefono()) + "," +
        database->textoSql(paciente.getEmail()) + "," +
        "NULL," +
        database->textoSql(paciente.getObraSocial()) + ");";

    return database->ejecutar(sql);
}

std::vector<Paciente> PacienteDAO::listar() {
    std::vector<Paciente> pacientes;
    std::string sql =
        "SELECT id, nombre, apellido, dni, telefono, IFNULL(email, ''), "
        "IFNULL(fecha_nacimiento, ''), IFNULL(obra_social, '') "
        "FROM pacientes ORDER BY apellido, nombre;";

    std::vector<std::vector<std::string>> filas = database->consultar(sql);
    for (std::vector<std::string> fila : filas) {
        if (fila.size() >= 8) {
            pacientes.push_back(Paciente(
                std::atoi(fila[0].c_str()),
                fila[1],
                fila[2],
                fila[3],
                fila[4],
                fila[5],
                fila[6],
                fila[7]
            ));
        }
    }

    return pacientes;
}
