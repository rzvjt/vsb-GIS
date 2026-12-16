# Geographis Information Systems

GIS course tasks. The C++ tasks use OpenCV on LIDAR data of Karviná. The Python tasks use an
OpenStreetMap extract of Ostrava-Poruba.

| # | Task | What it does |
|---|------|--------------|
| 1 | [min_max](tasks/min_max.cpp) | Read the binary LIDAR file and find min/max of x, y, z |
| 2 | [heightmap](tasks/heightmap.cpp) | Average height per 1 m pixel, normalized to a 0–255 grayscale image |
| 3 | [morphology](tasks/morphology.cpp) | Canny edges, then your own binarize, dilate and erode to close building outlines |
| 4 | [flood_fill](tasks/flood_fill.cpp) | Click a building to flood-fill it with a color |
| 5 | [return_layers](tasks/return_layers.cpp) | One heightmap per LIDAR return type (`l_type` 0, 1, 2) |
| 6 | [map_overlay](tasks/map_overlay.cpp) + [.html](tasks/map_overlay.html) | Convert the bounding box from S-JTSK to WGS84 with PROJ and overlay the heightmap on a Leaflet map |
| 7 | [osm_map](tasks/osm_map.py) | Draw public transport stops and secondary/residential roads from OSM |
| 8 | [navigation](tasks/navigation.py) | Dijkstra route from FEI to the Polská × Vietnamská crossing |

## Layout

```
tasks/      one program per task (C++ or Python), plus the Leaflet page for map_overlay
utils/      shared code: lidar, morphology, flood_fill, display (C++), osm (Python)
data/       pt000023.bin (LIDAR), poruba.osm
results/    output images, one folder per task
```

## C++

Requires OpenCV 4. `map_overlay` also needs PROJ (`sudo dnf install proj-devel`) and is skipped if it's missing.

```sh
cmake -S . -B build
cmake --build build -j
./build/min_max
./build/heightmap [file.bin]
```

The programs read `data/pt000023.bin` (or the file given as the first argument) and write to
`results/<task>/`. Both paths are absolute, set by CMake, so the programs can run from any folder.

Expected `min_max` output:

```
min x: -453462.187500, max x: -452927.250000
min y: -1101354.750000, max y: -1100794.750000
min z: 219.990005, max z: 260.131989
```

The windows close with `q` or Esc. In `flood_fill`, `s` saves the result.

`map_overlay` prints the corner coordinates. Paste them into
[tasks/map_overlay.html](tasks/map_overlay.html) and open the page in a browser.

## Python

```sh
python3 -m venv .venv && . .venv/bin/activate
pip install -r requirements.txt
python -m tasks.osm_map
python -m tasks.navigation
```

## Data

Both data files are in the repo, so nothing needs to be downloaded.

`pt000023.bin` holds about 4.05 M records of `{float x, y, z; int l_type}` (16 bytes each).
x and y are S-JTSK, so always negative, with x > y. z is the height above sea level in metres.
`l_type` is the return number: 0 first return, 1 vegetation, 2 ground under vegetation.

At 65 MB the file is above GitHub's 50 MB warning limit but below the 100 MB hard limit.

`poruba.osm` (11 MB) is an OpenStreetMap XML extract of Ostrava-Poruba. `<node>` elements
carry `lat`/`lon` and `<tag k v>`. `<way>` elements list their nodes as `<nd ref>`, and their
road class is the `highway` tag. Public transport stops are nodes tagged
`public_transport=stop_position`.
