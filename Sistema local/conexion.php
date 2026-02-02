<?php
class Cconexion{
    function ConexionDB(){
        $host = 'localhost';
        $dbname = 'sistema_temp_hum';
        $username = 'root';
        $password = '';

        try{
            $connexion = new PDO ("mysql:host=$host;dbname=$dbname", $username, $password);
            $connexion->setAttribute(PDO::ATTR_ERRMODE, PDO::ERRMODE_EXCEPTION);
        } catch (PDOException $exp){ // exception
            echo "No se logró conectar correctamente con la base de datos: $dbname, error: " . $exp->getMessage();
            die();
        }
        return $connexion;
    }
}


if (isset($_GET['temp']) && isset($_GET['hum'])) {
    
    $temperatura = floatval($_GET['temp']);
    $humedad = floatval($_GET['hum']);

    try {
        $obj = new Cconexion();
        $conn = $obj->ConexionDB();
        
        $stmt = $conn->prepare("INSERT INTO tbl_temp (temperatura, humedad) VALUES (:temp, :hum)");
        
        $stmt->bindParam(':temp', $temperatura);
        $stmt->bindParam(':hum', $humedad);
        $stmt->execute();
        
        echo "Datos insertados correctamente"; 
    
    } catch (PDOException $e) {
        echo "Error al insertar datos: " . $e->getMessage();
    }
} else {
    echo "No se recibieron datos (temp o hum faltantes)";
}
?>