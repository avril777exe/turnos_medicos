#ifndef ESPECIALIDAD_DAO_H
#define ESPECIALIDAD_DAO_H

#include <vector>
#include "Especialidad.h"
#include "Database.h"

class EspecialidadDAO {
private:
    Database *database;

public:
    EspecialidadDAO(Database *database);

    bool guardar(Especialidad especialidad);
    std::vector<Especialidad> listar();
};

#endif
