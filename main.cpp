#include "raylib.h"

#include <string>
#include <vector>

#include "Database.h"
#include "EspecialidadDAO.h"
#include "MedicoDAO.h"
#include "PacienteDAO.h"
#include "TurnoDAO.h"

using namespace std;

enum Pantalla {
    MENU_INICIO,
    PACIENTES,
    MEDICOS,
    TURNOS,
    ESPECIALIDADES
};

struct PacienteVista {
    int id;
    string nombre;
    string apellido;
    string dni;
    string telefono;
    string obraSocial;
};

struct MedicoVista {
    int id;
    string nombre;
    string apellido;
    string matricula;
    string especialidad;
    string telefono;
};

struct EspecialidadVista {
    int id;
    string nombre;
    string descripcion;
};

struct TurnoVista {
    int id;
    string paciente;
    string medico;
    string fecha;
    string hora;
    string estado;
};

Color azul = Color{37, 99, 235, 255};
Color azulOscuro = Color{15, 23, 42, 255};
Color grisTexto = Color{71, 85, 105, 255};
Color grisBorde = Color{203, 213, 225, 255};
Color grisFondo = Color{248, 250, 252, 255};

bool boton(Rectangle rect, const char *texto, bool activo = false) {
    Vector2 mouse = GetMousePosition();
    bool encima = CheckCollisionPointRec(mouse, rect);

    Color fondo = activo ? azul : Color{241, 245, 249, 255};
    Color borde = encima ? azul : grisBorde;
    Color textoColor = activo ? RAYWHITE : Color{30, 41, 59, 255};

    DrawRectangleRounded(rect, 0.12f, 8, fondo);
    DrawRectangleRoundedLines(rect, 0.12f, 8, borde);
    DrawText(texto, (int)rect.x + 18, (int)rect.y + 13, 20, textoColor);

    return encima && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

void dibujarEncabezado(const char *titulo, const char *subtitulo) {
    DrawText(titulo, 260, 38, 30, azulOscuro);
    DrawText(subtitulo, 260, 78, 18, grisTexto);
    DrawLine(260, 116, 1130, 116, Color{226, 232, 240, 255});
}

void dibujarPanel(Rectangle rect) {
    DrawRectangleRounded(rect, 0.04f, 8, RAYWHITE);
    DrawRectangleRoundedLines(rect, 0.04f, 8, grisBorde);
}

void dibujarTarjeta(Rectangle rect, const char *titulo, const string &detalle) {
    dibujarPanel(rect);
    DrawText(titulo, (int)rect.x + 22, (int)rect.y + 20, 22, azulOscuro);
    DrawText(detalle.c_str(), (int)rect.x + 22, (int)rect.y + 58, 18, grisTexto);
}

void procesarTexto(string &valor) {
    int tecla = GetCharPressed();
    while (tecla > 0) {
        if (tecla >= 32 && tecla <= 125 && valor.length() < 40) {
            valor.push_back((char)tecla);
        }
        tecla = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !valor.empty()) {
        valor.pop_back();
    }
}

void campoTexto(Rectangle rect, const char *etiqueta, string &valor, int id, int &campoActivo) {
    Vector2 mouse = GetMousePosition();
    bool encima = CheckCollisionPointRec(mouse, rect);

    if (encima && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        campoActivo = id;
    }

    if (campoActivo == id) {
        procesarTexto(valor);
    }

    DrawText(etiqueta, (int)rect.x, (int)rect.y - 24, 17, grisTexto);
    DrawRectangleRounded(rect, 0.08f, 8, RAYWHITE);
    DrawRectangleRoundedLines(rect, 0.08f, 8, campoActivo == id ? azul : grisBorde);
    DrawText(valor.c_str(), (int)rect.x + 12, (int)rect.y + 12, 18, azulOscuro);

    if (campoActivo == id && ((int)(GetTime() * 2) % 2 == 0)) {
        int anchoTexto = MeasureText(valor.c_str(), 18);
        DrawLine((int)rect.x + 14 + anchoTexto, (int)rect.y + 11, (int)rect.x + 14 + anchoTexto, (int)rect.y + 34, azul);
    }
}

void limpiarPaciente(string &nombre, string &apellido, string &dni, string &telefono, string &obraSocial) {
    nombre = "";
    apellido = "";
    dni = "";
    telefono = "";
    obraSocial = "";
}

void limpiarMedico(string &nombre, string &apellido, string &matricula, string &especialidad, string &telefono) {
    nombre = "";
    apellido = "";
    matricula = "";
    especialidad = "";
    telefono = "";
}

void limpiarEspecialidad(string &nombre, string &descripcion) {
    nombre = "";
    descripcion = "";
}

void limpiarTurno(string &paciente, string &medico, string &fecha, string &hora, string &estado) {
    paciente = "";
    medico = "";
    fecha = "";
    hora = "";
    estado = "Pendiente";
}

void filaTabla(int y, const string &c1, const string &c2, const string &c3, const string &c4) {
    DrawText(c1.c_str(), 282, y, 16, azulOscuro);
    DrawText(c2.c_str(), 430, y, 16, azulOscuro);
    DrawText(c3.c_str(), 590, y, 16, azulOscuro);
    DrawText(c4.c_str(), 750, y, 16, azulOscuro);
    DrawLine(280, y + 28, 860, y + 28, Color{226, 232, 240, 255});
}

void cargarPacientes(PacienteDAO &dao, vector<PacienteVista> &pacientes) {
    pacientes.clear();
    vector<Paciente> registros = dao.listar();
    for (Paciente paciente : registros) {
        pacientes.push_back({
            paciente.getId(),
            paciente.getNombre(),
            paciente.getApellido(),
            paciente.getDni(),
            paciente.getTelefono(),
            paciente.getObraSocial()
        });
    }
}

void cargarMedicos(MedicoDAO &dao, vector<MedicoVista> &medicos) {
    medicos.clear();
    vector<Medico> registros = dao.listar();
    for (Medico medico : registros) {
        medicos.push_back({
            medico.getId(),
            medico.getNombre(),
            medico.getApellido(),
            medico.getMatricula(),
            medico.getEspecialidad(),
            medico.getTelefono()
        });
    }
}

void cargarEspecialidades(EspecialidadDAO &dao, vector<EspecialidadVista> &especialidades) {
    especialidades.clear();
    vector<Especialidad> registros = dao.listar();
    for (Especialidad especialidad : registros) {
        especialidades.push_back({
            especialidad.getId(),
            especialidad.getNombre(),
            especialidad.getDescripcion()
        });
    }
}

void cargarTurnos(TurnoDAO &dao, vector<TurnoVista> &turnos) {
    turnos.clear();
    vector<TurnoRegistro> registros = dao.listar();
    for (TurnoRegistro turno : registros) {
        turnos.push_back({
            turno.id,
            turno.paciente,
            turno.medico,
            turno.fecha,
            turno.hora,
            turno.estado
        });
    }
}

int buscarPacientePorDni(const vector<PacienteVista> &pacientes, const string &dni) {
    for (PacienteVista paciente : pacientes) {
        if (paciente.dni == dni) {
            return paciente.id;
        }
    }
    return 0;
}

int buscarMedicoPorMatricula(const vector<MedicoVista> &medicos, const string &matricula) {
    for (MedicoVista medico : medicos) {
        if (medico.matricula == matricula) {
            return medico.id;
        }
    }
    return 0;
}

int main() {
    InitWindow(1180, 720, "Sistema de Turnos Medicos");
    SetTargetFPS(60);

    Pantalla pantallaActual = MENU_INICIO;
    int campoActivo = 0;

    vector<PacienteVista> pacientes;
    vector<MedicoVista> medicos;
    vector<EspecialidadVista> especialidades;
    vector<TurnoVista> turnos;

    Database database;
    bool baseConectada = database.abrir("turnos_medicos");
    PacienteDAO pacienteDAO(&database);
    MedicoDAO medicoDAO(&database);
    EspecialidadDAO especialidadDAO(&database);
    TurnoDAO turnoDAO(&database);

    string pacienteNombre, pacienteApellido, pacienteDni, pacienteTelefono, pacienteObraSocial;
    string medicoNombre, medicoApellido, medicoMatricula, medicoEspecialidad, medicoTelefono;
    string especialidadNombre, especialidadDescripcion;
    string turnoPaciente, turnoMedico, turnoFecha, turnoHora, turnoEstado = "Pendiente";
    string mensaje = baseConectada ? "Base de datos conectada." : "No se pudo conectar la base.";

    if (baseConectada) {
        database.crearTablas();
        cargarPacientes(pacienteDAO, pacientes);
        cargarMedicos(medicoDAO, medicos);
        cargarEspecialidades(especialidadDAO, especialidades);
        cargarTurnos(turnoDAO, turnos);
    }

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(grisFondo);

        DrawRectangle(0, 0, 230, GetScreenHeight(), azulOscuro);
        DrawText("Turnos", 30, 34, 30, RAYWHITE);
        DrawText("Medicos", 30, 68, 24, Color{147, 197, 253, 255});
        DrawText(mensaje.c_str(), 28, 650, 15, Color{191, 219, 254, 255});

        if (boton({24, 130, 182, 48}, "Inicio", pantallaActual == MENU_INICIO)) pantallaActual = MENU_INICIO;
        if (boton({24, 192, 182, 48}, "Pacientes", pantallaActual == PACIENTES)) pantallaActual = PACIENTES;
        if (boton({24, 254, 182, 48}, "Medicos", pantallaActual == MEDICOS)) pantallaActual = MEDICOS;
        if (boton({24, 316, 182, 48}, "Turnos", pantallaActual == TURNOS)) pantallaActual = TURNOS;
        if (boton({24, 378, 182, 48}, "Especialidades", pantallaActual == ESPECIALIDADES)) pantallaActual = ESPECIALIDADES;

        if (pantallaActual == MENU_INICIO) {
            dibujarEncabezado("Panel principal", "Resumen del sistema de gestion de turnos");
            dibujarTarjeta({260, 150, 260, 120}, "Pacientes", to_string(pacientes.size()) + " registrados");
            dibujarTarjeta({550, 150, 260, 120}, "Medicos", to_string(medicos.size()) + " registrados");
            dibujarTarjeta({840, 150, 260, 120}, "Turnos", to_string(turnos.size()) + " cargados");
        } else if (pantallaActual == PACIENTES) {
            dibujarEncabezado("Pacientes", "Alta y listado de pacientes");
            dibujarPanel({260, 145, 610, 500});
            DrawText("DNI", 282, 170, 16, grisTexto);
            DrawText("Nombre", 430, 170, 16, grisTexto);
            DrawText("Telefono", 590, 170, 16, grisTexto);
            DrawText("Obra social", 750, 170, 16, grisTexto);
            for (int i = 0; i < (int)pacientes.size() && i < 12; i++) {
                filaTabla(205 + i * 34, pacientes[i].dni, pacientes[i].nombre + " " + pacientes[i].apellido, pacientes[i].telefono, pacientes[i].obraSocial);
            }

            dibujarPanel({900, 145, 230, 500});
            DrawText("Nuevo paciente", 922, 170, 22, azulOscuro);
            campoTexto({922, 230, 180, 42}, "Nombre", pacienteNombre, 1, campoActivo);
            campoTexto({922, 300, 180, 42}, "Apellido", pacienteApellido, 2, campoActivo);
            campoTexto({922, 370, 180, 42}, "DNI", pacienteDni, 3, campoActivo);
            campoTexto({922, 440, 180, 42}, "Telefono", pacienteTelefono, 4, campoActivo);
            campoTexto({922, 510, 180, 42}, "Obra social", pacienteObraSocial, 5, campoActivo);
            if (boton({922, 580, 180, 42}, "Guardar")) {
                if (baseConectada && !pacienteNombre.empty() && !pacienteApellido.empty() && !pacienteDni.empty()) {
                    Paciente paciente(0, pacienteNombre, pacienteApellido, pacienteDni, pacienteTelefono, "", "", pacienteObraSocial);
                    if (pacienteDAO.guardar(paciente)) {
                        cargarPacientes(pacienteDAO, pacientes);
                        mensaje = "Paciente guardado en la base.";
                    } else {
                        mensaje = "No se pudo guardar. Revisa DNI duplicado.";
                    }
                    limpiarPaciente(pacienteNombre, pacienteApellido, pacienteDni, pacienteTelefono, pacienteObraSocial);
                } else {
                    mensaje = "Completa nombre, apellido y DNI.";
                }
            }
        } else if (pantallaActual == MEDICOS) {
            dibujarEncabezado("Medicos", "Alta y listado de profesionales");
            dibujarPanel({260, 145, 610, 500});
            DrawText("Matricula", 282, 170, 16, grisTexto);
            DrawText("Nombre", 430, 170, 16, grisTexto);
            DrawText("Especialidad", 590, 170, 16, grisTexto);
            DrawText("Telefono", 750, 170, 16, grisTexto);
            for (int i = 0; i < (int)medicos.size() && i < 12; i++) {
                filaTabla(205 + i * 34, medicos[i].matricula, medicos[i].nombre + " " + medicos[i].apellido, medicos[i].especialidad, medicos[i].telefono);
            }

            dibujarPanel({900, 145, 230, 500});
            DrawText("Nuevo medico", 922, 170, 22, azulOscuro);
            campoTexto({922, 230, 180, 42}, "Nombre", medicoNombre, 11, campoActivo);
            campoTexto({922, 300, 180, 42}, "Apellido", medicoApellido, 12, campoActivo);
            campoTexto({922, 370, 180, 42}, "Matricula", medicoMatricula, 13, campoActivo);
            campoTexto({922, 440, 180, 42}, "Especialidad", medicoEspecialidad, 14, campoActivo);
            campoTexto({922, 510, 180, 42}, "Telefono", medicoTelefono, 15, campoActivo);
            if (boton({922, 580, 180, 42}, "Guardar")) {
                if (baseConectada && !medicoNombre.empty() && !medicoApellido.empty() && !medicoMatricula.empty()) {
                    Medico medico(0, medicoNombre, medicoApellido, medicoEspecialidad, medicoMatricula, medicoTelefono, 0);
                    if (medicoDAO.guardar(medico)) {
                        cargarMedicos(medicoDAO, medicos);
                        mensaje = "Medico guardado en la base.";
                    } else {
                        mensaje = "No se pudo guardar. Revisa matricula duplicada.";
                    }
                    limpiarMedico(medicoNombre, medicoApellido, medicoMatricula, medicoEspecialidad, medicoTelefono);
                } else {
                    mensaje = "Completa nombre, apellido y matricula.";
                }
            }
        } else if (pantallaActual == TURNOS) {
            dibujarEncabezado("Turnos", "Carga y listado de turnos");
            dibujarPanel({260, 145, 610, 500});
            DrawText("Fecha", 282, 170, 16, grisTexto);
            DrawText("Hora", 430, 170, 16, grisTexto);
            DrawText("Paciente", 590, 170, 16, grisTexto);
            DrawText("Estado", 750, 170, 16, grisTexto);
            for (int i = 0; i < (int)turnos.size() && i < 12; i++) {
                filaTabla(205 + i * 34, turnos[i].fecha, turnos[i].hora, turnos[i].paciente, turnos[i].estado);
            }

            dibujarPanel({900, 145, 230, 500});
            DrawText("Nuevo turno", 922, 170, 22, azulOscuro);
            campoTexto({922, 230, 180, 42}, "DNI paciente", turnoPaciente, 21, campoActivo);
            campoTexto({922, 300, 180, 42}, "Matricula medico", turnoMedico, 22, campoActivo);
            campoTexto({922, 370, 180, 42}, "Fecha", turnoFecha, 23, campoActivo);
            campoTexto({922, 440, 180, 42}, "Hora", turnoHora, 24, campoActivo);
            campoTexto({922, 510, 180, 42}, "Estado", turnoEstado, 25, campoActivo);
            if (boton({922, 580, 180, 42}, "Guardar")) {
                if (baseConectada && !turnoPaciente.empty() && !turnoMedico.empty() && !turnoFecha.empty() && !turnoHora.empty()) {
                    int idPaciente = buscarPacientePorDni(pacientes, turnoPaciente);
                    int idMedico = buscarMedicoPorMatricula(medicos, turnoMedico);
                    if (idPaciente > 0 && idMedico > 0 && turnoDAO.guardar(idPaciente, idMedico, turnoFecha, turnoHora, "")) {
                        cargarTurnos(turnoDAO, turnos);
                        mensaje = "Turno guardado en la base.";
                    } else {
                        mensaje = "DNI o matricula no encontrados.";
                    }
                    limpiarTurno(turnoPaciente, turnoMedico, turnoFecha, turnoHora, turnoEstado);
                } else {
                    mensaje = "Completa DNI, matricula, fecha y hora.";
                }
            }
        } else if (pantallaActual == ESPECIALIDADES) {
            dibujarEncabezado("Especialidades", "Catalogo de especialidades medicas");
            dibujarPanel({260, 145, 610, 500});
            DrawText("Nombre", 282, 170, 16, grisTexto);
            DrawText("Descripcion", 430, 170, 16, grisTexto);
            for (int i = 0; i < (int)especialidades.size() && i < 12; i++) {
                filaTabla(205 + i * 34, especialidades[i].nombre, especialidades[i].descripcion, "", "");
            }

            dibujarPanel({900, 145, 230, 500});
            DrawText("Nueva especialidad", 922, 170, 20, azulOscuro);
            campoTexto({922, 250, 180, 42}, "Nombre", especialidadNombre, 31, campoActivo);
            campoTexto({922, 330, 180, 42}, "Descripcion", especialidadDescripcion, 32, campoActivo);
            if (boton({922, 410, 180, 42}, "Guardar")) {
                if (baseConectada && !especialidadNombre.empty()) {
                    Especialidad especialidad(0, especialidadNombre, especialidadDescripcion);
                    if (especialidadDAO.guardar(especialidad)) {
                        cargarEspecialidades(especialidadDAO, especialidades);
                        mensaje = "Especialidad guardada en la base.";
                    } else {
                        mensaje = "No se pudo guardar la especialidad.";
                    }
                    limpiarEspecialidad(especialidadNombre, especialidadDescripcion);
                } else {
                    mensaje = "Completa el nombre.";
                }
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
