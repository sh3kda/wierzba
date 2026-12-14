<!DOCTYPE html>
<html lang="pl">
<head>
    <meta charset="UTF-8">
    <title>Franciszek Dawid</title>
    <link rel="stylesheet" href="/~25_dawid/dh/web/media/index.css?v=3">
    <style>
        .search-row {
            display: flex;
            flex-wrap: wrap;
            gap: 10px;
            align-items: end;
            margin-bottom: 14px;
        }

        .search-field {
            display: flex;
            flex-direction: column;
            min-width: 180px;
        }
    </style>
</head>
<body class="dark-theme">

<h2>Wyszukaj gracza</h2>
<form method="POST" action="wyszukaj.php">
    <div class="search-row">
        <div class="search-field">
            <label for="imie">Imię:</label>
            <input type="text" id="imie" name="imie" value="<?= htmlspecialchars($_POST['imie'] ?? '') ?>">
        </div>

        <div class="search-field">
            <label for="nazwisko">Nazwisko:</label>
            <input type="text" id="nazwisko" name="nazwisko" value="<?= htmlspecialchars($_POST['nazwisko'] ?? '') ?>">
        </div>

        <div class="search-field">
            <label for="druzyna">Drużyna:</label>
            <input type="text" id="druzyna" name="druzyna" value="<?= htmlspecialchars($_POST['druzyna'] ?? '') ?>">
        </div>

        <div>
            <input type="submit" name="wyszukaj" value="Szukaj">
        </div>
    </div>
</form>
<br>

<?php
if (isset($_POST['wyszukaj'])) {
    
    include 'autoryzacja.php';
    $conn = mysqli_connect($dbhost, $dbuser, $dbpass, $dbname) 
        or die('Błąd połączenia z serwerem: ' . mysqli_connect_error());
    
    mysqli_set_charset($conn, "utf8");

    $imie = trim($_POST['imie'] ?? '');
    $nazwisko = trim($_POST['nazwisko'] ?? '');
    $druzyna = trim($_POST['druzyna'] ?? '');

    // Wybierz poprawną kolumnę FK i kolumny parametrów nawet przy różnych nazwach pól w bazie.
    $kolumny_param = [];
    $res_kolumny = mysqli_query($conn, "SHOW COLUMNS FROM parametry_gracza");
    if ($res_kolumny) {
        while ($col = mysqli_fetch_assoc($res_kolumny)) {
            $kolumny_param[] = $col['Field'];
        }
    }

    $fk_param = null;

    $q_fk = "SELECT COLUMN_NAME
             FROM information_schema.KEY_COLUMN_USAGE
             WHERE TABLE_SCHEMA = ?
               AND TABLE_NAME = 'parametry_gracza'
               AND REFERENCED_TABLE_NAME = 'gracze'
             LIMIT 1";

    $stmt_fk = mysqli_prepare($conn, $q_fk);
    if ($stmt_fk) {
        mysqli_stmt_bind_param($stmt_fk, "s", $dbname);
        mysqli_stmt_execute($stmt_fk);
        $res_fk = mysqli_stmt_get_result($stmt_fk);
        if ($res_fk && $row_fk = mysqli_fetch_assoc($res_fk)) {
            $fk_param = $row_fk['COLUMN_NAME'];
        }
        mysqli_stmt_close($stmt_fk);
    }

    if ($fk_param === null) {
        $kandydaci_fk = ['gracz_id', 'id_gracza', 'gracze_id', 'zawodnik_id'];
        foreach ($kandydaci_fk as $kandydat) {
            if (in_array($kandydat, $kolumny_param, true)) {
                $fk_param = $kandydat;
                break;
            }
        }
    }

    $kolumna_wzrost = null;
    $kolumna_waga = null;

    foreach ($kolumny_param as $nazwa_kolumny) {
        if ($kolumna_wzrost === null && (strcasecmp($nazwa_kolumny, 'wzrost') === 0 || stripos($nazwa_kolumny, 'wzrost') !== false)) {
            $kolumna_wzrost = $nazwa_kolumny;
        }
        if ($kolumna_waga === null && (strcasecmp($nazwa_kolumny, 'waga') === 0 || stripos($nazwa_kolumny, 'waga') !== false)) {
            $kolumna_waga = $nazwa_kolumny;
        }
    }

    $join_param = "";
    $select_param = "NULL AS wzrost, NULL AS waga";
    if ($fk_param !== null) {
        $fk_safe = preg_replace('/[^a-zA-Z0-9_]/', '', $fk_param);
        $join_param = "LEFT JOIN parametry_gracza p ON g.gracz_id = p.`$fk_safe`";

        $select_wzrost = "NULL AS wzrost";
        $select_waga = "NULL AS waga";

        if ($kolumna_wzrost !== null) {
            $wzrost_safe = preg_replace('/[^a-zA-Z0-9_]/', '', $kolumna_wzrost);
            $select_wzrost = "p.`$wzrost_safe` AS wzrost";
        }

        if ($kolumna_waga !== null) {
            $waga_safe = preg_replace('/[^a-zA-Z0-9_]/', '', $kolumna_waga);
            $select_waga = "p.`$waga_safe` AS waga";
        }

        $select_param = "$select_wzrost, $select_waga";
    }

    $q_gracz = "SELECT g.gracz_id, g.imie, g.nazwisko, g.numer, d.nazwa AS nazwa_druzyny, $select_param
                FROM gracze g
                LEFT JOIN druzyny d ON g.druzyna_id = d.druzyna_id
                $join_param";

    $warunki = [];
    $parametry = [];
    $typy = "";

    if ($imie !== '') {
        $warunki[] = "g.imie LIKE ?";
        $parametry[] = "%$imie%";
        $typy .= "s";
    }

    if ($nazwisko !== '') {
        $warunki[] = "g.nazwisko LIKE ?";
        $parametry[] = "%$nazwisko%";
        $typy .= "s";
    }

    if ($druzyna !== '') {
        $warunki[] = "d.nazwa LIKE ?";
        $parametry[] = "%$druzyna%";
        $typy .= "s";
    }

    if (!empty($warunki)) {
        $q_gracz .= " WHERE " . implode(" AND ", $warunki);
    }

    $q_gracz .= " ORDER BY g.nazwisko ASC, g.imie ASC, g.gracz_id ASC";

    $stmt = mysqli_prepare($conn, $q_gracz);

    if ($stmt && !empty($parametry)) {
        mysqli_stmt_bind_param($stmt, $typy, ...$parametry);
    }

    if ($stmt) {
        mysqli_stmt_execute($stmt);
        $res_gracz = mysqli_stmt_get_result($stmt);
    } else {
        $res_gracz = false;
    }

    if ($res_gracz && mysqli_num_rows($res_gracz) > 0) {
        echo "<h3>Wyniki wyszukiwania:</h3>";
        echo "<table>";
        echo "<tr>
                <th>Nazwisko</th>
                <th>Imię</th>
                <th>Drużyna</th>
                <th>Numer na koszulce</th>
                <th>Wzrost [cm]</th>
                <th>Waga [kg]</th>
              </tr>";

        while ($row_gracz = mysqli_fetch_assoc($res_gracz)) {
            echo "<tr>";
            echo "<td>" . htmlspecialchars($row_gracz['nazwisko']) . "</td>";
            echo "<td>" . htmlspecialchars($row_gracz['imie']) . "</td>";
            echo "<td>" . htmlspecialchars($row_gracz['nazwa_druzyny'] ?? 'Brak przypisania') . "</td>";
            echo "<td>" . htmlspecialchars($row_gracz['numer'] ?? 'Brak') . "</td>";
            echo "<td>" . htmlspecialchars($row_gracz['wzrost'] ?? 'Brak danych') . "</td>";
            echo "<td>" . htmlspecialchars($row_gracz['waga'] ?? 'Brak danych') . "</td>";
            echo "</tr>";
        }

        echo "</table>";
    } else {
        echo "<p>Brak wyników dla podanych kryteriów wyszukiwania.</p>";
    }

    if ($stmt) {
        mysqli_stmt_close($stmt);
    }

    mysqli_close($conn);
}
?>

</body>
</html>