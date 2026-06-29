#ifndef TURNO_DAO_H
#define TURNO_DAO_H

#include <string>
#include <vector>
#include "Database.h"

struct TurnoRegistro {
    int id;
    int idPaciente;
    int idMedico;
    std::string paciente;
    std::string medico;
    std::string fecha;
    std::string hora;
    std::string estado;
    std::string motivo;
    std::string observaciones;
};

class TurnoDAO {
private:
    Database *database;

public:
    TurnoDAO(Database *database);

    bool guardar(int idPaciente, int idMedico, const std::string &fecha, const std::string &hora, const std::string &motivo);
    bool cambiarEstado(int idTurno, const std::string &estado);
    std::vector<TurnoRegistro> listar();
};

#endif
