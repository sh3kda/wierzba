<!DOCTYPE html>
<html lang="pl">
<head>
    <meta charset="UTF-8">
    <title>Franciszek Dawid </title>
    <link rel="stylesheet" href="../web/media/index.css"> <!-- mam juz wgrane style kaskadowe, pozwole sobie dla ulatwienia i przejrzystosci z nich skorzystac :) -->
</head>
<body>
    <h1 text align = 'center'>Tabelki</h1>

    <br> <br>


    <h2>Franciszek Dawid, grupa I, Samochody</h2>
    <table  border="1" cellpadding="5" cellspacing="0">
    <tr>
        <th>nr_rejestracyjny</th>
        <th>marka</th>
        <th>model</th>
        <th>rok_produkcji</th>
        <th>stan_licznika</th>
    </tr>

    <?php
    include 'autoryzacja.php';

    $conn = mysqli_connect($dbhost, $dbuser, $dbpass, $dbname) 
        or die('Blad polaczenia: ' . mysqli_connect_error());
    mysqli_set_charset($conn, "utf8");

    $sql = "SELECT * FROM samochody_kolokwium ORDER BY rok_produkcji ASC";
    $result = mysqli_query($conn, $sql);
    while ($row = mysqli_fetch_array($result)) {
        echo "<tr>";
        echo "<td>" . $row['nr_rejestracyjny'] . "</td>";
        echo "<td>" . $row['marka'] . "</td>";
        echo "<td>" . $row['model'] . "</td>";
        echo "<td>" . $row['rok_produkcji'] . "</td>";
        echo "<td>" . $row['stan_licznika'] . "</td>";
        echo "</tr>";
    }

    mysqli_close($conn);
    ?>
</table>

<br><br>

<h2>Kierowcy </h2>
<table border="1" cellpadding="5" cellspacing="0">
    <tr>
        <th>ID_kierowcy</th>
        <th>Imie</th>
        <th>Nazwisko</th>
        <th>Pesel</th>
    </tr>

    <?php
    include 'autoryzacja.php';
    $conn = mysqli_connect($dbhost, $dbuser, $dbpass, $dbname) 
        or die('blad polaczenia: ' . mysqli_connect_error());
    mysqli_set_charset($conn, "utf8");
    $sql = "SELECT * FROM kierowcy_kolokwium ORDER BY nazwisko ASC";
    $result = mysqli_query($conn, $sql);

    while ($row = mysqli_fetch_array($result)) {
        echo "<tr>";
        echo "<td>" . $row['id_kierowcy'] . "</td>";
        echo "<td>" . $row['imie'] . "</td>";
        echo "<td>" . $row['nazwisko'] . "</td>";
        echo "<td>" . $row['nr_PESEL'] . "</td>";
        echo "</tr>";
    }

    mysqli_close($conn);
    ?>
    
</table> 
</body>
</html>