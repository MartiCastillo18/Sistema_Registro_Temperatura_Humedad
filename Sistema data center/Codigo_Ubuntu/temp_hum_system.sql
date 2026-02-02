CREATE DATABASE temp_hum_system;
USE temp_hum_system;

CREATE TABLE devices (
    id_device INT AUTO_INCREMENT PRIMARY KEY,
    mac_address VARCHAR(17) UNIQUE NOT NULL,
    ip VARCHAR(15),
    nombre_sensor VARCHAR(50),
    ubicacion VARCHAR(100),
    fecha_registro TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

DESCRIBE devices;

CREATE TABLE readings (
    id_lectura INT AUTO_INCREMENT PRIMARY KEY,
    id_device INT,
    temperatura FLOAT(5,2),
    humedad FLOAT (5,2),
    fecha_hora TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT fk_device_reading FOREIGN KEY (id_device) REFERENCES devices(id_device) ON DELETE CASCADE
);

DESCRIBE readings;

CREATE USER 'monitor_user'@'localhost' IDENTIFIED BY 'tu_password_seguro';
GRANT INSERT, SELECT, UPDATE ON temp_hum_system.* TO 'monitor_user'@'localhost';
FLUSH PRIVILEGES;

SELECT User, Host FROM mysql.user;