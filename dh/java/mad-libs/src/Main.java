import java.util.Scanner;

public class Main {

    public static void main(String[] args) {

        String intruz;
        String cechaIntruza;
        String przedmioty;
        String akcja;
        String rzeczownikNarzednik;
        String stanEmocjonalny;
        String miejsceDopelniacz;
        String okrzyk;


        System.out.println("Mad Libs: Awantura w doliczonym czasie gry\n");

        Scanner scanner = new Scanner(System.in);

        System.out.print("Kto wparował na boisko (r. męski): ");
        intruz = scanner.nextLine();

        System.out.print("Jaki był (przymiotnik): ");
        cechaIntruza = scanner.nextLine();

        System.out.print("Co trzymał w rękach: ");
        przedmioty = scanner.nextLine();

        System.out.print("Co tam nagle zaczął robić (czasownik przeszły): ");
        akcja = scanner.nextLine();

        System.out.print("Czym go obezwładnić (Narzędnik): ");
        rzeczownikNarzednik = scanner.nextLine();

        System.out.print("W jakim stanie był komentator: ");
        stanEmocjonalny = scanner.nextLine();

        System.out.print("Gdzie go zawleczono (Dopełniacz): ");
        miejsceDopelniacz = scanner.nextLine();

        System.out.print("Co ryknęły trybuny (hasło/okrzyk): ");
        okrzyk = scanner.nextLine();

        System.out.println("\n------------------------------------------------");
        System.out.println("Trwała 94. minuta derbów. Nagle na murawę wparował " + intruz +
                ", który był wyjątkowo " + cechaIntruza + ".");
        System.out.println("Zamiast piłki trzymał w rękach " + przedmioty +
                " i na oczach całego stadionu po prostu zaczal " + akcja + ".");
        System.out.println("Ochroniarz próbował go powstrzymać " + rzeczownikNarzednik + ", rzucając się w desperacki wślizg.");
        System.out.println("Dariusz Szpakowski krzyczał do mikrofonu: „Drodzy państwo, byłem w życiu " +
                stanEmocjonalny + ", ale czegoś takiego jeszcze nie komentowałem!”.");
        System.out.println("Ostatecznie delikwent został sprowadzony do parteru i zawleczony do " +
                miejsceDopelniacz + ", a cały stadion ryknął: „" + okrzyk + "!”");
        System.out.println("------------------------------------------------");

        scanner.close();
    }
}