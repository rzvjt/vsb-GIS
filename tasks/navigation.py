from __future__ import annotations

import heapq
import math

import matplotlib.pyplot as plt

from utils import osm

ROAD_KINDS = {"primary", "secondary", "residential"}
ROAD_STYLES = {"primary": ("tab:purple", 2.0), "secondary": ("tab:orange", 1.5), "residential": ("tab:gray", 0.8)}

Graph = dict[int, list[tuple[int, float]]]


def distance_m(a: osm.Node, b: osm.Node) -> float:
    r = 6_371_000.0
    p1, p2 = math.radians(a.lat), math.radians(b.lat)
    dp, dl = p2 - p1, math.radians(b.lon - a.lon)
    h = math.sin(dp / 2) ** 2 + math.cos(p1) * math.cos(p2) * math.sin(dl / 2) ** 2
    return 2 * r * math.asin(math.sqrt(h))


def build_graph(nodes: dict[int, osm.Node], roads: list[osm.Way]) -> Graph:
    # Every pair of consecutive nodes in a road is an edge weighted by its length in
    # metres. Roads that cross share a node id, which is what connects them into one
    # network. Edges go both ways: one-way streets are ignored.
    graph: Graph = {}
    for road in roads:
        for a, b in zip(road.node_refs, road.node_refs[1:]):
            d = distance_m(nodes[a], nodes[b])
            graph.setdefault(a, []).append((b, d))
            graph.setdefault(b, []).append((a, d))
    return graph


def dijkstra(graph: Graph, start: int, goal: int) -> tuple[list[int], float]:
    # Nodes are settled in order of their distance from start, using a priority queue.
    # The first time a node leaves the queue its distance is final, because every
    # other way to reach it goes through a node that is at least as far away. Each
    # node remembers the neighbour it was reached from, and the path is rebuilt by
    # following those links back from goal. Queue entries that are outdated (a
    # shorter distance was found after they were pushed) are skipped.
    dist = {start: 0.0}
    prev: dict[int, int] = {}
    queue = [(0.0, start)]

    while queue:
        d, node = heapq.heappop(queue)
        if node == goal:
            break
        if d > dist[node]:
            continue
        for neighbour, w in graph.get(node, []):
            nd = d + w
            if nd < dist.get(neighbour, math.inf):
                dist[neighbour] = nd
                prev[neighbour] = node
                heapq.heappush(queue, (nd, neighbour))

    if goal not in dist:
        return [], math.inf
    path = [goal]
    while path[-1] != start:
        path.append(prev[path[-1]])
    return path[::-1], dist[goal]


def nearest_graph_node(nodes: dict[int, osm.Node], graph: Graph, lat: float, lon: float) -> int:
    target = osm.Node(0, lat, lon)
    return min(graph, key=lambda i: distance_m(nodes[i], target))


def main() -> None:
    nodes, ways = osm.load()
    roads = [r for r in osm.roads(ways, ROAD_KINDS) if len(r.node_refs) >= 2]
    graph = build_graph(nodes, roads)

    fei = next(w for w in ways if w.tags.get("alt_name") == "FEI")
    fei_lat = sum(nodes[r].lat for r in fei.node_refs) / len(fei.node_refs)
    fei_lon = sum(nodes[r].lon for r in fei.node_refs) / len(fei.node_refs)
    start = nearest_graph_node(nodes, graph, fei_lat, fei_lon)

    polska = {r for w in ways if w.tags.get("name") == "Polská" for r in w.node_refs}
    vietnamska = {r for w in ways if w.tags.get("name") == "Vietnamská" for r in w.node_refs}
    goal = next(iter(polska & vietnamska))

    path, length = dijkstra(graph, start, goal)
    print(f"graph: {len(graph)} nodes, start {start}, goal {goal}")
    print(f"path: {len(path)} nodes, {length:.0f} m")

    xy = osm.local_xy(nodes)
    fig, ax = plt.subplots(figsize=(10, 10))
    for kind, (color, width) in ROAD_STYLES.items():
        for i, road in enumerate(r for r in roads if r.tags["highway"] == kind):
            xs, ys = zip(*(xy[n] for n in road.node_refs))
            ax.plot(xs, ys, color=color, linewidth=width, alpha=0.6, label=kind if i == 0 else None)

    if path:
        xs, ys = zip(*(xy[n] for n in path))
        ax.plot(xs, ys, color="tab:red", linewidth=3.5, zorder=3, label=f"route ({length:.0f} m)")
    for node, label, color in [(start, "start: FEI", "tab:green"), (goal, "goal: Polská x Vietnamská", "tab:blue")]:
        ax.scatter(*xy[node], s=80, color=color, edgecolors="white", zorder=4, label=label)

    ax.legend(loc="upper right")
    ax.set_aspect("equal")
    ax.set_axis_off()
    out = osm.RESULTS_DIR / "navigation"
    out.mkdir(parents=True, exist_ok=True)
    fig.savefig(out / "route.png", dpi=150, bbox_inches="tight")
    plt.show()


if __name__ == "__main__":
    main()
