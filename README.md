# Gravity Slingshot

RG26D1, prvi domaći iz Računarske grafike, RAF 2026/2027.
Autor: Aleksandar Todorović, RN 2/2024

2D igra u kojoj se sonda lansira mišem kroz gravitaciono polje planeta, sa ciljem da pogodi crnu rupu.

## Pokretanje

Potrebno: CMake 3.16 ili noviji i C/C++ kompajler.
GLFW i glad se nalaze u folderu 'external' i grade se zajedno sa projektom, pa ništa ne treba zasebno instalirati.

Iz terminala, u glavnom folderu projekta kuca se sledeće:

```
cmake -S . -B build
cmake --build build
./build/gravity_slingshot
```

Na Windows-u se program nalazi u `build/Debug/gravity_slingshot.exe` (ili samo `build/`, zavisno od generatora).

Može i preko CLion-a: File -> Open -> glavni folder projekta, pa Run (cilj `gravity_slingshot`).

Šejderi se učitavaju iz foldera `shaders`, čiju putanju CMake upisuje pri konfigurisanju, pa projekat treba konfigurisati na računaru na kom se pokreće.

Testirano na macOS-u (Apple Silicon).

## Kontrole
| Šta | Kako |
|---|---|
| Nišanjenje i lansiranje | pritisni levi taster miša bilo gde, povuci u suprotnom smeru od željenog i pusti |
| Vraćanje sonde na početak | R |
| Izlaz | Escape |

Tačkice pri nišanjenju pokazuju smer i jačinu lansiranja. Sonda se vraća na početak kada udari u planetu ili ode dovoljno daleko od ekrana.
Pogodak crne rupe donosi jedan poen (broj poena, tj. Score, se može videti u naslovu prozora) i novi nivo sa jednom planetom više, od 3 planete do najviše njih 10. 
Moguće je ići samo sa nižeg nivoa na viši, odnosno ne postoje penali ukoliko na datom nivou sonda ne uđe u crnu rupu.

## Šta je implementirano i kojim tehnikama

**Crtanje preko celog ekrana i proceduralna grafika**
- Pravougaonik od dva trougla (VAO, VBO, EBO) prekriva prozor. Cela scena se crta u fragment šejderu `background.frag`.
- Zvezdano nebo: ekran se deli na ćelije, u svakoj je zvezda na pseudoslučajnom mestu (hash funkcija), a sjaj zvezde treperi kroz vreme (uniform `uTime`).
- Planete: krug kao skup piksela bližih centru od poluprečnika. Senčenje kao kod lopte, normala se računa iz jednačine sfere, a osvetljenost je skalarni proizvod normale i smera svetla.
- Podaci o planetama, sondi i nišanu šalju se iz C++ koda kao uniformi (uključujući nizove uniforma).
  
**Crtanje u teksturu i efekti preko cele slike**
- Scena se crta u teksturu preko framebuffer-a, a zatim drugim šejderom (`screen.frag`) na ekran.
- Gravitaciono sočivo: oko crne rupe svaki piksel čita boju sa pomerenog mesta, po formuli r' = r − E^2/r, pa se slika iza rupe krivi u lukove.
- Sjaj: svetli delovi slike (prag osvetljenosti) zamućuju se Gausovim jezgrom 7x7 sa razmakom između uzoraka i dodaju se na originalnu sliku.


**Kretanje i fizika**
- Kretanje zavisi od proteklog vremena između frejmova (delta time), ograničenog na 0,05s.
- Njutnova gravitacija svih planeta i crne rupe (masa planeta srazmerna kvadratu poluprečnika).
- Integracija u koraku, polovina promene brzine pre pomeranja, pomeranje, druga polovina posle (tačnije od klasičnog Ojlera).

**Čestice**
- Trag iza sonde: kružni niz tačaka u VBO-u koji se svaki frejm osvežava
- Veličina, boja i providnost tačke zavise od njene starosti, providnost se meša sa pozadinom.

**Sonda kao slika**
- Slika broda se učitava iz PNG fajla (`stb_image`) u teksturu.
- Crta se na pravougaoniku koji vertex šejder `probe.vert` smanjuje, okreće matricom rotacije i pomera na mesto sonde; ugao je smer brzine (`atan2`), a pri nišanjenju smer nišana.
- Providni delovi slike se mešaju sa pozadinom (blending). Za sudare se sonda i dalje računa kao krug.

**Pravila igre i organizacija koda**
- Sudari krug-krug (sonda-planeta, sonda-crna rupa), izlazak van ekrana, poeni i nivoi.
- Kod je podeljen po zaduženjima:
    - `main.cpp`: prozor i glavna petlja
    - `game.h/.cpp`: stanje igre, unos mišem i tastaturom, pravila
    - `physics.h/.cpp`: gravitacija, pomeranje sonde, sudari
    - `rendering.h/.cpp`: tekstura, framebuffer, slanje uniforma i crtanje
    - `constants.h`: podesive konstante
    - `shaders/`: `fullscreen.vert`, `background.frag` (scena), `screen.frag` (sočivo i sjaj), `trail.vert` i `trail.frag` (trag), `probe.vert` i `probe.frag` (sonda)
    - `assets/`: slika broda

## Šta je preuzeto

- GLFW i glad (`external/`), kao na vežbama
- `src/opengl.h` i `src/opengl.cpp`: pomoćne funkcije sa vežbi (učitavanje i kompajliranje šejdera, pravougaonik preko ekrana), uz manje izmene
- Hash funkcija `random` u `background.frag` je poznata formula `fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453)`.
- Slika broda: Kenney, „Space Shooter Redux“ (https://kenney.nl/assets/space-shooter-redux), licenca CC0.
- `stb_image.h` (`external/stb/`), za učitavanje slike, kao na vežbama.
- Nije korišćen zvuk.

## Video

Demonstracija: https://drive.google.com/file/d/1uxNp-FwwC1Ul1MzwhRtGy18sQ8nqaLPh/view?usp=sharing