# Wierzba

Studencka przestrzeń internetowa na serwerze WZiKS UJ. Repozytorium zawiera stronę Franciszka Dawida, materiały laboratoryjne, projekty oraz skrypty generujące i publikujące indeksy katalogów. Repozytorium zawiera własny kod strony i skrypty do odświeżania indeksów.

## Autor

**Franciszek „sh3kda” Dawid**  
Elektroniczne Przetwarzanie Informacji  
GitHub: https://github.com/sh3kda  
ORCID: https://orcid.org/0009-0003-3231-1807

Szczegóły autorskie i prawa są opisane w [`humans.txt`](humans.txt).

## Struktura

- `dh/` — główny, publiczny obszar strony;
- `dh/web/media/` — wspólny CSS, JavaScript i grafiki;
- `dh/projekty/` — chroniona strona portfolio;
- `scripts/reindex.sh` — generowanie indeksów i przeglądania katalogów;
- `scripts/deploy.sh` — synchronizacja ze serwerem;
- `scripts/publish.sh` — ponowne indeksowanie i publikacja zmian.

## Najczęstsze polecenia

```bash
bash scripts/reindex.sh --recursive          # odśwież indeksy
bash scripts/reindex.sh --new -- dh/web/nowy-katalog
bash scripts/deploy.sh --dry-run
bash scripts/deploy.sh --apply           # synchronizacja z GitHub: bez publish.sh
bash scripts/deploy.sh --sync-only      # alias trybu synchronizacji z GitHub
bash scripts/deploy.sh --from-github    # tryb używany przez GitHub Actions
```

`reindex.sh --recursive` odświeża wszystkie publiczne indeksy. Chronione strony, które mają znacznik `DYNAMIC_LINKS_START`, zachowują własną treść i dostają tylko wygenerowaną listę katalogów.

## Publikacja

`deploy.sh --apply` synchronizuje pliki ze serwerem i publikuje zmiany do gałęzi `main` repozytorium GitHub. Automatyczne ustawienia serwera pracują cyklicznie:

```cron
0 0 * * * /bin/bash "$HOME/public_html/scripts/publish.sh" >> "$HOME/wierzba-reindex.log" 2>&1
```

Obecny harmonogram można sprawdzić przez `crontab -l`.

## Ochrona i bezpieczeństwo

- `.noindex` blokuje generowanie indeksu dla katalogu i jego poddrzewa.
- Pliki techniczne, ukryte katalogi i dowiązania symboliczne nie są publikowane.
- `.env`, ustawienia IDE i poświadczenia nie trafiają do publicznego repozytorium.
- Podejrzane tokeny i duże pliki zatrzymują publikację.
- Zmiany pojawiające się wcześniej na GitHub zatrzymują automatyczne nadpisanie historii.
- Synchronizacja stosuje reguły z `scripts/deploy.filters`.

## Testy

```bash
node --test scripts/test-indexing.test.cjs
node --test scripts/test-publishing.test.cjs
```

`robots.txt` dotyczy sposobu indeksowania serwisu i nie zabezpiecza publicznych plików przed kopiowaniem. Każdy publiczny katalog powinien być traktowany jako dostępny dla odwiedzających.

`deploy.sh --apply`, `--sync-only` i `--from-github` synchronizują pliki z lokalnego checkoutu GitHub i wyrównują serwerowy wskaźnik Git z `origin/main`; nie wywołują `publish.sh`. W GitHub Actions bramka testów działa przed synchronizacją. Serwerowy cron pozostaje mechanizmem backupu zmian wprowadzonych bezpośrednio na serwerze:
