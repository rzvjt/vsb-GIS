import matplotlib.pyplot as plt

from utils import osm

ROAD_COLORS = {"residential": "tab:gray", "secondary": "tab:orange"}


def main() -> None:
    nodes, ways = osm.load()
    xy = osm.local_xy(nodes)
    stops = osm.stops(nodes)
    print(f"{len(nodes)} nodes, {len(ways)} ways, {len(stops)} stops")

    fig, ax = plt.subplots(figsize=(10, 10))

    for kind, color in ROAD_COLORS.items():
        roads = [r for r in osm.roads(ways, {kind}) if len(r.node_refs) >= 2]
        print(f"{kind}: {len(roads)} ways")
        for i, road in enumerate(roads):
            xs, ys = zip(*(xy[r] for r in road.node_refs))
            ax.plot(xs, ys, color=color, linewidth=2 if kind == "secondary" else 1,
                    label=kind if i == 0 else None)

    ax.scatter([xy[s.id][0] for s in stops], [xy[s.id][1] for s in stops],
               s=30, facecolors="tab:blue", edgecolors="white", zorder=3, label="stop")

    ax.legend(loc="upper right")
    ax.set_aspect("equal")
    ax.set_axis_off()
    out = osm.RESULTS_DIR / "osm_map"
    out.mkdir(parents=True, exist_ok=True)
    fig.savefig(out / "map.png", dpi=150, bbox_inches="tight")
    plt.show()


if __name__ == "__main__":
    main()
