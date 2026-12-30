# Autobus 3D

Simulacija vožnje autobusa iz perspektive vozača u C++17 i OpenGL-u 3.3. Autobus automatski obilazi 10 stanica, a igrač upravlja pogledom, ulaskom i izlaskom putnika te ulaskom kontrolora.

## Pokretanje na Ubuntu 24.04 x86-64

U korijenu projekta pokreni sljedeće komande. Prvu preskoči ako su zavisnosti već instalirane.

```sh
sudo apt install build-essential cmake libgl-dev libglew-dev libglfw3-dev zlib1g libminizip1t64 libpugixml1v5
cmake -S . -B build
cmake --build build -j 4
./build/Autobus3D
```

U CLionu otvori korijen projekta i pokreni cilj `Autobus3D`.

## Komande

| Komanda | Radnja |
|---|---|
| Miš / R | Pomjeranje / vraćanje pogleda |
| Lijevi / desni klik | Ulazak / izlazak putnika |
| K | Ulazak kontrolora |
| 1 / 2 | Uključi / isključi test dubine |
| 3 / 4 | Uključi / isključi odstranjivanje naličja |
| Esc | Izlaz |

Putnici prolaze jedan po jedan dok su vrata otvorena. Ako je kontrolor u autobusu, prvo mora izaći na sljedećoj stanici.
