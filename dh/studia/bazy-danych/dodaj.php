<!DOCTYPE html>
<html lang="pl">
<head>
    <meta charset="UTF-8">
    <title>Franciszek Dawid</title>
    <link rel="stylesheet" href="/~25_dawid/dh/web/media/index.css?v=3">
</head>
<body class="dark-theme">

<?php
    $admin_password = require __DIR__ . '/.password.php';

    include 'autoryzacja.php';

    function normalize_text_field($value): string {
        return trim((string) $value);
    }

    function is_valid_person_name($value): bool {
        $value = normalize_text_field($value);
        return $value !== '' && preg_match('/^[\pL\s\-\."]+$/u', $value) === 1;
    }

    function is_valid_team_name($value): bool {
        $value = normalize_text_field($value);
        return $value !== '' && preg_match('/^[\pL\pN\s\-\.&()\']+$/u', $value) === 1;
    }

    $pol = mysqli_connect($dbhost, $dbuser, $dbpass, $dbname)
        or die('Błąd połączenia z serwerem: ' . mysqli_connect_error());

    mysqli_set_charset($pol, "utf8mb4");

    $nowy = -1;
    $imie_form = '';
    $nazwisko_form = '';
    $druzyna_form = '';
    $numer_form = '';

    $dostepne_druzyny = [];
    $res_druzyny = mysqli_query($pol, "SELECT druzyna_id, nazwa FROM druzyny ORDER BY nazwa ASC");
    if ($res_druzyny) {
        while ($w_druzyna = mysqli_fetch_assoc($res_druzyny)) {
            $dostepne_druzyny[] = $w_druzyna;
        }
    }

    if ($_SERVER['REQUEST_METHOD'] === 'POST') {
        $password_form = $_POST['password'] ?? '';
        $imie_form = normalize_text_field($_POST['imie'] ?? '');
        $nazwisko_form = normalize_text_field($_POST['nazwisko'] ?? '');
        $druzyna_form = normalize_text_field($_POST['druzyna'] ?? '');
        $numer_form = normalize_text_field($_POST['numer'] ?? '');

        $imie = $imie_form;
        $nazwisko = $nazwisko_form;
        $nazwa_druzyny = $druzyna_form;
        $numer = (int)$numer_form;

        if ($password_form !== $admin_password) {
            echo "<p>Brak uprawnień do dodawania danych.</p>";
        } elseif ($imie === '' || $nazwisko === '' || $nazwa_druzyny === '' || $numer_form === '') {
            echo "<p>Uzupełnij: imię, nazwisko, drużynę i numer na koszulce.</p>";
        } elseif (!is_valid_person_name($imie) || !is_valid_person_name($nazwisko) || !is_valid_team_name($nazwa_druzyny) || !preg_match('/^\d+$/', $numer_form)) {
            echo "<p>Nieprawidłowe dane. Imię, nazwisko i drużyna mogą zawierać tylko litery, spacje oraz podstawowe znaki interpunkcyjne.</p>";
        } else {
            $druzyna_id = null;

            $q_find = "SELECT druzyna_id FROM druzyny WHERE LOWER(nazwa) = LOWER(?) LIMIT 1";
            $stmt_find = mysqli_prepare($pol, $q_find);

            if ($stmt_find) {
                mysqli_stmt_bind_param($stmt_find, "s", $nazwa_druzyny);
                mysqli_stmt_execute($stmt_find);
                $res_find = mysqli_stmt_get_result($stmt_find);
                if ($res_find && $w_find = mysqli_fetch_assoc($res_find)) {
                    $druzyna_id = (int)$w_find['druzyna_id'];
                }
                mysqli_stmt_close($stmt_find);
            }

            if ($druzyna_id === null) {
                $q_add_team = "INSERT INTO druzyny (nazwa) VALUES (?)";
                $stmt_add_team = mysqli_prepare($pol, $q_add_team);

                if ($stmt_add_team) {
                    mysqli_stmt_bind_param($stmt_add_team, "s", $nazwa_druzyny);
                    if (mysqli_stmt_execute($stmt_add_team)) {
                        $druzyna_id = mysqli_insert_id($pol);
                        echo "<p>Dodano nową drużynę: " . htmlspecialchars($nazwa_druzyny) . ".</p>";
                    }
                    mysqli_stmt_close($stmt_add_team);
                }
            }

            if ($druzyna_id !== null) {
                $q_add_player = "INSERT INTO gracze (imie, nazwisko, druzyna_id, numer) VALUES (?, ?, ?, ?)";
                $stmt_add_player = mysqli_prepare($pol, $q_add_player);

                if ($stmt_add_player) {
                    mysqli_stmt_bind_param($stmt_add_player, "ssii", $imie, $nazwisko, $druzyna_id, $numer);

                    if (mysqli_stmt_execute($stmt_add_player)) {
                        echo "<p>Gracz został dodany pomyślnie.</p>";
                        $nowy = mysqli_insert_id($pol);

                        $imie_form = '';
                        $nazwisko_form = '';
                        $druzyna_form = '';
                        $numer_form = '';
                    } else {
                        echo "<p>Błąd podczas dodawania gracza: " . htmlspecialchars(mysqli_stmt_error($stmt_add_player)) . "</p>";
                    }

                    mysqli_stmt_close($stmt_add_player);
                } else {
                    echo "<p>Błąd przygotowania zapytania dodawania gracza.</p>";
                }
            } else {
                echo "<p>Nie udało się znaleźć ani utworzyć drużyny.</p>";
            }

            $dostepne_druzyny = [];
            $res_druzyny = mysqli_query($pol, "SELECT druzyna_id, nazwa FROM druzyny ORDER BY nazwa ASC");
            if ($res_druzyny) {
                while ($w_druzyna = mysqli_fetch_assoc($res_druzyny)) {
                    $dostepne_druzyny[] = $w_druzyna;
                }
            }
        }
    }

?>

<h2>Dodaj gracza</h2>
<form action="dodaj.php" method="POST">
    <div class="form-row">
        <div class="form-field">
            <label for="imie">Imię:</label>
            <input type="text" id="imie" name="imie" value="<?= htmlspecialchars($imie_form) ?>" required>
        </div>

        <div class="form-field">
            <label for="nazwisko">Nazwisko:</label>
            <input type="text" id="nazwisko" name="nazwisko" value="<?= htmlspecialchars($nazwisko_form) ?>" required>
        </div>

        <div class="form-field">
            <label for="druzyna">Drużyna:</label>
            <input type="text" id="druzyna" name="druzyna" list="lista-druzyn" value="<?= htmlspecialchars($druzyna_form) ?>" required>
            <datalist id="lista-druzyn">
                <?php foreach ($dostepne_druzyny as $team): ?>
                    <option value="<?= htmlspecialchars($team['nazwa']) ?>">ID: <?= htmlspecialchars($team['druzyna_id']) ?></option>
                <?php endforeach; ?>
            </datalist>
        </div>

        <div class="form-field">
            <label for="numer">Numer na koszulce:</label>
            <input type="number" id="numer" name="numer" min="0" value="<?= htmlspecialchars($numer_form) ?>" required autocomplete="off" inputmode="numeric">
        </div>
    </div>

    <div class="form-row form-row-actions">
        <div class="form-field">
            <label for="password">Hasło autoryzacyjne:</label>
            <input type="password" id="password" name="password" required autocomplete="new-password">
        </div>

        <div class="form-submit-wrap">
            <input type="submit" value="Dodaj">
        </div>
    </div>
</form>
<br>

<?php

    $zap = "SELECT g.gracz_id, g.imie, g.nazwisko, g.numer, d.nazwa AS nazwa_druzyny
            FROM gracze g
            LEFT JOIN druzyny d ON g.druzyna_id = d.druzyna_id
            ORDER BY g.nazwisko ASC, g.imie ASC, g.gracz_id ASC";
    $wynik = mysqli_query($pol, $zap);

    echo "<h3>Lista graczy:</h3>";
    echo "<table>";
    echo "<tr>
            <th>Nazwisko</th>
            <th>Imię</th>
            <th>Drużyna</th>
            <th>Numer na koszulce</th>
          </tr>";

    while ($wiersz = mysqli_fetch_assoc($wynik)) {
        $klasa = ($wiersz['gracz_id'] == $nowy) ? " class='wyrozniona'" : "";

        echo "<tr$klasa>";
        echo "<td>" . htmlspecialchars($wiersz['nazwisko']) . "</td>";
        echo "<td>" . htmlspecialchars($wiersz['imie']) . "</td>";
        echo "<td>" . htmlspecialchars($wiersz['nazwa_druzyny'] ?? 'Brak przypisania') . "</td>";
        echo "<td>" . htmlspecialchars($wiersz['numer'] ?? 'Brak') . "</td>";
        echo "</tr>";
    }

    echo "</table>";
    mysqli_close($pol);
?>
</body>
</html>