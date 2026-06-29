#ifndef TURNO_H
#define TURNO_H

#include <string>
#include "Paciente.h"
#include "Medico.h"

using namespace std;

class Turno {

private:
    int id;
    Paciente paciente;
    Medico medico;

    string fecha;
    string hora;
    string estado;
    string motivo;
    string observaciones;

public:

    // Constructor vacío
    Turno();

    // Constructor con parámetros
    Turno(
        int id,
        Paciente paciente,
        Medico medico,
        string fecha,
        string hora,
        string estado,
        string motivo,
        string observaciones
    );

    // Getters
    int getId();
    Paciente getPaciente();
    Medico getMedico();
    string getFecha();
    string getHora();
    string getEstado();
    string getMotivo();
    string getObservaciones();


    // Setters
    void setPaciente(Paciente paciente);
    void setMedico(Medico medico);
    void setFecha(string fecha);
    void setHora(string hora);
    void setEstado(string estado);
    void setMotivo(string motivo);
    void setObservaciones(string observaciones);


    // Métodos
    void cancelarTurno();
    void marcarAtendido();
    void mostrarDatos();
};

#endif