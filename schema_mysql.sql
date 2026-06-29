CREATE DATABASE IF NOT EXISTS turnos_medicos
CHARACTER SET utf8mb4
COLLATE utf8mb4_general_ci;

USE turnos_medicos;

CREATE TABLE IF NOT EXISTS pacientes (
    id INT AUTO_INCREMENT PRIMARY KEY,
    nombre VARCHAR(100) NOT NULL,
    apellido VARCHAR(100) NOT NULL,
    dni VARCHAR(20) NOT NULL UNIQUE,
    telefono VARCHAR(30),
    email VARCHAR(100),
    fecha_nacimiento DATE NULL,
    obra_social VARCHAR(100)
);

CREATE TABLE IF NOT EXISTS especialidades (
    id INT AUTO_INCREMENT PRIMARY KEY,
    nombre VARCHAR(100) NOT NULL UNIQUE,
    descripcion TEXT
);

CREATE TABLE IF NOT EXISTS medicos (
    id INT AUTO_INCREMENT PRIMARY KEY,
    nombre VARCHAR(100) NOT NULL,
    apellido VARCHAR(100) NOT NULL,
    especialidad VARCHAR(100),
    matricula VARCHAR(50) NOT NULL UNIQUE,
    telefono VARCHAR(30),
    id_especialidad INT NULL,
    FOREIGN KEY (id_especialidad) REFERENCES especialidades(id)
);

CREATE TABLE IF NOT EXISTS turnos (
    id INT AUTO_INCREMENT PRIMARY KEY,
    id_paciente INT NOT NULL,
    id_medico INT NOT NULL,
    fecha DATE NOT NULL,
    hora TIME NOT NULL,
    estado VARCHAR(30) NOT NULL DEFAULT 'Pendiente',
    motivo TEXT,
    observaciones TEXT,
    FOREIGN KEY (id_paciente) REFERENCES pacientes(id),
    FOREIGN KEY (id_medico) REFERENCES medicos(id)
);

CREATE TABLE IF NOT EXISTS usuarios (
    id INT AUTO_INCREMENT PRIMARY KEY,
    nombre_usuario VARCHAR(50) NOT NULL UNIQUE,
    contrasena_hash VARCHAR(255) NOT NULL,
    rol VARCHAR(50) NOT NULL,
    ultimo_acceso DATETIME NULL
);

INSERT IGNORE INTO especialidades (nombre, descripcion) VALUES
('Clinica medica', 'Atencion general de adultos'),
('Pediatria', 'Atencion medica infantil'),
('Cardiologia', 'Diagnostico y control cardiovascular');

INSERT IGNORE INTO usuarios (nombre_usuario, contrasena_hash, rol, ultimo_acceso)
VALUES ('admin', 'admin', 'admin', NULL);
