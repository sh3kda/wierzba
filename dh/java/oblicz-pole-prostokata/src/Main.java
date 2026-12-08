import java.util.Scanner;

public class Main {

    public static void main(String[] args) {

                /*
                        Będziemy liczyli pole prostokąta
                        lecimy dur
                 */

        double wysokosc = 0;
        double szerokosc = 0;
        double pole = 0;

        Scanner scanner = new Scanner(System.in);


        System.out.println("Siema wariacik, będziemy liczyć pole twojej figury, prostokąta w sensie.");

        System.out.print("Podaj pierwszy bok (cm): ");
        wysokosc = scanner.nextDouble();

        while (wysokosc <= 0){
            System.out.println("Bok nie może być zerem lub mniejszy, podaj poprawny bok (cm): ");
            wysokosc = scanner.nextDouble();
        }

        System.out.print("Podaj drugi bok (cm): ");
        szerokosc = scanner.nextDouble();

        while (szerokosc <= 0){
            System.out.print("Bok nie może być zerem lub mniejszy, podaj poprawny bok (cm): ");
            szerokosc = scanner.nextDouble();
        }

        pole = wysokosc * szerokosc;
                        /*
                        pojawil sie problem u mnie z tym, ze zapominam, ze jak juz mam zadeklarowana zmienna i
                        chce ja nadpisac, musze to robic bez deklarowania typu juz, bo mi wywali blad
                        musze zmienic myslenie z rodzinki c
                        */

        System.out.print("Pole twojego prostokąta wynosi: " + pole + " cm².");


        scanner.close();

        // przypominajka: ZAMYKAC SCANNERA

    }

    // smiesznie w ogole bez returna zadnego
}
