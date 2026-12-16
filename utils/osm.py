from __future__ import annotations

import math
import xml.etree.ElementTree as ET
from dataclasses import dataclass, field
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OSM_FILE = ROOT / "data" / "poruba.osm"
RESULTS_DIR = ROOT / "results"


@dataclass
class Node:
    id: int
    lat: float
    lon: float
    tags: dict[str, str] = field(default_factory=dict)


@dataclass
class Way:
    id: int
    node_refs: list[int]
    tags: dict[str, str] = field(default_factory=dict)


def _tags(element: ET.Element) -> dict[str, str]:
    return {t.get("k"): t.get("v") for t in element.iter("tag")}


def load(path: Path = OSM_FILE) -> tuple[dict[int, Node], list[Way]]:
    root = ET.parse(path).getroot()

    nodes = {
        int(n.get("id")): Node(int(n.get("id")), float(n.get("lat")), float(n.get("lon")), _tags(n))
        for n in root.iter("node")
    }
    # A way can reference nodes outside the extract's bounds that the file doesn't
    # contain; those references are dropped so every ref resolves to a node.
    ways = [
        Way(int(w.get("id")), [r for nd in w.iter("nd") if (r := int(nd.get("ref"))) in nodes], _tags(w))
        for w in root.iter("way")
    ]
    return nodes, ways


def local_xy(nodes: dict[int, Node]) -> dict[int, tuple[float, float]]:
    # The area is a few km across, so lat/lon can be drawn as a flat plane shifted to the
    # first node, with degrees converted to metres:
    # - 111,320 m is one degree of longitude at the equator (2*pi * 6,378,137 m / 360).
    #   Meridians converge towards the poles, so it shrinks by cos(latitude): about
    #   71.9 km here. Without it the map would be stretched about 1.5x horizontally.
    # - 110,574 m is one degree of latitude at the equator. Earth's flattening makes it
    #   about 111,225 m at Poruba's 49.8 deg N; the 0.6% difference doesn't show in a map.
    origin = next(iter(nodes.values()))
    kx = 111_320.0 * math.cos(math.radians(origin.lat))
    ky = 110_574.0
    return {i: ((n.lon - origin.lon) * kx, (n.lat - origin.lat) * ky) for i, n in nodes.items()}


def stops(nodes: dict[int, Node]) -> list[Node]:
    return [n for n in nodes.values() if n.tags.get("public_transport") == "stop_position"]


def roads(ways: list[Way], kinds: set[str]) -> list[Way]:
    return [w for w in ways if w.tags.get("highway") in kinds]
