#include "TurnoDAO.h"

#include <cstdlib>

TurnoDAO::TurnoDAO(Database *database) {
    this->database = database;
}

bool TurnoDAO::guardar(int idPaciente, int idMedico, const std::string &fecha, const std::string &hora, const std::string &motivo) {
    std::string sql =
        "INSERT INTO turnos (id_paciente, id_medico, fecha, hora, estado, motivo, observaciones) VALUES (" +
        std::to_string(idPaciente) + "," +
        std::to_string(idMedico) + "," +
        database->textoSql(fecha) + "," +
        database->textoSql(hora) + "," +
        "'Pendiente'," +
        database->textoSql(motivo) + "," +
        "''" +
        ");";

    return database->ejecutar(sql);
}

bool TurnoDAO::cambiarEstado(int idTurno, const std::string &estado) {
    std::string sql =
        "UPDATE turnos SET estado = " + database->textoSql(estado) +
        " WHERE id = " + std::to_string(idTurno) + ";";

    return database->ejecutar(sql);
}

std::vector<TurnoRegistro> TurnoDAO::listar() {
    std::vector<TurnoRegistro> turnos;
    std::string sql =
        "SELECT t.id, t.id_paciente, t.id_medico, "
        "CONCAT(p.nombre, ' ', p.apellido) AS paciente, "
        "CONCAT(m.nombre, ' ', m.apellido) AS medico, "
        "t.fecha, t.hora, t.estado, IFNULL(t.motivo, ''), IFNULL(t.observaciones, '') "
        "FROM turnos t "
        "INNER JOIN pacientes p ON p.id = t.id_paciente "
        "INNER JOIN medicos m ON m.id = t.id_medico "
        "ORDER BY t.fecha, t.hora;";

    std::vector<std::vector<std::string>> filas = database->consultar(sql);
    for (std::vector<std::string> fila : filas) {
        if (fila.size() >= 10) {
            TurnoRegistro turno;
            turno.id = std::atoi(fila[0].c_str());
            turno.idPaciente = std::atoi(fila[1].c_str());
            turno.idMedico = std::atoi(fila[2].c_str());
            turno.paciente = fila[3];
            turno.medico = fila[4];
            turno.fecha = fila[5];
            turno.hora = fila[6];
            turno.estado = fila[7];
            turno.motivo = fila[8];
            turno.observaciones = fila[9];
            turnos.push_back(turno);
        }
    }

    return turnos;
}
