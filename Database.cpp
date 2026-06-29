#include "Database.h"

#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <sql.h>
#include <sqlext.h>

#include <fstream>
#include <sstream>

Database::Database() {
    entorno = SQL_NULL_HENV;
    conexion = SQL_NULL_HDBC;
    conectado = false;
}

Database::~Database() {
    cerrar();
}

bool Database::abrir(const std::string &baseDatos) {
    SQLRETURN ret;

    ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &entorno);
    if (!SQL_SUCCEEDED(ret)) {
        return false;
    }

    SQLSetEnvAttr(entorno, SQL_ATTR_ODBC_VERSION, (void *)SQL_OV_ODBC3, 0);

    ret = SQLAllocHandle(SQL_HANDLE_DBC, entorno, &conexion);
    if (!SQL_SUCCEEDED(ret)) {
        return false;
    }

    std::string cadena =
        "DRIVER={MySQL ODBC 9.7 Unicode Driver};"
        "SERVER=127.0.0.1;"
        "PORT=3306;"
        "DATABASE=" + baseDatos + ";"
        "USER=root;"
        "PASSWORD=;"
        "OPTION=3;";

    SQLCHAR salida[1024];
    SQLSMALLINT largoSalida;

    ret = SQLDriverConnect(
        conexion,
        nullptr,
        (SQLCHAR *)cadena.c_str(),
        SQL_NTS,
        salida,
        sizeof(salida),
        &largoSalida,
        SQL_DRIVER_NOPROMPT
    );

    conectado = SQL_SUCCEEDED(ret);

    if (!conectado) {
        std::ofstream log("mysql_debug.log", std::ios::app);
        log << "ODBC ERROR: " << obtenerError(SQL_HANDLE_DBC, conexion) << "\n";
    }

    return conectado;
}

void Database::cerrar() {
    if (conexion != SQL_NULL_HDBC) {
        if (conectado) {
            SQLDisconnect(conexion);
        }
        SQLFreeHandle(SQL_HANDLE_DBC, conexion);
        conexion = SQL_NULL_HDBC;
    }

    if (entorno != SQL_NULL_HENV) {
        SQLFreeHandle(SQL_HANDLE_ENV, entorno);
        entorno = SQL_NULL_HENV;
    }

    conectado = false;
}

bool Database::crearTablas() {
    return ejecutar(
        "CREATE TABLE IF NOT EXISTS pacientes ("
        "id INT AUTO_INCREMENT PRIMARY KEY,"
        "nombre VARCHAR(100) NOT NULL,"
        "apellido VARCHAR(100) NOT NULL,"
        "dni VARCHAR(20) NOT NULL UNIQUE,"
        "telefono VARCHAR(30),"
        "email VARCHAR(100),"
        "fecha_nacimiento DATE NULL,"
        "obra_social VARCHAR(100)"
        ");"
    ) && ejecutar(
        "CREATE TABLE IF NOT EXISTS especialidades ("
        "id INT AUTO_INCREMENT PRIMARY KEY,"
        "nombre VARCHAR(100) NOT NULL UNIQUE,"
        "descripcion TEXT"
        ");"
    ) && ejecutar(
        "CREATE TABLE IF NOT EXISTS medicos ("
        "id INT AUTO_INCREMENT PRIMARY KEY,"
        "nombre VARCHAR(100) NOT NULL,"
        "apellido VARCHAR(100) NOT NULL,"
        "especialidad VARCHAR(100),"
        "matricula VARCHAR(50) NOT NULL UNIQUE,"
        "telefono VARCHAR(30),"
        "id_especialidad INT NULL,"
        "FOREIGN KEY (id_especialidad) REFERENCES especialidades(id)"
        ");"
    ) && ejecutar(
        "CREATE TABLE IF NOT EXISTS turnos ("
        "id INT AUTO_INCREMENT PRIMARY KEY,"
        "id_paciente INT NOT NULL,"
        "id_medico INT NOT NULL,"
        "fecha DATE NOT NULL,"
        "hora TIME NOT NULL,"
        "estado VARCHAR(30) NOT NULL DEFAULT 'Pendiente',"
        "motivo TEXT,"
        "observaciones TEXT,"
        "FOREIGN KEY (id_paciente) REFERENCES pacientes(id),"
        "FOREIGN KEY (id_medico) REFERENCES medicos(id)"
        ");"
    ) && ejecutar(
        "CREATE TABLE IF NOT EXISTS usuarios ("
        "id INT AUTO_INCREMENT PRIMARY KEY,"
        "nombre_usuario VARCHAR(50) NOT NULL UNIQUE,"
        "contrasena_hash VARCHAR(255) NOT NULL,"
        "rol VARCHAR(50) NOT NULL,"
        "ultimo_acceso DATETIME NULL"
        ");"
    ) && ejecutar(
        "INSERT IGNORE INTO especialidades (nombre, descripcion) VALUES "
        "('Clinica medica', 'Atencion general de adultos'),"
        "('Pediatria', 'Atencion medica infantil'),"
        "('Cardiologia', 'Diagnostico y control cardiovascular');"
    ) && ejecutar(
        "INSERT IGNORE INTO usuarios (nombre_usuario, contrasena_hash, rol, ultimo_acceso) "
        "VALUES ('admin', 'admin', 'admin', NULL);"
    );
}

bool Database::ejecutar(const std::string &sql) {
    SQLHSTMT stmt;
    SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_STMT, conexion, &stmt);
    if (!SQL_SUCCEEDED(ret)) {
        return false;
    }

    ret = SQLExecDirect(stmt, (SQLCHAR *)sql.c_str(), SQL_NTS);
    bool ok = SQL_SUCCEEDED(ret);

    if (!ok) {
        std::ofstream log("mysql_debug.log", std::ios::app);
        log << "SQL ERROR: " << sql << "\n";
        log << obtenerError(SQL_HANDLE_STMT, stmt) << "\n";
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return ok;
}

std::vector<std::vector<std::string>> Database::consultar(const std::string &sql) {
    std::vector<std::vector<std::string>> filas;

    SQLHSTMT stmt;
    SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_STMT, conexion, &stmt);
    if (!SQL_SUCCEEDED(ret)) {
        return filas;
    }

    ret = SQLExecDirect(stmt, (SQLCHAR *)sql.c_str(), SQL_NTS);
    if (!SQL_SUCCEEDED(ret)) {
        std::ofstream log("mysql_debug.log", std::ios::app);
        log << "SQL SELECT ERROR: " << sql << "\n";
        log << obtenerError(SQL_HANDLE_STMT, stmt) << "\n";
        SQLFreeHandle(SQL_HANDLE_STMT, stmt);
        return filas;
    }

    SQLSMALLINT columnas = 0;
    SQLNumResultCols(stmt, &columnas);

    while (SQLFetch(stmt) == SQL_SUCCESS) {
        std::vector<std::string> fila;
        for (SQLUSMALLINT i = 1; i <= columnas; i++) {
            char buffer[512];
            SQLLEN indicador = 0;
            ret = SQLGetData(stmt, i, SQL_C_CHAR, buffer, sizeof(buffer), &indicador);
            if (SQL_SUCCEEDED(ret) && indicador != SQL_NULL_DATA) {
                fila.push_back(buffer);
            } else {
                fila.push_back("");
            }
        }
        filas.push_back(fila);
    }

    SQLFreeHandle(SQL_HANDLE_STMT, stmt);
    return filas;
}

std::string Database::textoSql(const std::string &valor) {
    return "'" + escapar(valor) + "'";
}

std::string Database::escapar(const std::string &valor) {
    std::string salida;
    for (char c : valor) {
        if (c == '\'') {
            salida += "''";
        } else if (c == '\\') {
            salida += "\\\\";
        } else {
            salida += c;
        }
    }
    return salida;
}

std::string Database::obtenerError(short tipoHandle, void *handle) {
    SQLCHAR estado[6];
    SQLCHAR mensaje[512];
    SQLINTEGER codigo;
    SQLSMALLINT largo;
    std::stringstream errores;

    SQLSMALLINT i = 1;
    while (SQLGetDiagRec(tipoHandle, handle, i, estado, &codigo, mensaje, sizeof(mensaje), &largo) == SQL_SUCCESS) {
        errores << "[" << (const char *)estado << "] " << codigo << " " << (const char *)mensaje << " ";
        i++;
    }

    return errores.str();
}
