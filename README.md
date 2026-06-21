# SOC Log Analyzer - C++

Jednostavan C++ projekt koji analizira Linux autentikacijske logove i prepoznaje moguce brute-force pokusaje prijave.

## Opis projekta

Program cita datoteku `sample_logs/auth.log`, prepoznaje linije s neuspjesnim pokusajima prijave i broji koliko se puta ista IP adresa pojavila u sumnjivim zapisima.

Za svaku IP adresu program ispisuje:

- broj pokusaja
- severity razinu
- upozorenje za mogucu brute-force aktivnost

## Sto projekt simulira

Projekt simulira jednostavan SOC use case:

- pregled Linux autentikacijskih logova
- prepoznavanje failed login dogadaja
- grupiranje dogadaja po IP adresi
- osnovnu prioritizaciju nalaza prema severity logici

U stvarnom SOC okruzenju slicna logika moze biti dio SIEM pravila ili pocetnog alert triage procesa.

## Severity logika

- `LOW` za 1 do 4 pokusaja
- `MEDIUM` za 5 do 9 pokusaja
- `HIGH` za 10 ili vise pokusaja

Ako IP adresa ima 5 ili vise pokusaja, program ispisuje:

`Possible brute-force activity`

## Struktura projekta

```text
soc-log-analyzer-cpp/
  README.md
  src/
    main.cpp
  sample_logs/
    auth.log
  output/
    sample_report.txt
```

## Primjer izlaza

```text
SOC REPORT

IP: 185.129.62.14 | Attempts: 11 | Severity: HIGH | Possible brute-force activity
IP: 185.91.238.15 | Attempts: 9 | Severity: MEDIUM | Possible brute-force activity
IP: 203.0.113.77 | Attempts: 12 | Severity: HIGH | Possible brute-force activity
IP: 45.83.192.21 | Attempts: 9 | Severity: MEDIUM | Possible brute-force activity
IP: 62.210.113.8 | Attempts: 10 | Severity: HIGH | Possible brute-force activity
IP: 91.200.12.44 | Attempts: 9 | Severity: MEDIUM | Possible brute-force activity
```

## Koristene tehnologije

- C++
- `ifstream`
- `getline`
- `std::map`
- string parsing
- osnovna analiza logova

## Sto projekt pokazuje

- rad s datotekama u C++
- parsiranje tekstualnih logova
- brojanje dogadaja po IP adresi
- osnovnu sigurnosnu detekcijsku logiku
- razumijevanje brute-force obrasca u autentikacijskim logovima
