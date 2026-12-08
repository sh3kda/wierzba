CREATE TABLE samochody_kolokwium (
    nr_rejestracyjny VARCHAR(10) PRIMARY KEY,
    marka VARCHAR(30),
    model VARCHAR(40),
    rok_produkcji INT,
    stan_licznika INT
);

CREATE TABLE kierowcy_kolokwium (
    id_kierowcy INT AUTO_INCREMENT PRIMARY KEY,
    imie VARCHAR(30),
    nazwisko VARCHAR(30),
    nr_PESEL VARCHAR(20)
);

INSERT INTO samochody_kolokwium (nr_rejestracyjny, marka, model,rok_produkcji,stan_licznika) VALUES
('OKL24222', 'Toyota', 'Yaris', 2015, 300000),
('KRK15333', 'BMW', 'M5', 2012, 200000),
('GDA00000', 'Nissan', 'X-Trail', 203, 150000);

INSERT INTO kierowcy_kolokwium (imie, nazwisko, nr_PESEL) VALUES
('Franciszek', 'Dawid', 12345678901),
('Alojzy','Szpak', 11122233344),
('Jan', 'Pomidor', 10987654321);

