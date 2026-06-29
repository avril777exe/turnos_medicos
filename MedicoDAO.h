#ifndef MEDICO_DAO_H
#define MEDICO_DAO_H

#include <vector>
#include "Medico.h"
#include "Database.h"

class MedicoDAO {
private:
    Database *database;

public:
    MedicoDAO(Database *database);

    bool guardar(Medico medico);
    std::vector<Medico> listar();
};

#endif
