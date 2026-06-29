#include "Turno.h"
#include <iostream>

using namespace std;


// Constructor vacío
Turno::Turno() {
    id = 0;
    fecha = "";
    hora = "";
    estado = "Pendiente";
    motivo = "";
    observaciones = "";
}


// Constructor con parámetros
Turno::Turno(
    int id,
    Paciente paciente,
    Medico medico,
    string fecha,
    string hora,
    string estado,
    string motivo,
    string observaciones
) {
    this->id = id;
    this->paciente = paciente;
    this->medico = medico;
    this->fecha = fecha;
    this->hora = hora;
    this->estado = estado;
    this->motivo = motivo;
    this->observaciones = observaciones;
}


// Getters
int Turno::getId() {
    return id;
}

Paciente Turno::getPaciente() {
    return paciente;
}

Medico Turno::getMedico() {
    return medico;
}

string Turno::getFecha() {
    return fecha;
}

string Turno::getHora() {
    return hora;
}

string Turno::getEstado() {
    return estado;
}

string Turno::getMotivo() {
    return motivo;
}

string Turno::getObservaciones() {
    return observaciones;
}


// Setters
void Turno::setPaciente(Paciente paciente) {
    this->paciente = paciente;
}

void Turno::setMedico(Medico medico) {
    this->medico = medico;
}

void Turno::setFecha(string fecha) {
    this->fecha = fecha;
}

void Turno::setHora(string hora) {
    this->hora = hora;
}

void Turno::setEstado(string estado) {
    this->estado = estado;
}

void Turno::setMotivo(string motivo) {
    this->motivo = motivo;
}

void Turno::setObservaciones(string observaciones) {
    this->observaciones = observaciones;
}


// Métodos propios de la clase
void Turno::cancelarTurno() {
    estado = "Cancelado";
}


void Turno::marcarAtendido() {
    estado = "Atendido";
}


void Turno::mostrarDatos() {

    cout << "----- DATOS DEL TURNO -----" << endl;

    cout << "ID turno: " << id << endl;

    cout << "Paciente: "
         << paciente.getNombre()
         << " "
         << paciente.getApellido()
         << endl;

    cout << "Medico: Dr/a. "
         << medico.getNombre()
         << " "
         << medico.getApellido()
         << endl;

    cout << "Fecha: " << fecha << endl;
    cout << "Hora: " << hora << endl;
    cout << "Estado: " << estado << endl;
    cout << "Motivo: " << motivo << endl;
    cout << "Observaciones: " << observaciones << endl;
}