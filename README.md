# Geographic Information Systems

GIS exercises in two parts. The first works with LIDAR data of Karviná in C++17 with OpenCV 4 and PROJ: heightmaps, morphology, object selection and a map overlay. The second works with OpenStreetMap vector data of Ostrava-Poruba in Python: drawing a map and finding a route. The algorithms are written by hand; the libraries are used for loading, displaying and coordinate transforms.

## Structure

| Folder | Contents |
| --- | --- |
| [tasks/](tasks/) | One program per task, in C++ or Python |
| [utils/](utils/) | Code shared between tasks: the `gis_utils` C++ library and the `osm` Python module |
| [data/](data/) | Input data: LIDAR points (`pt000023.bin`) and an OpenStreetMap extract (`poruba.osm`) |
| [results/](results/) | Output images saved by the tasks |

## Requirements (Fedora)

```sh
sudo dnf install gcc-c++ cmake opencv-devel proj-devel
python3 -m venv .venv
.venv/bin/pip install -r requirements.txt
```

## Building and running

```sh
cmake -S . -B build             # configure (Release by default)
cmake --build build -j          # build every C++ task
./build/heightmap               # run one of them
.venv/bin/python -m tasks.navigation
```

The C++ tasks open OpenCV windows; press `q` or Esc to exit. Every image shown is also saved to `results/<task>/`. The images below come from there.

## Tasks

### Coordinate ranges

Program: [`min_max`](tasks/min_max.cpp). Minimum and maximum of x, y and z over all 4 million LIDAR points, in a single pass over the binary file.

```
min x: -453462.187500, max x: -452927.250000
min y: -1101354.750000, max y: -1100794.750000
min z: 219.990005, max z: 260.131989
```

### Heightmap

Program: [`heightmap`](tasks/heightmap.cpp). One pixel per square metre, set to the average height of the points that fall into it and scaled to 0–255.

| heightmap |
| :---: |
| ![heightmap](results/heightmap/heightmap.png) |

### Dilation and erosion

Program: [`morphology`](tasks/morphology.cpp). Canny edges of the heightmap, binarized, then closed with a hand-written 3x3 dilation followed by erosion.

| edges | edges dilate erode |
| :---: | :---: |
| ![edges](results/morphology/edges.png) | ![edges dilate erode](results/morphology/edges_dilate_erode.png) |

### Flood fill

Program: [`flood_fill`](tasks/flood_fill.cpp). Clicking a building fills its area in the closed edge map with a random color. The fill uses an explicit stack instead of recursion; `s` saves the result.

| filled |
| :---: |
| ![filled](results/flood_fill/filled.png) |

### Return layers

Program: [`return_layers`](tasks/return_layers.cpp). One heightmap per LIDAR return: the first return, returns from vegetation and the ground under vegetation, each scaled to its own height range.

| first return | vegetation | ground under vegetation |
| :---: | :---: | :---: |
| ![first return](results/return_layers/0_first_return.png) | ![vegetation](results/return_layers/1_vegetation.png) | ![ground under vegetation](results/return_layers/2_ground_under_vegetation.png) |

### Map overlay

Program: [`map_overlay`](tasks/map_overlay.cpp). Transforms the bounding box of the data from S-JTSK to WGS84 with PROJ. The resulting corners place the north-up heightmap on an OpenStreetMap base map in [`map_overlay.html`](tasks/map_overlay.html), using Leaflet's `ImageOverlay`.

| heightmap north up |
| :---: |
| ![heightmap north up](results/map_overlay/heightmap_north_up.png) |

### OpenStreetMap map

Program: [`osm_map`](tasks/osm_map.py). Parses the OSM XML and draws the secondary and residential roads and the public transport stops of Poruba.

| map |
| :---: |
| ![map](results/osm_map/map.png) |

### Navigation

Program: [`navigation`](tasks/navigation.py). Dijkstra's shortest path over the primary, secondary and residential roads, from FEI to the crossing of Polská and Vietnamská.

| route |
| :---: |
| ![route](results/navigation/route.png) |
