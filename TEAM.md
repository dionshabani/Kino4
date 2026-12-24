# Kino4 · Udhëzues për ekipin

## Gjendja e projektit

Të katër funksionet janë implementuar dhe PR-të janë bashkuar në `main`. Në kodin aktual nuk ka funksione stub për rezervim, anulim apo shitje.

| Anëtari | Funksioni | Skedari | PR i bashkuar |
| --- | --- | --- | --- |
| Dion Shabani · `dionshabani` | Ulëset për grup | `src/group.cpp` | [#1](https://github.com/dionshabani/Kino4/pull/1) |
| Doris Berisha · `dorisberisha` | Raporti i shitjeve | `src/sales.cpp` | [#2](https://github.com/dionshabani/Kino4/pull/2) |
| Diell Zogaj · `ddielliiii` | Rezervimi | `src/booking.cpp` | [#3](https://github.com/dionshabani/Kino4/pull/3) |
| Dion Svarça · `dionsvarca-cyber` | Anulimi dhe rimbursimi | `src/cancel.cpp` | [#4](https://github.com/dionshabani/Kino4/pull/4) |

Tabela dokumenton dërgimet në GitHub. Commit-et dhe PR-të mund të hapen për të parë ndryshimet, autorët dhe historikun e bashkimit.

## Merrni versionin e fundit

Nëse nuk e keni klonuar projektin, përdorni komandat e mëposhtme.

```sh
git clone https://github.com/dionshabani/Kino4.git
cd Kino4
```

Në një kopje ekzistuese, ruani ndryshimet lokale para ndërrimit të degës dhe pastaj përditësoni `main`.

```sh
git switch main
git pull --ff-only origin main
```

Udhëzimet për kompilim në Windows, Linux dhe macOS janë në [README.md](README.md#run-locally). Programi duhet të kompilohet me të gjithë skedarët `.cpp` të dosjes `src`.

## Shpjegimi i funksioneve

Matrica `room.taken[8][10]` ruan gjendjen e ulëseve. `true` do të thotë e rezervuar. A1 është `[0][0]`, ndërsa H10 është `[7][9]`.

- Rezervimi punon me një kopje të sallës. Nëse një ulëse është gabim, e zënë apo e përsëritur, origjinali mbetet i pandryshuar.
- Anulimi kontrollon tërë intervalin para se të lirojë ulëset. Intervali duhet të jetë brenda një rreshti dhe çdo ulëse duhet të jetë e rezervuar.
- Rezervimi në grup kërkon blloqe me 2–10 ulëse të lira ngjitur. Zgjedh bllokun më afër qendrës. Në barazim ruan kandidatin e parë sipas rendit të rreshtave dhe numrave të ulëseve.
- Raporti numëron ulëset e rezervuara në matricën aktuale. Rreshtat A–F kushtojnë 5 EUR dhe G–H kushtojnë 8 EUR. Përqindja përdor pjesëtim me presje dhjetore.

Rezervimet humbin kur programi mbyllet. Pagesat dhe rimbursimet janë simulim.

## Provat e përfunduara

Kodi i bashkuar kaloi 52 nga 52 kontrolle në Linux me g++ dhe paralajmërimet të trajtuara si gabime.

| Pjesa | Kontrollet e kaluara |
| --- | --- |
| Funksionet bazë | 12/12 |
| Rezervimi | 9/9 |
| Anulimi | 10/10 |
| Ulëset për grup | 17/17 |
| Raporti | 4/4 |

Përveç testeve u provuan sesione të plota në terminal, refuzimi i rezervimit të dyfishtë, rimbursimi, komandat me shkronja të mëdha, parametrat e gabuar në nisje dhe përfundimi i hyrjes.

## Demonstrimi

Niseni programin pa `--demo`. Shkruani me radhë `group 4`, `book D5`, `book H10`, `cancel D4-D7`, `sales` dhe `quit`. Në fund vetëm H10 mbetet e rezervuar. Raporti tregon 0 bileta standarde, 1 premium, 1.2% zënie dhe 8 EUR të hyra.

Me `--demo`, `sales` tregon 16 standarde, 4 premium, 25.0% zënie dhe 112 EUR. Komanda `cancel B6-B9` refuzohet sepse B9 është e lirë. Komanda `cancel B6-B8` i liron tri ulëse dhe kthen 15 EUR.

## Ndryshimet e ardhshme

Për një përmirësim të ri, nisuni nga `main` i përditësuar dhe hapni një degë të re. Shembulli më poshtë përdoret vetëm kur keni një ndryshim real në shfaqjen e menysë.

```sh
git switch -c feature/menu-improvement
```

Pas ndryshimit dhe provave, kontrolloni `git diff`, shtoni vetëm skedarët përkatës me `git add`, krijoni një commit me përshkrim të qartë dhe bëni push të degës. Hapni PR drejt `main`, shkruani komandat që provuat dhe rezultatet reale, dhe kërkoni rishikim nga një koleg. Pas bashkimit përditësoni kopjen lokale me pull.

## Dorëzimi

Linku i projektit është https://github.com/dionshabani/Kino4. Para prezantimit, ekipi mund të hapë PR-të #1–#4 dhe të shpjegojë ndryshimet e secilit funksion. README përmban udhëzimet e ekzekutimit dhe demonstrimin.
