<!DOCTYPE html>
<html lang="pl">
<head>
    <meta charset="UTF-8">
    <title>Franciszek Dawid</title>
    <link rel="stylesheet" href="../web/media/index.css"> <!-- mam juz wgrane style kaskadowe, pozwole sobie dla ulatwienia i przejrzystosci z nich skorzystac :) -->
    
</head>
<body>

    <h1>Franciszek Dawid, grupa I, Dodaj samochód</h1>
    <form action="dodaj_samochod.php" method="post">
        <label for="nr_rejestracyjny">Rejestracja:</label><br>
        <input type="text" id="nr_rejestracyjny" name="nr_rejestracyjny" maxlength="30" required><br><br>

        <label for="marka">marka:</label><br>
        <input type="text" id="marka" name="marka" maxlength="30" required><br><br>

        <label for="model">model:</label><br>
        <input type="text" id="model" name="model" maxlength="40" required><br><br>

        <label for="rok_produkcji">rok produkcji:</label><br>
        <input type="text" id="rok_produkcji" name="rok_produkcji" maxlength="4" required><br><br>

        <label for="stan_licznika">stan licznika:</label><br>
        <input type="text" id="stan_licznika" name="stan_licznika" maxlength="9" required><br><br>

        <input type="submit" name="dodaj" value="Dodaj samochód">
    </form>

    <?php
    include 'autoryzacja.php';

    $conn = mysqli_connect($dbhost, $dbuser, $dbpass, $dbname);
    if (!$conn) {
        die("Błąd połączenia: " . mysqli_connect_error());
    }
    mysqli_set_charset($conn, "utf8");

    if (isset($_POST['dodaj'])) {
        $nr_rejestracyjny = mysqli_real_escape_string($conn, $_POST['nr_rejestracyjny']);
        $marka = mysqli_real_escape_string($conn, $_POST['marka']);
        $model = mysqli_real_escape_string($conn, $_POST['model']);
        $rok_produkcji = mysqli_real_escape_string($conn, $_POST['rok_produkcji']);
        $stan_licznika = mysqli_real_escape_string($conn, $_POST['stan_licznika']);

        $sql_insert = "INSERT INTO samochody_kolokwium (nr_rejestracyjny, marka, model, rok_produkcji, stan_licznika) VALUES ('$nr_rejestracyjny', '$marka', '$model', '$rok_produkcji', '$stan_licznika')";
        if (mysqli_query($conn, $sql_insert)) {
            echo "Samochód został‚ dodany pomyślnie.";
        } else {
            echo "blad dodawania: " . mysqli_error($conn);
        }
    }

    echo "<h2>Aktualna lista samochdów</h2>";
    $sql_select = "SELECT * FROM samochody_kolokwium";
    $wynik = mysqli_query($conn, $sql_select);

    echo "<table border='1'>";
    echo "<tr><th>nr_rejestracyjny</th><th>marka</th><th>model</th><th>rok_produkcji</th><th>stan_licznika</th></tr>";
    while ($w = mysqli_fetch_assoc($wynik)) {
        echo "<tr>";
        echo "<td>" . htmlspecialchars($w['nr_rejestracyjny']) . "</td>";
        echo "<td>" . htmlspecialchars($w['marka']) . "</td>";
        echo "<td>" . htmlspecialchars($w['model']) . "</td>";
        echo "<td>" . htmlspecialchars($w['rok_produkcji']) . "</td>";
        echo "<td>" . htmlspecialchars($w['stan_licznika']) . "</td>";
        echo "</tr>";
    }
    echo "</table>";

    mysqli_close($conn);
    ?>
</body>
</html>
