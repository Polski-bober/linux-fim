🌐 **Język:** [English](README.md) | **Polski**

# Linux File Integrity Monitor (FIM) & Incident Registry

Konsolowe narzędzie napisane w języku C do monitorowania integralności kluczowych plików i katalogów w systemie Linux (File Integrity Monitoring), połączone z lokalnym rejestrem incydentów bezpieczeństwa.

## Główne funkcjonalności

* **Baza wzorcowa (`baseline.json`)** – gromadzenie i przechowywanie metadanych systemowych pobieranych przez `lstat()` (uprawnienia, właściciel `UID`, rozmiar, numer i-węzła, czas modyfikacji) oraz sum kontrolnych **SHA-256**.
* **Skanowanie i detekcja anomalii** – porównywanie aktualnego stanu dysku z zapisanym wzorcem oraz rekurencyjne przeszukiwanie katalogów (`opendir` / `readdir`). Program wykrywa:
  * modyfikację zawartości pliku (niezgodny hash SHA-256),
  * zmianę uprawnień (np. dodanie bitów `SUID`/`SGID` lub prawa zapisu dla wszystkich),
  * zmianę właściciela pliku (`UID`),
  * usunięcie monitorowanego pliku,
  * utworzenie nowych plików w pilnowanym katalogu.
* **Rejestr incydentów (`incidents.json`)** – automatyczna klasyfikacja wykrytych zdarzeń (skala ważności 1–10, status `NEW`), filtrowanie, sortowanie, zmiana statusu (`VERIFIED` / `FALSE_POSITIVE`), dodawanie notatek oraz automatyczna aktualizacja wzorca po zaakceptowaniu bezpiecznej zmiany.
* **Raportowanie i statystyki** – podgląd liczby monitorowanych zasobów i otwartych alertów oraz eksport podsumowania do pliku tekstowego `raport_fim.txt`.

## Wymagania

* System operacyjny: **Linux** (lub WSL 2)
* Kompilator: **GCC** (standard C11 lub nowszy)
* Biblioteka kryptograficzna: **OpenSSL** (`libssl-dev`) do obliczania skrótów SHA-256

Instalacja zależności w systemach opartych na Debianie/Ubuntu:

```bash
sudo apt update && sudo apt install -y build-essential libssl-dev
```

## Kompilacja i uruchomienie

```bash
# Klonowanie repozytorium
git clone https://github.com/twoj-login/linux-fim.git
cd linux-fim

# Kompilacja
gcc -Wall -Wextra -O2 src/*.c -o fim -lcrypto

# Uruchomienie aplikacji
./fim
```

## Struktura menu programu

1. **Zarządzanie bazą plików (`baseline.json`)**
   * `1.1` Dodaj plik lub katalog
   * `1.2` Pokaż monitorowane pliki (tabela + wyszukiwanie)
   * `1.3` Usuń z monitorowania
   * `1.4` Zaktualizuj bazę wzorcową
2. **Skanowanie plików**
   * `2.1` Uruchom sprawdzanie integralności
3. **Rejestr incydentów (`incidents.json`)**
   * `3.1` Przeglądaj incydenty (filtrowanie i sortowanie)
   * `3.2` Oceń incydent (zmiana statusu + notatka)
   * `3.3` Zaakceptuj zmianę jako bezpieczną (`FALSE_POSITIVE` + aktualizacja wzorca)
   * `3.4` Usuń zamknięte incydenty
4. **Statystyki i raport**
   * `4.1` Pokaż statystyki
   * `4.2` Zapisz raport do pliku (`raport_fim.txt`)
0. **Wyjście**
   * `0.1` Zapisz dane, zwolnij pamięć i zamknij program

## Struktura plików projektu

```text
.
├── src/               # Kod źródłowy w języku C (.c / .h)
├── baseline.json      # Baza wzorcowa monitorowanych plików (generowana automatycznie)
├── incidents.json     # Rejestr wykrytych incydentów (generowany automatycznie)
├── raport_fim.txt     # Wyeksportowany raport tekstowy
├── README.md          # Dokumentacja projektu (angielski)
└── README.pl.md       # Dokumentacja projektu (polski)
```