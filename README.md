# Studentų galutinių balų programa

C++ programa, kuri nuskaito studentų duomenis, apskaičiuoja galutinius balus (`0.4 * namų darbai + 0.6 * egzaminas`, pagal vidurkį ir medianą), suskirsto studentus į dvi grupes ir įrašo jas į failus.

**Turinys:** [Įdiegimas](#įdiegimas) · [Naudojimas](#naudojimas) · [Releasai](#releasai) · [Unit testai](#unit-testai) · [Dokumentacija](#dokumentacija)

## Įdiegimas

Reikia `g++` (C++17) ir `make`. Testams ir dokumentacijai papildomai reikia `doctest` ir `doxygen` (macOS):

```zsh
xcode-select --install
brew install doctest doxygen
```

```zsh
git clone https://github.com/sizifoMIFas/github-stuff-uni-2.git
cd github-stuff-uni-2
make
```

| Komanda | Ką daro |
|---|---|
| `make` | sukompiliuoja `main_list` ir `main_vector` |
| `make test` | sukompiliuoja ir paleidžia unit testus (`list` ir `vector`) |
| `make docs` | iš naujo sugeneruoja `doxygen/` katalogą |
| `make clean` | ištrina vykdomuosius ir `nerdai_*`, `nelaimingi_*` failus |

Jei `doctest` įdiegtas ne per Homebrew: `make test DOCTEST_INC=/kelias/iki/include`.

## Naudojimas

1. Paleiskite `./main_vector` (arba `./main_list`).
2. Studentus pridėkite ranka (`1`) arba nuskaitykite iš failo (`3`). Testiniams failams sugeneruoti yra punktas `4`.
3. Pasirinkite `2`: visi studentai įrašomi į `rezultatai.txt`.
4. Atsakius `Y`, pasirenkamas rikiavimas ir skirstymo strategija; sukuriami `nerdai_*` ir `nelaimingi_*` failai.

| Meniu | Veiksmas |
|---|---|
| 1 | vardo, pavardės ir pažymių įvedimas (ranka arba atsitiktinai) |
| 2 | rezultatai ir skirstymas į dvi grupes |
| 3 | skaitymas iš failo |
| 4 | failų generavimas (1 000 – 10 000 000 įrašų, kartu apie 450 MB) |
| 5 | sąrašo išvalymas |
| 6 | trijų taisyklės demonstracija |
| 7 | išėjimas |

| Strategija | Kaip skirsto |
|---|---|
| 1 | kopijuoja į du naujus konteinerius |
| 2 | neišlaikiusius perkelia į naują ir ištrina iš pradinio |
| 3 | `std::stable_partition` ir vienas `erase` |

Failo eilutės formatas: `Pavardė Vardas nd1 nd2 ... egzaminas`. Duomenų failai (`*.txt`) į repoziciją nekeliami, todėl `kursiokai.txt` ir `studentai*.txt` reikia įsidėti į projekto katalogą.

## Releasai

| Versija | Kas padaryta | Rezultatai ir komentaras |
|---|---|---|
| `v.pradinė` | `struct` ir `vector`, vidurkis / mediana, neribotas pažymių skaičius, atsitiktiniai pažymiai, meniu | veikianti pradinė programa, matavimų nėra |
| `v0.1` | skaitymas iš failo, rikiavimas, lygiuoti stulpeliai | matavimų nėra |
| `v0.2` | failų generavimas, skirstymas į dvi grupes, kodas išskaidytas į `.h` / `.cpp`, greičio analizė | 10 000 000 įrašų: 8.81 s, daugiausia užtrunka skaitymas (5.62 s) |
| `v0.3` | `std::vector` ir `std::list` palyginimas | 10 000 000 įrašų rikiavimas: `list` 5.05 s, `vector` 0.36 s |
| `v1.0` | trys skirstymo strategijos, `Makefile` | 1 000 000 įrašų: greičiausia `vector` + 3 (0.017 s), lėčiausia `vector` + 2 (535 s) |
| `v1.1` | `struct` pakeistas `class`, `-O1` / `-O2` / `-O3` palyginimas | skirstymas su `class` apie 1.5–1.7 karto lėtesnis, optimizavimo vėliavėlės įtakos beveik neturi |
| `v1.2` | trijų taisyklė, `>>` ir `<<` operatoriai | rezultatai sutampa su ankstesne versija |
| `v1.5` | abstrakti bazinė klasė `zmogus`, `studentas` ją paveldi | elgsena nepasikeitė, `zmogus` objekto sukurti negalima |
| `v2.0` | Doxygen dokumentacija, doctest unit testai, naudojimo ir įdiegimo instrukcijos | 11 testų (34 patikrinimai) praeina su `list` ir `vector` |

---

## v2.0: unit testai ir dokumentacija

### Unit testai

Naudojamas [doctest](https://github.com/doctest/doctest) framework'as. Testai yra `tests/test_studentas.cpp`, paleidžiami `make test`.

| Kas tikrinama | Testų sk. |
|---|---|
| galutinio balo skaičiavimas (vidurkis, mediana, be namų darbų) | 3 |
| abstrakti bazinė klasė ir virtualus destruktorius | 1 |
| trijų taisyklė (kopijavimas, priskyrimas, destruktorius) | 3 |
| `>>` ir `<<` operatoriai | 2 |
| rikiavimas | 1 |
| trys skirstymo strategijos | 1 |

```
[doctest] test cases: 11 | 11 passed | 0 failed | 0 skipped
[doctest] assertions: 34 | 34 passed | 0 failed |
[doctest] Status: SUCCESS!
```

### Dokumentacija

HTML dokumentacija sugeneruota su Doxygen ir yra kataloge `doxygen/` (atidarykite `doxygen/index.html`).

```zsh
open doxygen/index.html
```

![Klasės studentas dokumentacija](nuotraukos/doxygen.png)

---

## v1.0: konteinerių ir strategijų tyrimas

### Testavimas

- Kompiuteris: MacBook (Apple M4 Max, 36 GB RAM), macOS 27.2
- Kompiliatorius: `g++ -std=c++17 -O2`
- Failai: `studentai10000.txt`, `studentai100000.txt`, `studentai1000000.txt` (visuose testuose tie patys)
- Kiekvienas laikas yra **5 paleidimu vidurkis** (sekundemis), gautas skriptu `benchmark.zsh`:

```zsh
zsh benchmark.zsh
```

- Visi neapdoroti rezultatai yra faile `benchmark_laikai.txt`.
- Strategijos 2 ir 3 dirba tiesiogiai su pradiniu konteineriu (kopija nedaroma).
- Visu strategiju ir abieju konteineriu sukurti failai yra identiski (patikrinta kontroline suma paskutiniame lenteles stulpelyje), todel laikai palyginami.

![Testo rezultatai](nuotraukos/benchmark.png)

## Rezultatai: skirstymas i dvi grupes (s)

| Studentu | list, strat. 1 | list, strat. 2 | list, strat. 3 | vector, strat. 1 | vector, strat. 2 | vector, strat. 3 |
|---|---|---|---|---|---|---|
| 10 000 | 0.00074 | 0.00022 | 0.00035 | 0.00059 | 0.05355 | **0.00021** |
| 100 000 | 0.00790 | 0.00219 | 0.00333 | 0.00540 | 5.35180 | **0.00163** |
| 1 000 000 | 0.07409 | **0.02380** | 0.03045 | 0.05641 | 535.4 (vienas paleidimas) | **0.01656** |

Kitu zingsniu laikai su 1 000 000 studentu (s):

| Zingsnis | list | vector |
|---|---|---|
| nuskaitymas | 0.95 | 0.96 |
| rikiavimas | 0.06 | 0.01 |
| irasymas i failus | 0.28 | 0.27 |

## Atminties naudojimas

Po skirstymo programa isveda, kiek studentu objektu yra atmintyje (su 1 000 000 studentu):

| Strategija | Studentu objektu atmintyje |
|---|---|
| 1 | 2 000 000 |
| 2 | 1 000 000 |
| 3 | 1 000 000 |

![Atminties patikra](nuotraukos/atmintis.png)

Pirmoje strategijoje kiekvienas studentas egzistuoja du kartus: pradiniame konteineryje ir viename is dvieju naujuju. Strategijos 2 ir 3 studentus perkelia, todel kiekvienas yra tik viena karta. Skaiciuojami objektai, ne baitai, bet visi objektai vienodo tipo, todel atminties sanaudos studentams skiriasi apie 2 kartus.

## Isvados

- **`vector` + strategija 2 netinka dideliems duomenims.** Kiekvienas `erase` priverstina visus uz istrinto studento esancius elementus pasislinkti, todel laikas auga kvadratiskai: 10 kartu daugiau studentu reiske apie 100 kartu daugiau laiko. Su 1 000 000 studentu uztruko apie 9 minutes (matuota viena karta).
- **`vector` + strategija 3 yra greiciausia**: apie 3.4 karto greitesne uz strategija 1 ir daugiau nei 30 000 kartu greitesne uz strategija 2 (1 000 000 studentu). `stable_partition` perrikiuoja vienu praejimu, o `erase` istrina uodega vienu kvietimu, nieko neperstumdamas.
- **`list` atveju laimi strategija 2**, nes trynimas is saraso tik pakeicia rodykles tarp kaimynu. Strategija 1 yra apie 3 kartus letesne. Strategija 3 `list` atveju arti strategijos 2, bet jos nenugali.
- **Strategija 1 naudoja du kartus daugiau atminties** studentams (zr. atminties lentele).
- **Skirstymas nera pagrindine kliutis**: su 1 000 000 studentu nuskaitymas uztrunka apie 0.95 s, o skirstymas 0.02-0.07 s (isskyrus `vector` + strategija 2).
- **Rikiavimas** su `vector` yra apie 6 kartus greitesnis nei su `list` (`list` elementai atmintyje isbarstyti, `vector` - is eiles).
- Vieno paleidimo laikai svyruoja (apie 10-30 %), todel naudojami 5 paleidimu vidurkiai.

---

## v1.1: `struct` pakeistas `class`

`studentas` is `struct` pakeistas i `class` (`studentas.h`):

- visi laukai yra `private` (`vardas_`, `pavarde_`, `ndpazymiai_`, `egzrezultatas_`, `rezvidurkis_`, `rezmedian_`), pasiekiami per `getter` metodus (`vardas()`, `pavarde()`, `rezvidurkis()`, `rezmedian()`);
- konstruktorius su duomenimis (vidurki ir mediana apskaiciuoja pats), numatytasis konstruktorius (`int` ir `double` laukai pradedami nuliu);
- kopijavimo konstruktorius, kopijavimo priskyrimo operatorius (`operator=`, su `this != &copy` patikra) ir destruktorius;
- `reading.cpp`, `main.cpp`, `menu.cpp`, `rikiavimas.cpp` ir `filtering.cpp` pritaikyti: studentai kuriami konstruktoriumi, laukai skaitomi getteriais.

Programos rezultatai nepasikeite: visu atveju failu kontroline suma sutampa su v1.0 (`7214238e` su 100 000 ir `f84ad3ac` su 1 000 000 studentu).

### Testavimas: `struct` (v1.0) pries `class` (v1.1)

- Kompiuteris ir failai tie patys kaip aukstiau (MacBook, Apple M4 Max, `studentai100000.txt`, `studentai1000000.txt`).
- Konteineris: `vector`, skirstymo strategija 3 (greiciausia pagal v1.0 rezultatus).
- `struct` versija kompiliuojama is `v1.0` zymes, `class` versija is siuo metu esancio kodo, abi su `g++ -std=c++17 -DUSE_VECTOR` ir skirtingomis `-O` veliavelemis.
- Kiekvienas laikas yra **5 paleidimu vidurkis** (sekundemis), gautas skriptu `benchmark_flags.zsh`:

```zsh
zsh benchmark_flags.zsh
```

**Vykdomojo failo dydis (baitais):**

| Veliavele | `struct` | `class` |
|---|---|---|
| `-O1` | 85 656 | 86 248 |
| `-O2` | 85 656 | 86 248 |
| `-O3` | 85 320 | 85 752 |

**100 000 studentu (s):**

| Versija | Veliavele | nuskaitymas | skirstymas | rikiavimas | irasymas |
|---|---|---|---|---|---|
| `struct` | `-O1` | 0.19423 | 0.00143 | 0.00087 | 0.02721 |
| `struct` | `-O2` | 0.19994 | 0.00154 | 0.00088 | 0.02657 |
| `struct` | `-O3` | 0.19331 | 0.00150 | 0.00090 | 0.02674 |
| `class` | `-O1` | 0.19633 | 0.00248 | 0.00090 | 0.02647 |
| `class` | `-O2` | 0.19486 | 0.00241 | 0.00087 | 0.02667 |
| `class` | `-O3` | 0.19737 | 0.00233 | 0.00087 | 0.02701 |

**1 000 000 studentu (s):**

| Versija | Veliavele | nuskaitymas | skirstymas | rikiavimas | irasymas |
|---|---|---|---|---|---|
| `struct` | `-O1` | 0.95501 | 0.01679 | 0.01022 | 0.27598 |
| `struct` | `-O2` | 0.95072 | 0.01720 | 0.00972 | 0.27526 |
| `struct` | `-O3` | 0.98574 | 0.01826 | 0.01040 | 0.27856 |
| `class` | `-O1` | 0.97740 | 0.02686 | 0.00998 | 0.27192 |
| `class` | `-O2` | 0.96610 | 0.02705 | 0.01002 | 0.27325 |
| `class` | `-O3` | 0.97942 | 0.02676 | 0.01008 | 0.27901 |

Visi neapdoroti rezultatai yra faile `benchmark_flags.txt`.

### Isvados

- **Skirstymas su `class` yra apie 1.5-1.7 karto letesnis** nei su `struct` (1 000 000 studentu: ~0.027 s pries ~0.017 s). Kiti zingsniai (nuskaitymas, rikiavimas, irasymas) skiriasi tik matavimo paklaida (apie 1-3 %).
- Tikriausia priezastis: `class` turi paties parasytus kopijavimo konstruktoriu ir destruktoriu, todel kompiliatorius **nesukuria perkelimo (move) operaciju**. `stable_partition` ir `push_back` studentus perkelia, bet `class` atveju juos kopijuoja (nauji `string` ir `vector<int>` objektai). `struct` neturi sioku funkciju, todel gauna perkelima automatiskai. Tai nebuvo atskirai patikrinta (move operaciju nepridejau).
- **Vykdomojo failo dydis** beveik nesiskiria: `class` versija yra apie 0.4-0.6 KB didesne.
- **Veliaveles `-O1`, `-O2`, `-O3` beveik nieko nekeicia**: skirtumai tarp ju yra matavimo paklaidos ribose, o `-O3` nera greitesnis nei `-O2`. Visose kombinacijose kontroline suma sutampa, todel laikai palyginami.

---

## v1.2: trijų taisyklė ir įvesties/išvesties operatoriai

Šioje versijoje `studentas` klasė (`studentas.h`) papildyta "trijų taisykle" (angl. *rule of three*) ir perdengtais `>>` bei `<<` operatoriais. Programos rezultatai nepasikeitė (patikrinta `diff`: `rezultatai.txt` su 10 000 studentų prieš ir po pakeitimų identiškas).

### Trijų taisyklė

| Metodas | Kada kviečiamas | Ką daro |
|---|---|---|
| Kopijavimo konstruktorius `studentas(const studentas&)` | kuriamas **naujas** objektas iš esamo: `studentas b = a;`, taip pat perduodant studentą į funkciją pagal reikšmę | nukopijuoja visus 6 laukus |
| Kopijavimo priskyrimo operatorius `operator=` | priskiriama **jau egzistuojančiam** objektui: `c = a;` | perrašo visus 6 laukus; `this != &copy` patikra apsaugo nuo `a = a` |
| Destruktorius `~studentas()` | objektas sunaikinamas (išeinant iš bloko `}`, `clear()` ir pan.) | sumažina gyvų objektų skaitiklį |

Klasėje yra statinis skaitiklis `studentas::gyvu_` (`inline static int`): visi trys konstruktoriai (įprastas, su duomenimis, kopijavimo) jį padidina, destruktorius sumažina. `operator=` jo nekeičia, nes naujo objekto nesukuria. Taip galima **pamatyti**, kada kiekvienas metodas suveikia.

### Demonstracija (meniu punktas 6)

Funkcija `demonstracija()` yra faile `ROT.cpp`:

```cpp
studentas a("Jonas", "Jonaitis", {8, 9}, 10);
studentas b = a;   // kopijavimo konstruktorius
studentas c;       // numatytasis konstruktorius
c = a;             // kopijavimo priskyrimo operatorius
```

Rezultatas:

```
pradzioje: 0
Jonaitis            Jonas               9.40000             9.40000
Jonaitis            Jonas               9.40000             9.40000
bloko viduje: 3
po bloko: 0
```

- `pradzioje: 0`: studentų dar nėra.
- `bloko viduje: 3`: gyvi `a`, `b` (kopijavimo konstruktorius) ir `c` (numatytasis konstruktorius). `c = a` skaitiklio nepadidino, nes `c` jau egzistavo.
- `po bloko: 0`: bloko pabaigoje destruktorius sunaikino visus tris.
- Dvi vienodos eilutės rodo, kad `b` ir `c` yra tikros `a` kopijos.

Po to demonstracija paprašo įvesti vieną studentą eilute (`pavarde vardas nd... egzaminas`) ir išveda jį. Pavyzdys: `petras duhas 6 8 4 9 9` (nd: 6, 8, 4, 9; egzaminas: 9) išvedamas su galutiniu balu pagal vidurkį `0.4 * 6.75 + 0.6 * 9 = 8.1` ir pagal medianą `0.4 * 7 + 0.6 * 9 = 8.2`.

### Perdengti operatoriai

Abu operatoriai yra funkcijos **už klasės ribų** (`studentas.h`) ir dirba su bendrais srautų tipais `std::istream` / `std::ostream`, todel **ta pati funkcija** tinka ir ekranui/klaviatūrai, ir failui.

**`std::ostream& operator<<(std::ostream& out, const studentas& s)`**

Išveda vieną eilutę: pavardė, vardas, galutinis (vid.), galutinis (med.), po 20 simbolių, lygiuota į kairę. Grąžina `out`, todėl galima grandinė `cout << a << b;`.

**`std::istream& operator>>(std::istream& in, studentas& s)`**

Nuskaito vieną studentą:

1. Skaito eilutes tol, kol randa eilutę su skaičiais. Eilutės be skaičių (lentelės antraštė, tuščios eilutės) praleidžiamos, todėl veikia ir su `kursiokai.txt` (be antraštės), ir su `studentai10000.txt` (su antrašte).
2. Pirmi du žodžiai: pavardė ir vardas. Visi tolesni skaičiai: namų darbų pažymiai (jų gali būti bet kiek).
3. **Paskutinis skaičius yra egzaminas**; jis atskiriamas, o likę skaičiai tampa `ndpazymiai_`.
4. Sukuriamas studentas ir priskiriamas `s` (per `operator=`).
5. Pasibaigus eilutėms srautas tampa "nepavykusiu", todėl ciklas `while (failas >> s)` sustoja pats.

### Kur operatoriai naudojami programoje

| Operatorius | Su kuo | Kur programoje |
|---|---|---|
| `>>` | `ifstream` (failas) | `fileread` (`reading.cpp`), meniu punktas 3: `while (failas >> s)` |
| `>>` | `cin` (klaviatūra, **rankinis** įvedimas) | `demonstracija()`, meniu punktas 6: `cin >> t` |
| `<<` | `cout` (ekranas) | meniu punktas 1 (naujo studento išvedimas) ir punktas 6 |
| `<<` | `ofstream` (failas) | meniu punktas 2: `output << s` rašo `rezultatai.txt` |

Duomenų įvestis programoje:

- **rankiniu būdu**: meniu punktas 1 (klausia vardo, pavardės, pažymių po vieną) ir vienos eilutės įvedimas per `cin >> t` (punktas 6);
- **automatiniu būdu**: meniu punktas 1 su atsakymu `N` sugeneruoja atsitiktinius pažymius, o punktas 4 sugeneruoja failus, kuriuos paskui nuskaito punktas 3;
- **iš failo**: meniu punktas 3 (`kursiokai.txt`, `studentai10000.txt` ir kt.) per `operator>>`.

Išvestis: **į ekraną** (`cout << s`) ir **į failą** (`output << s`), abu per tą patį `operator<<`.

Pastaba: failus po skirstymo į dvi grupes (`filtering.cpp`) programa rašo savo formatu (vardas, pavardė ir du galutiniai balai per tarpą), todėl ten `operator<<` nenaudojamas.

### Paleidimas

```zsh
make main_vector
./main_vector
```

Meniu: `1` vardo ir pavardės įvedimas, `2` rezultatai, `3` skaitymas iš failo, `4` failų generavimas, `5` išvalyti sąrašą, `6` trijų taisyklės demonstracija, `7` išėjimas.

---

## v1.5: abstrakti bazinė klasė `zmogus`

Šioje versijoje `studentas` klasė (`studentas.h`) išvesta (angl. *derived*) iš naujos **abstrakčios** bazinės klasės `zmogus` (`zmogus.h`). Vardas ir pavardė perkelti į bazinę klasę, o `studentas` palieka tik savo duomenis. v1.2 veikimo logika (trijų taisyklė, `>>` ir `<<` operatoriai, failų skaitymas, rikiavimas, skirstymas) nepasikeitė.

### Klasių struktūra

| Klasė | Rolė | Ką turi |
|---|---|---|
| `zmogus` | abstrakti **bazinė** klasė | `protected` laukai `vardas_`, `pavarde_`; konstruktorius su vardu ir pavarde; numatytasis konstruktorius; getteriai `vardas()`, `pavarde()`; **virtualus destruktorius**; **grynai virtuali** funkcija `spausdinti(std::ostream&)` |
| `studentas : public zmogus` | **išvestinė** klasė | tik studento duomenys: `ndpazymiai_`, `egzrezultatas_`, `rezvidurkis_`, `rezmedian_`; getteriai `rezvidurkis()`, `rezmedian()`; funkcijos `spausdinti` realizacija (`override`); v1.2 trijų taisyklė |

Pakeitimai, palyginti su v1.2:

- `vardas_` ir `pavarde_` bei jų getteriai perkelti iš `studentas` į `zmogus`. Laukai yra `protected` (ne `private`), kad išvestinė klasė galėtų juos naudoti, bet išorinis kodas jų tiesiogiai nekeistų. Kitas kodas (`rikiavimas.cpp`, `filtering.cpp`, `reading.cpp`, ...) liko nepakeistas, nes `s.vardas()` ir `s.pavarde()` veikia kaip anksčiau.
- Studento konstruktorius vardą ir pavardę perduoda bazinei klasei: `: zmogus(vardas, pavarde), ...`. Bazinės klasės dalis visada sukuriama pirma.
- Eilutės formatavimas, kuris anksčiau buvo `operator<<` viduje, dabar yra `studentas::spausdinti()`. `operator<<` tik ją iškviečia (`s.spausdinti(out)`), todėl išvestis į ekraną ir į failą yra ta pati kaip v1.2. Kodas nesidubliuoja.
- `zmogus` destruktorius yra `virtual`. Jei studentas naikinamas per rodyklę į `zmogus`, iškviečiamas ir `studentas` destruktorius (kitaip būtų sunaikinta tik bazinė dalis).

### Kodėl `zmogus` yra abstrakti

`zmogus` turi grynai virtualią funkciją:

```cpp
virtual void spausdinti(std::ostream& out) const = 0;
```

`= 0` reiškia, kad bazinėje klasėje funkcijos kūno nėra ir **kiekviena išvestinė klasė privalo ją realizuoti**. Todėl kompiliatorius neleidžia sukurti `zmogus` objekto: iškvietus `spausdinti()` nebūtų ką vykdyti. `studentas` šią funkciją realizuoja, todėl `studentas` objektus kurti galima.

### Demonstracija: `zmogus` objekto sukurti negalima

Funkcijos `demonstracija()` (`ROT.cpp`, meniu punktas 6) pradžioje yra užkomentuota eilutė:

```cpp
// zmogus z("Jonas", "Jonaitis");
```

Ji užkomentuota todėl, kad su ja programa nebesikompiliuotų. Atkomentavus ir paleidus `make -B main_vector`, kompiliatorius išveda klaidą:

```
ROT.cpp:11:12: error: variable type 'zmogus' is an abstract class
./zmogus.h:20:22: note: unimplemented pure virtual method 'spausdinti' in 'zmogus'
```

![Abstrakčios klasės klaida](nuotraukos/abstrakti_klaida.png)

Klaida pasako priežastį: `spausdinti` yra grynai virtuali funkcija, kuri `zmogus` klasėje neturi realizacijos. Pats konstruktorius `zmogus(vardas, pavarde)` egzistuoja ir yra teisingas, taigi objekto sukūrimą blokuoja tik `= 0`.

### Trijų taisyklė su paveldėjimu

Dabar `studentas` susideda iš dviejų sluoksnių (`zmogus` dalis ir `studentas` dalis), todėl kopijavimo metodai privalo nukopijuoti abi:

| Metodas | Kaip tvarkoma bazinė (`zmogus`) dalis |
|---|---|
| Kopijavimo konstruktorius `studentas(const studentas&)` | `: zmogus(copy), ...` iškviečia `zmogus` kopijavimo konstruktorių |
| Kopijavimo priskyrimo operatorius `operator=` | `zmogus::operator=(copy);` priskiria bazinę dalį; `zmogus::` būtinas, kitaip funkcija iškviestų pati save |
| Destruktorius `~studentas()` | bazinės dalies destruktorių po to automatiškai iškviečia kompiliatorius (jis `virtual`) |

Be `zmogus(copy)` ir `zmogus::operator=(copy)` nukopijuotas studentas turėtų tuščią vardą ir pavardę, nes bazinė dalis būtų sukurta numatytuoju konstruktoriumi.

### Patikra

Programos elgsena nepasikeitė, lyginant su v1.2:

- Su `kursiokai.txt` sugeneruotas `rezultatai.txt` (31 eilutė) yra **identiškas** v1.2 failui (patikrinta `diff`).
- Meniu punktas 6 (trijų taisyklės demonstracija) rodo tas pačias reikšmes kaip v1.2:

```
pradzioje: 0
Jonaitis            Jonas               9.40000             9.40000
Jonaitis            Jonas               9.40000             9.40000
bloko viduje: 3
po bloko: 0
```

![Demonstracija v1.5](nuotraukos/demonstracija_v15.png)

- Abi `Jonaitis Jonas` eilutės rodo, kad kopijavimo konstruktorius ir `operator=` nukopijavo ir bazinę dalį (vardą ir pavardę). Skaitiklis `gyvu_` rodo 3 bloko viduje ir 0 po bloko, taigi konstruktoriai ir destruktoriai su baziniu sluoksniu veikia teisingai.

### Išvados

- Paveldėjimas leido bendrus asmens duomenis (vardą ir pavardę) atskirti nuo studentui būdingų (pažymių ir galutinių balų). Jei ateityje atsirastų kita asmens klasė, pvz. dėstytojas, ji galėtų paveldėti `zmogus` ir realizuoti savo `spausdinti`.
- Abstrakti klasė garantuoja dvi taisykles: `zmogus` objekto sukurti negalima, o kiekviena išvestinė klasė privalo mokėti save atspausdinti. Pirmąją patvirtina kompiliatoriaus klaida, antrąją `override` ir grynai virtuali funkcija.
- Svarbiausia klaida, kurios reikia saugotis: išvestinės klasės kopijavimo metodai privalo patys iškviesti bazinės klasės versijas, kitaip bazinė dalis lieka tuščia.
- Papildomų laiko ar atminties matavimų šioje versijoje neatlikta. Programos elgsena ir išvestis nepasikeitė.

### Paleidimas

```zsh
make main_vector
./main_vector
```

Meniu: `1` vardo ir pavardės įvedimas, `2` rezultatai, `3` skaitymas iš failo, `4` failų generavimas, `5` išvalyti sąrašą, `6` trijų taisyklės demonstracija, `7` išėjimas.
