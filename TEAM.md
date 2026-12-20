# Kino4 · Udhëzues për ekipin

## Merrni projektin

Pasi të keni qasje për të dërguar ndryshime, klononi projektin me llogarinë tuaj dhe ndiqni [udhëzimet për përpilim](README.md#run-locally).

```sh
git clone https://github.com/dionshabani/Kino4.git
cd Kino4
```

## Ndarja e punës

| Funksioni | Dega | Skedari | Rishikuesi i propozuar |
| --- | --- | --- | --- |
| Ulëset për grup | `feature/group` | `src/group.cpp` | Autori i rezervimit |
| Rezervimi | `feature/booking` | `src/booking.cpp` | Autori i anulimit |
| Anulimi | `feature/cancel` | `src/cancel.cpp` | Autori i raportit |
| Raporti i shitjeve | `feature/sales` | `src/sales.cpp` | Autori i ulëseve për grup |

Funksionet punojnë me të njëjtën matricë `room.taken[8][10]`. Vlera `true` tregon një ulëse të rezervuar. A1 është `[0][0]` dhe H10 është `[7][9]`. Përdorni funksionet në `src/cinema.h`. Menuja e lexon komandën dhe e shfaq mesazhin që kthen funksioni juaj.

### Ulëset për grup

Prano një numër të plotë nga 2 deri në 10. Me dy cikle provo çdo rresht dhe çdo fillim ku grupi mund të ulet bashkë. Kontrollo a janë të lira të gjitha ulëset e bllokut. Nëse nuk ka vend, matrica mbetet e njëjtë.

Për secilin bllok të lirë llogarit largësinë nga qendra e sallës. Me indekse që fillojnë nga zero, përdor formulën `abs(2*r - (ROWS-1)) + abs(2*start + n - COLS)`. Pjesa e parë mat largësinë e rreshtit nga mesi. E dyta mat largësinë e mesit të grupit nga mesi i rreshtit. Të dyja janë dyfishuar që të përdorim vetëm numra të plotë. Ruaj rezultatin më të vogël. Në barazim zgjidh rreshtin më të hershëm dhe pastaj numrin më të vogël të ulëses.

Provo `group 4` dy herë në sallën e zbrazët. Herën e parë duhet të rezervohen D4–D7, pastaj E4–E7. Secili grup kushton 20 euro. Komanda `group 11` duhet të refuzohet.

### Rezervimi

Lexo një ose disa ulëse me `istringstream`. Prano shkronja të vogla dhe të mëdha. Kontrollo secilën me `parseSeat`, përdor `price` dhe kthe një mesazh me shumën, p.sh. `EUR 13`. Nëse një ulëse është gabim, e zënë ose e përsëritur, refuzo tërë kërkesën.

Provo `book A1 H10` për 13 euro. Pastaj provo `book B2 A1`. Ulësja B2 duhet të mbetet e lirë sepse A1 është e zënë.

### Anulimi

Prano një ulëse ose një interval brenda të njëjtit rresht. Kontrollo që numrat të jenë në rritje dhe secila ulëse të jetë e rezervuar përpara se ta lirosh ndonjërën. Kthe shumën për rimbursim.

Nise me `--demo`. Provo `cancel B6-B9`. B9 është e lirë, prandaj B6–B8 duhet të mbeten të zëna. Pastaj `cancel B6-B8` duhet të lirojë tri ulëse dhe të kthejë 15 euro.

### Raporti i shitjeve

Përdor dy cikle për të numëruar ulëset e zëna sipas kategorisë. Llogarit të hyrat dhe përqindjen e zënies me `100.0 * sold / (ROWS * COLS)`. Shfaq një shifër pas pikës dhjetore. Raporti lexon matricën pa e ndryshuar atë.

Nise me `--demo` dhe shkruaj `sales`. Rezultati i pritur është `Standard 16  |  Premium 4  |  25.0% full  |  EUR 112`. Në sallën e mbushur të hyrat janë 460 euro.

## Nga dega te pull request

Shembulli tregon si punohet për ulëset në grup. Secili përdor degën, skedarin dhe testin e vet nga tabela. Filloni nga versioni i fundit i projektit.

```sh
git switch main
git pull --ff-only origin main
git switch -c feature/group  # Vetëm kur dega nuk ekziston ende
```

Shkruani një pjesë funksionale, përpilojeni dhe provojeni sipas README. Regjistroni ndryshimet kur keni diçka konkrete për të shpjeguar. Përshtateni mesazhin me punën që keni bërë.

```sh
git diff
git add src/group.cpp
git commit -m "Find adjacent seats nearest the center of the room"
git push -u origin feature/group
```

Hapni një pull request nga dega juaj në `main`. Shënoni komandat që provuat dhe rezultatet reale. Caktoni personin që e rishikon sipas tabelës.

Rishikuesi mund ta provojë degën në kompjuterin e vet pasi të ketë ruajtur ndryshimet e veta me commit.

```sh
git fetch origin
git switch --detach origin/feature/group
```

Përpiloni sërish programin dhe testet. Provoni një rast normal dhe një rast kufitar. Kthehuni në degën e mëparshme me `git switch -`. Shkruani në PR çfarë vutë re. Për shembull, çfarë ndodh nëse ka katër ulëse të lira, por janë të ndara?

Autori diskuton komentet, bën korrigjimet e nevojshme në të njëjtën degë, pastaj përdor `git add`, `git commit` dhe `git push`. Pas rishikimit bashkojeni PR në `main`. Për të ruajtur historikun individual mund të zgjidhni opsionin **Create a merge commit** nëse është aktiv.

Pas bashkimit, secili rifreskon degën kryesore. Nëse keni punë të papërfunduar në degën tuaj, ruajeni para ndërrimit të degës.

```sh
git switch main
git pull --ff-only origin main
```

## Para dorëzimit

- Secili ka bërë ndryshime në degën e vet, ka përdorur push dhe pull dhe ka rishikuar punën e një kolegu.
- Kontrolloni në GitHub që PR-të e bashkuara, komentet dhe commit-et tregojnë punën reale të ekipit.
- Hapni një PR të shkurtër për të përditësuar README me funksionet e përfunduara dhe udhëzimet e provuara.
- Klonojeni projektin në një dosje të re dhe përpilojeni sipas README. Testi `all` duhet të kalojë pasi të jenë integruar të katër funksionet.
- Për demonstrim niseni pa `--demo`. Provoni me radhë `group 4`, `book D5`, `book H10`, `cancel D4-D7` dhe `sales`. Në fund vetëm H10 është e zënë dhe të hyrat janë 8 euro.
- Dorëzoni linkun e repository-t të përbashkët në GitHub.
