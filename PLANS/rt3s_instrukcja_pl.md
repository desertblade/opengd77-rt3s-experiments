# RT3S — instrukcja obsługi funkcji z forka

Dotyczy obrazu `OpenGD77_MDUV380.bin` z gałęzi `feature/sk-shortcuts-waterfall`.
Te funkcje **nie były jeszcze testowane na radiu**.

Oznaczenia klawiszy:

* **SK1**: dolny boczny przycisk.
* **SK2**: górny boczny przycisk.
* **Gałka**: pokrętło kanałów.
* **GREEN / RED**: zielony i czerwony klawisz menu.
* **„SK1 + 0”**: trzymaj SK1 i krótko naciśnij 0.

RT3S nie ma pomarańczowego przycisku. Firmware zastępuje go kombinacją **SK1 + GREEN**.

---

## Ekran główny EMCOM (domyślny)

Ekran kanału i VFO jest wzorowany na radiach profesjonalnych i wojskowych: wszystko ma stałe miejsce, numer kanału jest najważniejszy, stan radia widać kolorem **i** napisem. Powrót do starego wyglądu: *Opcje → Wyświetlacz → Screen: Classic*.

![Ekran EMCOM](../docs/screens/emcom_standby.png)

Od góry:
* **Pasek stanu:** pole stanu (tryb FM/FMN/DMR w spoczynku, `RX` zielone, `TX` czerwone razem z całym paskiem, `SCAN` bursztynowe), moc, ton CTCSS/DCS albo szczelina TS, `a` (beacon APRS), `GPS` (zielony = fix), głośność (4 słupki, `x` = wyciszone), bateria.
* **S-metr:** 32 segmenty, od S9 w górę bursztynowe; przy nadawaniu poziom mikrofonu na czerwono.
* **Kanał:** strefa i `CH 3/16`, duży numer, nazwa, częstotliwość (`TX` przy nadawaniu, `REV` odwrócony przemiennik, `TA` talkaround). W VFO duża częstotliwość.
* **Panel:** w FM offset, ton RX/TX, blokada szumów, szerokość kanału, TOT; w DMR TG, CC, TS i kontakt. Przy odbiorze FM poziom w dBm i S, przy rozmowie DMR znak, TG i reszta aliasu, przy nadawaniu duży licznik czasu.
* **Wiersze EMCOM:** liczba stacji APRS, nieprzeczytane wiadomości (`MSG 1` na niebiesko), lokator, pozycja (GPS albo stała lokalizacja z ustawień), ostatnio słyszana stacja (DMR albo ostatnia stacja APRS z odległością).
* **Stopka:** czas UTC i data, blokada klawiatury/PTT, skanowanie, SOS.

W nocy (przełączanie dzień/noc albo auto-noc) ekran jest tylko czerwony, żeby nie psuć widzenia nocnego. W trybach specjalnych VFO (sweep, dual watch, wpisywanie częstotliwości) i w podglądzie szczegółów kanału zostaje stary ekran.

Menu w tych samych kolorach: *Opcje → Motyw → Dzień* (potem *Noc*), `*` wczytuje kolory EMCOM (w dzień ciemne, w nocy czerwone), `GREEN` stosuje, `SK2 + GREEN` stosuje i zapisuje.

Ten sam styl obejmuje całe radio: paski tytułu menu (akcent, wielkie litery, pozycja na liście), zaznaczenie przez całą szerokość, kanciaste okna bez cieni, dolny pasek z zielonym (klawisz GREEN) i czerwonym (RED) polem, ekrany APRS RX, SSTV, dziennika oraz ekran startowy SP7TEAM. Gdy włączona jest blokada nadawania (TX inhibit), w stopce świeci czerwone `TX OFF`.

### Menu z kafelkami

Menu główne, Opcje i Kontakty to kafelki z ikonami (4 w rzędzie). Numer w rogu kafelka to klawisz: `1`…`9`, `0` otwiera go od razu; ▲▼ przesuwa zaznaczenie, pełna nazwa jest w dolnym pasku. W listach ustawień nazwa opcji jest po lewej, a wartość wyrównana do prawej.

### Dziennik: menu główne → Dziennik

Radio samo prowadzi dziennik łączności z czasem UTC: własne nadawanie (częstotliwość, czas), odbiory FM od 2 s (częstotliwość, czas, szczyt dBm), rozmowy DMR (znak, TG), nowe stacje APRS (z odległością), wiadomości APRS (przychodzące, wysłane, ACK), sekwencje DTMF, SOS i jego beacony, obrazki SSTV, włączenie radia. 2048 wpisów w pamięci flash, przetrwa wyłączenie.

Na radiu: najnowsze na górze, typ w kolorowym polu, wybrany wpis w całości z datą w stopce; `0` i potem `GREEN` czyści dziennik. Na komputerze: `python3 MDUV380_firmware/tools/opengd77_event_log.py --csv dziennik.csv`.

### SOS: `SK1 + 9` dwa razy

Dwa naciśnięcia `SK1 + 9` w ciągu 3 s (albo akcja quickkey *SOS*) włączają alarm: migający pasek `EMERGENCY SOS` i beacony APRS z pozycją, symbolem alarmu i tekstem `EMERGENCY SOS` (3 razy co minutę, potem co 2 minuty). SOS używa profilu APRS kanału lub VFO. Gdy tam nie ma poprawnego profilu, używa poprawnego profilu z *Opcje → APRS → Globalny*. Radio nadaje na częstotliwości QSY używanego profilu, jeśli jest ustawiona. Gdy żaden profil nie jest dostępny, radio pokazuje `SOS: no APRS config`. Alarm wyłączasz ponownym dwukrotnym naciśnięciem `SK1 + 9`.

### Zrzuty ekranu

Z radiem włączonym i podłączonym przez USB: `python3 MDUV380_firmware/tools/opengd77_screenshot.py -o ekran.png` (wymaga `pip install pyserial`).

---

## 1. Szybkie klawisze (Quickkeys)

### Przypisanie akcji do klawisza

1. Na ekranie kanału lub VFO naciśnij **GREEN**, żeby otworzyć menu.
2. Wejdź w **Opcje**, a potem w **Szybkie klawisze** (ostatnia pozycja na liście).
3. Widzisz sloty `0`–`9` i to, co jest do nich przypisane. `Brak` oznacza pusty slot.
4. Wybierz slot strzałkami **▲/▼** albo naciskając cyfrę slotu.
5. Kręć **gałką**, żeby przełączać przypisanie. Do wyboru są:
   * Brak;
   * APRS beacon;
   * APRS on/off;
   * Day/Night;
   * Band scope;
   * Scope: to peak;
   * menu: RSSI, Last heard, Zones, Contacts, Radio info, Satellite, GPS, APRS.

   Zmieniony slot jest oznaczony gwiazdką `*`.
6. Naciśnij **GREEN**, żeby zapisać i wyjść. **RED** wychodzi bez zapisywania.

### Uruchomienie akcji

Na ekranie kanału lub VFO: **SK2 + cyfra slotu**. Na przykład: trzymaj SK2 i krótko naciśnij `5`.

* Akcja nie może się wykonać, np. „Scope: to peak” poza waterfallem → radio da krótki sygnał błędu (NACK).
* Kasowanie slotu: **SK2 + długie naciśnięcie cyfry**. Możesz też ustawić „Brak” w menu.

### Co robi każda akcja

| Akcja | Działanie | Odpowiednik bez Quickkeys |
|---|---|---|
| APRS beacon | Wysyła beacon APRS teraz. | `SK1 + 2` |
| APRS on/off | Włącza i wyłącza beaconing APRS. | `SK1 + 1` |
| Day/Night | Przełącza motyw dzienny i nocny. | `SK1 + RED` |
| Band scope | Uruchamia analizator pasma / waterfall. Z ekranu kanału przełącza na VFO i zatrzymuje skanowanie. | długie `#` w VFO |
| Scope: to peak | Stroi VFO na najsilniejszy sygnał. Działa tylko, gdy waterfall jest aktywny. | `SK1 + 0` w waterfallu |
| (menu) | Otwiera wskazane menu, np. RSSI albo GPS. | — |

Slot z akcją nie zostanie przypadkiem nadpisany gestem „SK2 + cyfra w menu”. Żeby nagrać w nim coś innego, najpierw go skasuj.

---

## 2. Waterfall / analizator pasma (VFO)

1. Przejdź w tryb VFO.
2. **Długie `#`**: start analizatora. Środek pasma to częstotliwość VFO.
3. **`*`**: przełącza widok między waterfallem a słupkami.
4. **Gałka**: przestraja środek pasma.
5. Na ekranie zobaczysz:
   * **kropki nad słupkami**, czyli peak-hold. Pokazują ostatnie maksimum i powoli opadają z każdym przebiegiem;
   * **trójkąt u góry**, który wskazuje najsilniejszy sygnał z ostatniego przebiegu.
6. **SK1 + 0**: ustawia VFO na częstotliwość pod trójkątem, zaokrągloną do kroku VFO. Historia waterfalla przesuwa się razem z nią, nie jest kasowana.
7. **SK1 + 3**: skok do następnego presetu pasma. Presety to:
   * 144.800 APRS;
   * 145.500 2 m;
   * 401.000 / 403.000 / 405.000 sondy meteo. **SK2 + ▲** poszerza zakres do 2 MHz;
   * 433.925 LPD;
   * 438.800 przemienniki 70 cm;
   * 446.100 PMR446.

   Każde naciśnięcie przechodzi do następnego presetu powyżej bieżącej częstotliwości. Po ostatnim wraca na początek listy.
8. **RED**: wyjście z analizatora.

---

## 3. Polowanie na lisa (ekran RSSI)

1. Wejdź w **Menu → Sygnał** (RSSI). Możesz też przypisać RSSI do szybkiego klawisza.
2. **`#`**: włącza i wyłącza tryb lisa. Na ekranie pojawi się komunikat.
3. W trybie lisa:
   * co 0,6 s słychać krótki pisk;
   * im silniejszy sygnał, tym wyższy ton: 300 Hz przy −130 dBm, 2,4 kHz przy −40 dBm;
   * `Max: … dBm` to najsilniejszy dotychczasowy odczyt, oznaczony też kreską na S-metrze;
   * przy fixie GPS radio pamięta, gdzie był ten maksymalny odczyt. Pokazuje wtedy `Max @ 120m 045 deg`, czyli odległość i azymut od Twojej pozycji do tego miejsca.
4. **`0`**: kasuje maksimum. Maksimum kasuje się też przy każdym wejściu na ekran.

Podczas nadawania i gdy odtwarzany jest komunikat głosowy, pisk jest wstrzymany.

---

## 4. Waypoint (menu GPS, przedostatnia strona)

1. Wejdź w **Menu → GPS**.
2. Strzałkami **▲/▼** przejdź na **przedostatnią stronę**, czyli stronę waypointu.
3. Przy fixie GPS naciśnij **GREEN**. Pojawi się komunikat „Waypoint set”, a radio zapamięta bieżącą pozycję.
4. Strona pokazuje:
   * odległość do punktu (m lub km);
   * azymut z kierunkiem świata, np. `045 NE`;
   * strzałkę do punktu:
     * w ruchu, z napisem **Ahead=up**: „do góry” oznacza kierunek, w którym idziesz lub jedziesz;
     * w miejscu, z napisem **North=up**: „do góry” oznacza północ;
     * w promieniu 5 m od punktu strzałka zmienia się w kropkę.

### Wpisanie współrzędnych z klawiatury

Przydaje się np. do wpisania przewidywanego miejsca lądowania sondy z SondeHub.

1. Na stronie waypointu naciśnij **`#`**.
2. Wpisz współrzędne w stopniach dziesiętnych, np. `52.23456` i `21.01234`:
   * **`#`** wstawia kropkę;
   * **`*`** przełącza minus (S / W);
   * **▲/▼** przełącza między polem Lat i Lon;
   * **RED** kasuje ostatni znak, a na pustym polu wychodzi z edycji.
3. **GREEN** zapisuje waypoint. Jeśli pole Lon jest jeszcze puste, GREEN najpierw przechodzi do niego.

Waypoint jest trzymany tylko w RAM, więc znika po wyłączeniu radia.

---

## Polowanie na sondy meteo

Radio nie dekoduje telemetrii RS41 ani M20. Sondę da się jednak znaleźć:

1. **Znajdź nośnik.** W VFO włącz waterfall (długie `#`) i naciśnij **SK1 + 3**, aż dojdziesz do presetu 401, 403 albo 405 MHz. **SK2 + ▲** poszerza zakres do 2 MHz. RS41 nadaje ciągle, więc na waterfallu widać ją jako stałą kreskę.
2. **Dostrój się.** **SK1 + 0** ustawia VFO na najsilniejszy sygnał.
3. **Wpisz miejsce lądowania.** Przewidywane miejsce lądowania (SondeHub, radiosondy.info) wpisz jako waypoint: GPS → strona waypointu → `#`. Strzałka zaprowadzi Cię w ten rejon.
4. **Namierz sondę.** Na miejscu włącz tryb lisa na ekranie RSSI (`#`): im wyższy ton, tym bliżej.

---

## Odbiór APRS: menu główne → APRS RX

Radio samo dekoduje ramki APRS (AFSK 1200, AX.25) z odbieranego dźwięku FM.

1. Ustaw kanał lub VFO w **FM** na **144.800** (APRS w Europie).
2. Wejdź w **Menu → APRS RX** (albo na ekranie RSSI naciśnij **`9`**; ekran można też przypisać do quickkeya `SK2 + cyfra`). Monitor zajmuje cały ekran.
3. Górna linia statusu: `-87dBm L45 OK3 E7`
   * `dBm` to siła sygnału;
   * `L` to poziom dźwięku w % (szczyt z ostatniej sekundy);
   * `OK` to liczba poprawnie odebranych ramek;
   * `E` to ramki z błędną sumą kontrolną (zakłócone albo za słabe).
4. Poniżej widać ostatnie ramki, najnowsza na górze: `NADAWCA>CEL` i wiek ramki, a pod spodem 2 linie treści.

Klawisz `#` przełącza widoki: **ramki → stacje → radar → wiadomości → DTMF → CW**.

* **Ramki** (`APRS frames`): ostatnie ramki, `*` otwiera widok surowy wybranej ramki: pełna linia TNC2 (`NADAWCA>CEL,ŚCIEŻKA*:treść`) i zrzut hex bajtów.
* **Stacje** (`APRS stations`): ostatnio słyszane stacje i obiekty, najnowsza na górze: znak, odległość, azymut, wiek. W dolnej linii prędkość, kurs i liczba odebranych ramek wybranej stacji.
* **Radar** (`APRS radar`): północ u góry, Ty w środku, stacje jako kropki, wybrana w kółku. Po prawej znak, odległość, azymut, wiek i prędkość, na dole zasięg radaru (`R 10km`), dobierany sam do najdalszej stacji. Waypoint z menu GPS jest kwadracikiem.
* **Wiadomości** (`APRS messages`): wiadomości APRS do Ciebie (`<`), biuletyny (`B`) i wysłane przez Ciebie (`>`), ze statusem `...` (czeka na ACK, z numerem próby), `ACK`, `REJ`, `FAIL` (brak ACK po 3 próbach) albo `noTX` (wiadomość nie została nadana). Liczba nieprzeczytanych to `M2` w linii statusu.
* **DTMF** (`DTMF decoder`): odebrane cyfry DTMF dużą czcionką; przerwa ponad 1,5 s rozdziela sekwencje spacją.
* **CW** (`CW decoder`): dekodowany Morse (np. znaki przemienników) z prędkością w WPM i częstotliwością tonu; `#` w dolnej linii, gdy ton jest kluczowany.

#### Wiadomości APRS

* Wiadomość do Ciebie: powiadomienie `NADAWCA:treść` z dźwiękiem, radio samo odsyła ACK (ok. 2 s po odebraniu, gdy kanał jest wolny).
* Twój znak to nazwa radia (callsign z ustawień) i SSID używanego profilu APRS. Wiadomości i ACK korzystają z profilu kanału lub VFO. Gdy tam nie ma poprawnego profilu, radio używa poprawnego profilu z *Opcje → APRS → Globalny*. Bez dostępnego profilu radio tylko odbiera.
* **Odpowiedź:** w widoku wiadomości wybierz wiadomość i naciśnij `GREEN`. **Nowa wiadomość:** to samo w widoku stacji lub radaru na wybranej stacji, albo **`1`** w dowolnym widoku: wpisujesz znak adresata z klawiatury (np. `SP5ABC-9`), `GREEN` zatwierdza.
* Na liście (`APRS message`, u góry `TO znak`) pierwszy wiersz to **`> Type a message...`**: `GREEN` otwiera edytor, wpisujesz własny tekst (do 67 znaków) i `GREEN` wysyła. Niżej 12 gotowych tekstów (domyślnie `QSL`, `OK`, `73`, `Roger`, `Thanks!`, `Yes`, `No`, `Call me`, `QRV?`, `QRX 5 min`, `On my way`, `QRT`; można je zmienić w *Opcje → APRS → Odpowiedzi*): `GREEN` wysyła wybrany. `*` na liście zmienia adresata, `RED` wraca.
* Wysłanie złej treści (pusty tekst, sam odstęp) albo złego znaku daje sygnał błędu i edytor zostaje otwarty.
* Wysłana wiadomość jest powtarzana co 30 s, maksymalnie 3 razy, aż przyjdzie ACK. Radio nadaje na częstotliwości QSY używanego profilu, jeśli jest ustawiona. Bez QSY nadaje na bieżącym kanale w FM.

Pozycje są odczytywane z ramek zwykłych, skompresowanych, Mic-E (popularne w radiach mobilnych), obiektów i itemów. Twoja pozycja to fix GPS, a bez fixa lokalizacja z ustawień radia.

Klawisze w monitorze:

| Klawisz | Działanie |
|---|---|
| `#` | następny widok: ramki, stacje, radar |
| `▲` / `▼` | wybór ramki lub stacji (w widoku surowym: przewijanie) |
| `*` | widok surowy wybranej ramki (w widoku ramek); w widoku stacji/radaru: ustaw stację jako waypoint GPS |
| `GREEN` | odpowiedź na wiadomość / nowa wiadomość do wybranej stacji |
| `1` | nowa wiadomość: znak adresata wpisany z klawiatury |
| `0` | wyczyszczenie bieżącego widoku (ramki i stacje, wiadomości albo tekst DTMF/CW) |
| `9` | wyjście z ekranu APRS RX |
| `RED` / `GREEN` | wyjście z widoku surowego / wyboru odpowiedzi, potem z ekranu APRS RX |

### Teksty APRS z radia: Opcje → APRS

W *Opcje → APRS → Globalny* (`Global` w menu angielskim) wybierasz jeden z pierwszych ośmiu profili APRS z codepluga. Profil globalny wymaga poprawnej częstotliwości QSY. Po wyłączeniu tej opcji beacony korzystają z profilu przypisanego do bieżącego kanału lub VFO.

Opcje APRS odrzucają zapis trybu `PTT` z wybranym profilem globalnym. Automatyczny beacon globalny czeka, gdy radio odbiera FM lub DMR albo skan zatrzymał się na sygnale. Stale otwarta blokada szumów utrzymuje stan zajętości kanału. Ręczne wywołanie beaconu od razu sprawdza zajętość częstotliwości APRS.

Pozycje **Komentarz** i **Odpowiedzi** otwierasz klawiszem `GREEN` albo `►`.

* **Komentarz** (`Komentarz:tekst`): tekst beaconu pozycji (do 23 znaków) w aktywnym profilu APRS. Jeśli zmieniasz wybór w pozycji `Globalny`, zatwierdź go przed edycją komentarza. Zapis z radia trafia do codepluga, więc CPS po odczycie radia pokaże ten sam tekst. Pusty tekst daje beacon bez komentarza. `N/A` oznacza, że profilu nie da się odczytać ani edytować.
* **Odpowiedzi** (`Odpowiedzi:12`): 12 gotowych tekstów wiadomości dla ekranu APRS RX. `▲`/`▼` wybór, `GREEN` (albo `►`) edycja, `0` przywraca tekst domyślny, `RED` (albo `◄`) powrót. Numer na niebieskim polu = tekst zmieniony, na szarym = domyślny; w pasku tytułu pozycja (np. `3/12`). Zapisane w pamięci flash radia (przetrwają wyłączenie, nie są częścią codeplugu). Zapisanie pustego tekstu też przywraca domyślny.

Komentarz i odpowiedzi zapisują się od razu po `GREEN` w edytorze. Wyjście z *Opcje → APRS* przez `RED` zachowuje te zmiany. Komentarz obowiązuje wszędzie tam, gdzie beacon używa tego profilu.

**Edytor tekstu** (ten sam dla komentarza, odpowiedzi, nowej wiadomości i znaku adresata) używa wpisywania jak przy nazwie kontaktu: kolejne naciśnięcia klawisza cyfry przełączają znaki (`2` → `a b c 2 A B C`, `1` → `1 . ! , @ - : ? ( ) / [ ] # < > = * + $ % ' & _ ^ }`, `0` → `0` i spacja, `*` → `*`); wybrany znak jest podświetlony, przyjmuje się po chwili albo po naciśnięciu innego klawisza. Znaki `|`, `~` i `{` są pomijane (zarezerwowane w APRS). Wpisywanie wstawia znak w miejscu kursora.

| Klawisz | Działanie w edytorze |
|---|---|
| `◄` / `►` | kursor w lewo / w prawo (przytrzymanie: początek / koniec) |
| `▲` / `▼` | kursor o linię w górę / w dół |
| `#` albo `SK2 + ◄` | usunięcie znaku przed kursorem |
| `SK2 + ►` | wstawienie spacji |
| `GREEN` | zatwierdzenie (zapis / wysłanie) |
| `RED` | rezygnacja bez zmian |

W pasku tytułu jest długość tekstu i limit (np. `12/67`, czerwone przy limicie). Znak adresata przyjmuje tylko `A–Z`, `0–9` i `-` (małe litery zamieniają się na wielkie), do 9 znaków, SSID po `-` najwyżej 2 znaki.

### Odbiór APRS w tle: `SK1 + 4`

Na ekranie VFO lub kanału `SK1 + 4` włącza i wyłącza odbiór APRS w tle (komunikat `APRS RX: on/off`). Można też przypisać to do quickkeya (akcja `APRS RX on/off`).

Przy każdej odebranej ramce pojawia się na chwilę powiadomienie, np. `SP7ABC-9 12.3km` (albo `APRS SP7ABC`, gdy ramka nie ma pozycji). Ramki i stacje odebrane w tle widać potem w ekranie *Menu → APRS RX*.

Ustawienie jest zapamiętywane po wyłączeniu radia. W tle radio pokazuje też sekwencje DTMF (`DTMF 1234`) i odbiera wiadomości APRS (z ACK).

Uwagi:
* Działa tylko w FM. Status `APRS RX: paused` oznacza nadawanie albo odtwarzany dźwięk (pisk klawisza, komunikat głosowy); odbiór wraca sam po chwili.
* Zapamiętywanych jest 8 ostatnich ramek, do 200 bajtów każda (dłuższe są ucięte, w widoku hex widać wtedy `+`).
* Gdy `E` rośnie, a `OK` nie: sygnał jest, ale za słaby lub zniekształcony; spróbuj lepszej anteny albo innego poziomu głośności nadawcy.

### SSTV: menu główne → SSTV

Odbiór obrazków SSTV w FM: Robot 36/72, Martin M1/M2, Scottie S1/S2, PD 90/120/180 (ISS nadaje PD 120 na 145.800).

1. Ustaw kanał lub VFO w **FM** na częstotliwość, na której nadawane są obrazki.
2. Wejdź w *Menu → SSTV*.
3. Tryb rozpoznaje się sam z nagłówka VIS, obraz 160×120 rysuje się linia po linii. W górnej linii jest tryb, numer linii i częstotliwość audio (pomaga sprawdzić, czy sygnał w ogóle dochodzi).

`0` czyści obraz i czeka na następny, `GREEN` / `RED` wychodzi. Ekran można przypisać do quickkeya (`SK2 + cyfra`). Gdy ekran SSTV jest otwarty, APRS, DTMF i CW są wstrzymane. Wyjście z ekranu (także nadawanie) kasuje obraz.

### Wskaźnik głośności

W nagłówku ekranu VFO i kanału, na lewo od napisu `GPS`, są 4 słupki pokazujące położenie gałki głośności; `x` oznacza wyciszenie. Duży pasek głośności podczas kręcenia gałką włącza się w *Opcje → Wyświetlacz → Visual volume* (opcja z oryginalnego OpenGD77).

### Globalna blokada szumów w Opcje ogólne → Opcje radia → Wspólny SQL

Pozycja *Wspólny SQL* jest nad domyślnymi progami pasm. Włączenie opcji daje jeden próg dla odbioru FM, w tym satelitarnego, oraz wykrywania nośnej w DMR. Radio zachowuje go przy zmianie kanału i po wyłączeniu. Włączenie opcji w FM kopiuje poziom z kanału lub VFO, a przy ustawieniu `Master` z domyślnego progu pasma odbioru. Włączenie w DMR kopiuje próg pasma odbioru. Po wybraniu `Wył.` (ustawienie domyślne) radio używa ustawienia kanału lub VFO w FM i zapisanego progu pasma w DMR.

W FM na ekranach kanału, VFO i RSSI użyj `UP` / `DOWN`. Podczas odbioru satelitarnego użyj pokrętła kanałów, które działa tam jak `◄` / `►`. Tryb monitora (przytrzymanie `SK2`) otwiera squelch FM.

Każda zmiana poziomu globalnego nadpisuje domyślne progi VHF, 220 MHz i UHF. Przy włączonej opcji menu pokazuje `N/A` przy progach pasm i blokuje ich edycję. Po wyłączeniu opcji można ponownie wyświetlać i edytować zapisane wartości.

### Ślad GPS do GPX

Radio zapisuje ślad (zdania NMEA) do flasha, gdy w *Opcje → GPS* jest tryb **On+Log** (2 MB, kilka dni jazdy). Na komputerze, z radiem włączonym i podłączonym przez USB:

```sh
pip install pyserial
python3 MDUV380_firmware/tools/opengd77_gps_log_to_gpx.py -o trasa.gpx
```

Każde włączenie logowania to osobny segment trasy w pliku GPX.

---

## 5. Licznik trasy (menu GPS, ostatnia strona)

Radio zbiera te dane w tle, niezależnie od tego, jaki ekran jest otwarty:

* `Dist`: przebyty dystans;
* `Move`: czas w ruchu;
* `Avg`: średnia prędkość w ruchu;
* `Max`: prędkość maksymalna;
* `Alt`: suma podejść i zejść.

Radio liczy tylko ruch szybszy niż ok. 2 km/h, więc drganie pozycji GPS na postoju nie dodaje dystansu. Zmiany wysokości mniejsze niż 5 m są pomijane jako szum.

**Długie GREEN** na tej stronie zeruje licznik. Dane są tylko w RAM i znikają po wyłączeniu radia.

---

## Narzędzia terenowe (kafelki w menu głównym)

Wszystkie można też przypisać do szybkiego klawisza (`SK2` + cyfra na danym ekranie).

### Plan PACE
Cztery kanały planu łączności: **P** podstawowy, **A** alternatywny, **C** awaryjny, **E** ostateczny.
- Ustawienie: przejdź na kanał, wejdź w Plan PACE, wybierz pozycję ▲▼ i naciśnij `*`.
- Przełączenie: `1`–`4` albo `GREEN` na zaznaczonej pozycji (radio przechodzi na ten kanał).
- `0` czyści pozycję. Napis **ON** pokazuje, na którym kanale planu jesteś.

### Pozycja
MGRS (dużymi cyframi, do podawania przez radio), UTM, stopnie dziesiętne, lokator, wysokość, jakość GPS, wschód i zachód słońca (czas lokalny, gdy ustawiona strefa czasowa) oraz odległość i azymut do punktu docelowego. `*` zapisuje bieżącą pozycję jako punkt docelowy, żeby do niej wrócić. Bez GPS pokazuje lokalizację z ustawień (MANUAL).

### Zasięg (pomiar pokrycia)
Ustaw kanał przemiennika lub sieci, wejdź w Zasięg i naciśnij `GREEN`: co kilka sekund zapisuje się poziom sygnału z pozycją GPS (tylko z fixem). `#` zmienia odstęp (1, 2, 5, 10, 30 s), `0` potem `GREEN` czyści pamięć (3840 punktów). Mapa na komputerze:

```
python3 MDUV380_firmware/tools/opengd77_coverage.py --kml zasieg.kml
```

Kolory: zielony ≥ −100 dBm, żółty do −110, pomarańczowy do −118, czerwony poniżej.

### Radio check
Każda odebrana relacja jest mierzona (czas, średni i szczytowy poziom) i oceniana w skali czytelność / siła, np. „5 BY 9” — gotowe do odczytania korespondentowi. Pod spodem poprzednie raporty, `0` czyści.

## Komunikaty głosowe: Opcje → Opcje dźwięku → Bip audio: Głos / Głos 2 / Głos 3

Ekrany forka mówią tak jak ekrany OpenGD77, więc radia można używać bez patrzenia na wyświetlacz:
* Po wejściu na ekran radio mówi jego nazwę i zaznaczoną pozycję, `UP` / `DOWN` czyta nową pozycję, a po klawiszu mówi wynik (zapisano, wyczyszczono, błąd...).
* `SK1` powtarza ostatni komunikat; `SK1` w trakcie mówienia go przerywa.
* Dotyczy to ekranów Dziennik, APRS RX, DMR SMS, Pozycja, Radio check, PACE, Net control, Sked, Waypointy, Zasięg, Dekodery, SSTV, wpisywania współrzędnych waypointu na stronie GPS oraz powiadomień forka (wiadomości APRS i SMS, ACK, alarmy sked, SOS...).

Wszystko, czego nie ma w paczce głosowej, radio literuje: znaki, nazwy, treść wiadomości, słowa typu `NO GPS FIX` i nazwy menu, których nie nagrano. Polskie litery są czytane jako litery podstawowe (`ł` → L, `ó` → O). Interpunkcja bez nagrania (`/ : , ? @`) to krótka pauza. Paczki głosowe v9 działają bez zmian.

* Ekrany z bieżącymi pomiarami (Pozycja, Zasięg, Dekodery, SSTV) czytają świeże wartości po `SK1`. Radio check sam mówi nowy raport po każdej relacji.
* Komunikat głosowy wstrzymuje dekodery (APRS, DTMF, CW, SSTV) i wycisza odbiór FM, dopóki trwa. Dlatego Dekodery i SSTV nie mówią w trakcie dekodowania ani po powrocie z nadawania. Powiadomienie z tła czeka na swój sygnał dźwiękowy, na koniec innego komunikatu i na cichy kanał (2,5 s bez odbioru i nadawania). Odbiór albo nadawanie (`PTT`, automatyczny ACK APRS) przerywa je; wiadomość, ACK lub alarm radio powtarza potem od początku (najwyżej 3 razy, przez 2 minuty), stację i selcall pomija. Ze stacji APRS odebranych w tle mówi tylko nową, najwyżej jedną na minutę. Długą wiadomość (literowana wiadomość APRS potrafi trwać pół minuty) przerywa `SK1`.
* Po powiadomieniu z tła `SK1` powtarza to powiadomienie.
* W trybie blackout (`SK1 + 5`) radio milczy.

## Wgrywanie

1. Zrób kopię codeplugu i kalibracji.
2. Włącz radio w trybie bootloadera: trzymaj PTT i przycisk nad nim podczas włączania.
3. Uruchom:

   ```sh
   cd MDUV380_firmware
   python3 tools/opengd77_stm32_firmware_loader.py -m MD-UV380 -f dist/OpenGD77_MDUV380.bin -s <oryginalny_firmware_TYT_Retevis.bin>
   ```

`-s` podajesz tylko za pierwszym razem. Loader wycina z niego kodek AMBE.

## Lista testów

Szczegółowa lista testów jest w [`rt3s_quickkeys_and_waterfall.md`](rt3s_quickkeys_and_waterfall.md).
