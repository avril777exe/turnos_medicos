#ifndef PACIENTE_DAO_H
#define PACIENTE_DAO_H

#include <vector>
#include "Paciente.h"
#include "Database.h"

class PacienteDAO {
private:
    Database *database;

public:
    PacienteDAO(Database *database);

    bool guardar(Paciente paciente);
    std::vector<Paciente> listar();
};

#endif
