<html>
    <head>
        <title>Franciszek Dawid</title>
        <meta charset="UTF-8">
         <link rel="stylesheet" href="../web/media/index.css"> <!-- mam juz wgrane style kaskadowe, pozwole sobie dla ulatwienia i przejrzystosci z nich skorzystac :) -->
    </head>
    <body>
        <h1> Franciszek Dawid, grupa I Dodaj kierowce </h1>
        <?php
            include 'autoryzacja.php';
            $pol = mysqli_connect($dbhost, $dbuser, $dbpass, $dbname);
            if(isset($_POST['zapisz'])){
                $id = (int)$_POST['id_kierowcy'];
                $imie = $_POST['imie'];
                $nazwisko = $_POST['nazwisko'];
                $rok = (int)$_POST['nr_PESEL'];
                mysqli_query($pol, "UPDATE kierowcy_kolokwium SET id_kierowcy='$id_kierowcy', imie='$imie', nazwisko=$'nazwisko' WHERE id_kierowcy=$id");
            }
            if(isset($_GET['edytuj_id'])){
                $edytuj_id = (int)$_GET['edytuj_id'];
                $wynik1 = mysqli_query($pol, "SELECT * FROM kierowcy_kolokwium WHERE id_kierowcy=$edytuj_id");
                if($dane = mysqli_fetch_assoc($wynik1)){
                echo "<h2>Edycja danych kierowcy (ID: ".$dane['id_kierowcy'].")</h2>;
                <form action=".'edytuj_kierowce.php'." method='post'>
                    <input type='hidden' name='id_kierowcy' value= ".$dane['id_kierowcy'].">
                    Imie: <input type='text' name='imie' value= ".$dane['imie']." required><br>
                    Nazwisko: <input type='text' name='nazwisko' value= ".$dane['nazwisko']." required><br>
                    PESEL: <input type='number' name='nr_PESEL' value= ".$dane['nr_PESEL']." required><br>
                    <input type='submit' name='zapisz' value='Zapisz zmiany'>
                </form>
                <hr>";
                }
            }
            echo "<h2>Spis kierowców</h2>
            <table border='1'>
            <tr>
                <th>ID</th>
                <th>Imie</th>
                <th>Nazwisko</th>
                <th>Pesel</th>
                <th>Akcja</th>
            </tr>";
            $wynik2 = mysqli_query($pol, "SELECT * FROM kierowcy_kolokwium");
            while($wiersz = mysqli_fetch_assoc($wynik2)){
                echo "<tr>
                <td>".$wiersz['id_kierowcy']."</td>
                <td>".$wiersz['imie']."</td>
                <td>".$wiersz['nazwisko']."</td>
                <td>".$wiersz['nr_PESEL']."</td>
                <td><a href='edytuj_kierowce.php?edytuj_id=".$wiersz['id_kierowcy']."'>Edytuj</a></td>
                </tr>";
            }
            mysqli_close($pol);
        ?>
        </table>
    </body>
</html>