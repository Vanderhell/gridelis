# Snap signed hodnoty na mriežku s počiatkom

## Výsledok

**SPECIALIZED — úspešne otestované na ESP32-S3.** Vyberie najbližší reprezentovateľný bod `origin + k×step`, kde `k` je najbližšie celé číslo k `(value-origin)/step`. Pri remíze vyberie párny index `k`. Kladný `step` je povinný; neplatný krok alebo výsledok mimo `int32_t` vracia chybu bez zmeny výstupu.

## Kategória a použitie

Kategória: **signed kvantovanie na offsetovú mriežku / kalibrácia**.

Užitočné pri snapovaní kalibrovaných senzorových hodnôt k mriežke, ktorej počiatok nie je nula. Pre počiatok 0 stačí prijatá `rm_round_to_multiple_i32`. Ak treba floor alebo ceiling, použite zodpovedajúcu inú policy. Plávajúca mriežka alebo saturácia majú iný contract.

## Zariadenie a zostavenie

- ESP32-S3 revízia v0.2, CPU 240 MHz, USB Serial/JTAG, COM36.
- Arduino ESP32 core 3.3.10, Xtensa GCC 14.2.0, optimalizácia `-Os`.
- Skúšobný sketch: **310 596 B flash** z 1 310 720 B; globálna RAM **22 192 B** z 327 680 B. Zahŕňa runtime, floor-quotient oracle a harness.
- Nahratie aj kontrola flash hashu prešli.

## Testy na zariadení

- Hranice: kladné/záporné remízy s nepárnym a párnym grid indexom, záporný počiatok, rozdiel opačných signed koncov, krok 1, overflow a krok nula.
- **Stabilita: 1 000 000** deterministických plnorozsahových trojíc `value/origin/step` (seed `0x524D0064`), vrátane nulového kroku. Referencia najprv vypočítala `delta=value-origin` v `int64_t`, prešla na floor quotient s nezáporným zvyškom a zaokrúhlila grid index ties-to-even; následne pripočítala počiatok a skontrolovala rozsah. Každý úspešný výsledok sa otestoval na idempotenciu. Všetky prešli; checksum `3949745262`.
- Záťažový beh vrátane referencie: **830 888 268 cyklov**, približne 3,46 s pri 240 MHz.

## Rýchlosť

25 opakovaní po 10 000 volaniach pre `value=123456789`, `origin=-1000`, `step=123457` → `123456000`. Pri 240 MHz: priemer **283,35 cyklu na volanie** (približne **1,181 μs**), pozorované minimum 283,26 a maximum 283,39 cyklu. Meranie zahŕňa slučku a kontrolu.

Serial výsledok: `RMDEVICE|rm_snap_to_grid_i32|PASS|stress=1000000|checksum=3949745262|stress_cycles=830888268|batch=10000|min_cycles_x100=28326|mean_cycles_x100=28335|max_cycles_x100=28339|cpu_mhz=240`.

## Záver

Milión hodnota/počiatok/krok kombinácií prešiel na doske vrátane extrémneho rozdielu koncov, remíz, overflow a idempotencie. Nenulový počiatok je užitočný pri kalibrácii, ale zvyšuje API oproti prijatej nula-počiatkovej nearest policy. Ponechávam **SPECIALIZED** a porovnám s nasledujúcou kvantizačnou primitívou, keď na ňu príde rad.
