# Otevřený obzor – sandboxový soundtrack VoxelCraftu

Klidná skladba na stavění a toulání po světě: C dur, 72 BPM, asi 2 minuty 8 sekund.
Celá je složená a syntetizovaná v Pythonu (`tools/sandbox_soundtrack.py`, jen numpy a ffmpeg),
bez samplů a bez čehokoli z jiných her. Do hry zatím zapojená není.

| Část | Takty | Co hraje |
|---|---|---|
| Úvod | 1–4 | smyčcový pad, řídké zvonky (Cmaj9 – Fmaj7 – Cmaj9 – Gsus) |
| Téma A | 5–12 | měkký piano rozklad, melodie na piano, basa |
| Téma B | 13–20 | melodie výš na zvonky zdvojená padem (Fmaj7 – Em7 – Dm9 – Gsus …) |
| Přestávka | 21–24 | jen tiché piano akordy a pad |
| Téma A znovu | 25–32 | piano melodie, nad ní zvonky o oktávu výš |
| Závěr | 33–36 | utichající akordy, závěrečné Cmaj9 se dvěma zvonky |

Nástroje: plstěné piano (pár harmonických, vyšší rychleji doznívají), skleněné FM zvonky,
teplý pad z rozladěných pil, měkká sinusová basa, dozvuk velkého sálu (konvoluce).

Hru stačí zkusit tak, že se `otevreny_obzor.mp3` zkopíruje do složky hry `music/`
jako `overworld.mp3` (nebo `plains.mp3`, `forest.mp3` …).

    python3 tools/sandbox_soundtrack.py   # znovu vytvoří otevreny_obzor.mp3

# Hudba dimenzí

Čtyři nové, samostatné skladby (každá má vlastní melodii, akordy, stupnici, takt a nástroje),
složené a syntetizované skriptem `tools/dimension_soundtracks.py`. Do hry zatím zapojené nejsou.

| Soubor | Skladba | Dimenze | Hudba |
|---|---|---|---|
| `cornerstone.mp3` | **Žhavé kameny** | Cornerstone | d harmonická moll, 3/4, 66 BPM; kamenná marimba hraje ostinato, nízký lesní roh melodii, dunivé údery, žhavý pad s chvěním lávy |
| `crimson_void.mp3` | **Oko prázdnoty** | Crimson Void | frygické shluky na E, 54 BPM; pětitónový motiv na rozladěné sklo (i o tritón výš a obráceně), tep srdce, který se ve střední části zrychluje (Crimson Man se blíží) |
| `celestial_reach.mp3` | **Nad oblaky** | Celestial Reach | lydický valčík v G, 3/4, 96 BPM; stoupající třpytivá arpeggia, sbor, zvonky, po přestávce se tónina zvedne o celý tón |
| `caves.mp3` | **Hlubiny** | Jeskyně | fis moll, 50 BPM; řídké piano s dlouhými pauzami, hrací strojek, kapky vody, hluboký bzučivý tón, ozvěna jeskyně |

Ve hře je zatím lze vyzkoušet tak, že se zkopírují do složky hry `music/` místo hudby, kterou nahrazují.

    python3 tools/dimension_soundtracks.py                 # všechny čtyři
    python3 tools/dimension_soundtracks.py caves           # jen jednu

# Podzemní vrstvy

Tři skladby pro cestu dolů, každá temnější (skript `tools/dimension_soundtracks.py`):

| Vrstva | Soubor | Skladba | Hudba |
|---|---|---|---|
| 1. klasický kámen | `stone.mp3` | **Kamenné chodby** (3:02) | dórská D, 66 BPM; marimba „kráčí“ v osminách jako kroky v chodbě, piano, teplý pad, občas kapka |
| 2. deepstone | `deepstone.mp3` | **Hlubinný kámen** (2:46) | h moll, 56 BPM; lesní roh, dunivé údery, hluboký bzučivý tón, pomalý puls piana |
| 3. jeskyně | `caves.mp3` | **Hlubiny** | fis moll, 50 BPM; řídké piano, hrací strojek, kapky, ozvěna |

    python3 tools/dimension_soundtracks.py stone deepstone

# Biomy

| Biom | Soubor | Skladba | Hudba |
|---|---|---|---|
| Dappled forest | `dappled_forest.mp3` | **Podzimní listí** (2:00) | A dur / fis moll, 3/4, 84 BPM; prstová drnkací kytara, flétna, třpyt padajícího listí, vítr v korunách |
| poušť | `desert.mp3` | **Písečné duny** (2:22) | frygická dominantní v D, 92 BPM; ruční bubínky (doum–tek–ka), loutna s ostinatem, nosový hoboj, bzučivý tón, písek ve větru |

Ve hře se dají vyzkoušet jako `desert.mp3` ve složce hry `music/`.

    python3 tools/dimension_soundtracks.py dappled_forest desert

| Biom | Soubor | Skladba | Hudba |
|---|---|---|---|
| tajga | `taiga.mp3` | **Jehličí** (3:01) | e moll, 72 BPM; drnkací kytara, nízká flétna, tichý sbor, vítr a padající sníh |
| hory | `mountains.mp3` | **Nad údolím** (3:00) | mixolydická D, 74 BPM; lesní roh, sbor, tympány, široké piano, velký prostor |
| led | `ice.mp3` | **Ledová tišina** (2:24) | E dur s lydickým A#, 58 BPM; hrací strojek, sklo, třpyt, sbor, bez basy |
| oceán | `ocean.mp3` | **Vlny** | G dur, houpavá 6/8, harfa, flétna, zvonky, šumění příboje |

Do hry se dají zkusit jako `mountains.mp3` a `ocean.mp3` ve složce hry `music/` (tajga a led zatím vlastní slot nemají).

    python3 tools/dimension_soundtracks.py taiga mountains ice ocean
