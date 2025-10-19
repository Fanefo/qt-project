# CitySim — Smart City Simulator

CitySim este o aplicație desktop interactivă (Qt Quick + C++) care simulează traficul urban și permite vizualizarea, ajustarea și exportul datelor despre vehicule într-un oraș virtual.

## Ce face proiectul?

- Simulează vehicule care apar, circulă și dispar pe o hartă stilizată (canvas 2D).
- Permite ajustarea parametrilor de simulare: probabilitate de spawn, viteză, etc.
- Afișează în timp real numărul de vehicule și evoluția acestuia (grafic istoric).
- Permite salvarea și încărcarea scenariilor (JSON) și exportul istoricului în CSV.
- Interfață modernă, complet reactivă, cu controale pentru start/stop/reset și parametri.

## Tehnologii folosite

- Qt 6 (Qt Quick/QML, Qt Core, Qt QML)
- C++17
- CMake

## Structură proiect

- `src/` — cod sursă C++ (simulator, main.cpp)
- `qml/` — interfață QML (UI, canvas, controale)
- `CMakeLists.txt` — configurare build
- `README.md` — acest fișier

## Cum compilezi și rulezi (Windows, PowerShell)

1. Instalează Qt 6.x (ex: 6.6.2) și CMake. Asigură-te că ai Visual Studio sau MinGW pentru C++.
2. Deschide PowerShell în folderul proiectului.
3. Rulează:

```powershell
mkdir build; cd build
# Înlocuiește calea cu cea corectă pentru Qt dacă e nevoie
cmake -G "Ninja" -DCMAKE_PREFIX_PATH="C:/Qt/6.6.2/msvc2019_64/lib/cmake" ..
cmake --build . --config Release
# rulează aplicația
.\Release\CitySim.exe
```

## Funcționalități principale

- Simulare trafic cu vehicule animate
- Parametri ajustabili (spawnProbability, speedFactor)
- Grafic istoric live (număr vehicule)
- Salvare/încărcare scenariu (JSON)
- Export istoric (CSV)

## Exemplu de utilizare

1. Apasă Start pentru a porni simularea.
2. Ajustează parametrii cu sliderele din dreapta.
3. Salvează/încarcă scenarii sau exportă istoricul cu butoanele dedicate.

## Pentru GitHub

- Codul este modular, ușor de extins (vezi TODO în surse pentru idei de extindere).
- Accept PR-uri pentru noi funcționalități (ex: simulare senzori, UI avansat, integrare cu baze de date).

---

Proiect realizat pentru concursuri și portofoliu C++/Qt. Pentru întrebări sau contribuții, deschide un issue sau PR!
