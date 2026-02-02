<?php
$host = 'localhost';
$dbname = 'temp_hum_system';
$username = 'monitor_user';
$password = '1234a_56'; // Cambiar contraseña a la q haya configurado a su usuario

try {
    $conn = new PDO("mysql:host=$host;dbname=$dbname;charset=utf8", $username, $password);
    $conn->setAttribute(PDO::ATTR_ERRMODE, PDO::ERRMODE_EXCEPTION);
} catch (PDOException $e) {
    echo "Error de conexión: " . $e->getMessage();
    die();
}
?>