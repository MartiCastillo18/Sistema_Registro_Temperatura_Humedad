<?php
include 'db.php';

// Define una clave secreta 
$api_key_value = "DataCenterSensor26"; // Cambiar clave a su elección

$api_key = $_POST['api_key'] ?? null;

if ($api_key !== $api_key_value) {
    http_response_code(403); 
    die("Error: Acceso no autorizado (API Key inválida)");
}

$mac  = filter_var($_POST['mac_address'] ?? null, FILTER_SANITIZE_STRING);
$ip   = filter_var($_POST['ip'] ?? null, FILTER_VALIDATE_IP);
$name = filter_var($_POST['nombre_sensor'] ?? 'Generic_ESP32', FILTER_SANITIZE_STRING);
$loc  = filter_var($_POST['ubicacion'] ?? 'Desconocida', FILTER_SANITIZE_STRING);
$temp = filter_var($_POST['temperatura'] ?? null, FILTER_VALIDATE_FLOAT);
$hum  = filter_var($_POST['humedad'] ?? null, FILTER_VALIDATE_FLOAT);

if ($mac && $temp !== false && $hum !== false) {
    try {
        $stmt = $conn->prepare("SELECT id_device FROM devices WHERE mac_address = :mac");
        $stmt->bindParam(':mac', $mac);
        $stmt->execute();
        $device = $stmt->fetch(PDO::FETCH_ASSOC);

        if ($device) {
            $id_device = $device['id_device'];
            $update = $conn->prepare("UPDATE devices SET ip = :ip WHERE id_device = :id");
            $update->execute([':ip' => $ip, ':id' => $id_device]);
        } else {
            $reg = $conn->prepare("INSERT INTO devices (mac_address, ip, nombre_sensor, ubicacion) 
                                   VALUES (:mac, :ip, :name, :loc)");
            $reg->execute([':mac' => $mac, ':ip' => $ip, ':name' => $name, ':loc' => $loc]);
            $id_device = $conn->lastInsertId();
        }

        $insert = $conn->prepare("INSERT INTO readings (id_device, temperatura, humedad) 
                                  VALUES (:id, :temp, :hum)");
        
        if ($insert->execute([':id' => $id_device, ':temp' => $temp, ':hum' => $hum])) {
            http_response_code(201); 
            echo "OK: Registro exitoso en Nodo ID: " . $id_device;
        }

    } catch (PDOException $e) {
        http_response_code(500); // Error interno del servidor
        echo "Error en Base de Datos: " . $e->getMessage();
    }
} else {
    http_response_code(400); // Solicitud incorrecta
    echo "Error: Datos malformados o incompletos";
}
?>