# Level file schema

Level files are `levels/act1.json` to `levels/act5.json`. Each file holds the missions of one act.

The parser (`engine/Json`) accepts objects, arrays, ints, strings, bools and null. It does not accept floats, unicode escapes or comments. Parse errors report the position.

## Fields

### Level

| Field | Type | Meaning |
|---|---|---|
| `id` | string | Mission number, for example `"2.2"`. |
| `title` | string | Mission title shown in the campaign map. |
| `kind` | string | Mission kind: `"representation"`, `"selection"`, `"route"`, `"order"`, `"assign"` or `"flow"`. |
| `algorithm` | string | Algorithm name, for example `"bellman_ford"`. |
| `directed` | bool | `true` if edges are one-way. |
| `source` | int | Start vertex id. |
| `target` | int | Goal vertex id. Used by route missions. |
| `mistakePenalty` | int | Heat or mistake cost of one wrong choice. |
| `expectedCost` | int | Reference cost, used only as a cross-check. The engine computes the reference at load and must match it. |
| `vertices` | array | List of vertex objects. |
| `edges` | array | List of edge objects. |

### Vertex

| Field | Type | Meaning |
|---|---|---|
| `id` | int | Dense id from 0. Index into the vertex array. |
| `label` | string | Name shown on the canvas. |
| `x` | int | Fixed x coordinate on the canvas. |
| `y` | int | Fixed y coordinate on the canvas. |

### Edge

| Field | Type | Meaning |
|---|---|---|
| `id` | int | Dense id from 0. Index into the edge array. |
| `from` | int | Start vertex id. |
| `to` | int | End vertex id. |
| `weight` | int | Travel cost. Used by Dijkstra, Bellman–Ford, Kruskal and Prim. May be negative for Bellman–Ford. |
| `capacity` | int | Maximum flow. Used only by Edmonds–Karp. Use `0` in other missions. |

## Rules

- Vertex and edge ids are dense integers starting at 0, in array order.
- For undirected levels (`"directed": false`), each edge appears once in the file and is added to both endpoints' adjacency lists by the loader.
- `expectedCost` is a test cross-check only.
- Adding a level means adding a JSON entry. No code change is needed.

## Sample level

This is a small directed graph with one negative edge and no negative cycle. The shortest path from 0 to 5 is 0 → 1 → 3 → 5, with cost 4 + (−2) + 4 = 6.

```json
{
  "id": "2.2",
  "title": "Toll Trap",
  "kind": "route",
  "algorithm": "bellman_ford",
  "directed": true,
  "source": 0,
  "target": 5,
  "mistakePenalty": 1,
  "expectedCost": 6,
  "vertices": [
    { "id": 0, "label": "Vault",    "x": 100, "y": 200 },
    { "id": 1, "label": "Market",   "x": 250, "y": 120 },
    { "id": 2, "label": "Docks",    "x": 250, "y": 300 },
    { "id": 3, "label": "Harbor",   "x": 400, "y": 200 },
    { "id": 4, "label": "Pier",     "x": 400, "y": 340 },
    { "id": 5, "label": "Airfield", "x": 550, "y": 200 }
  ],
  "edges": [
    { "id": 0, "from": 0, "to": 1, "weight": 4,  "capacity": 0 },
    { "id": 1, "from": 0, "to": 2, "weight": 5,  "capacity": 0 },
    { "id": 2, "from": 1, "to": 3, "weight": -2, "capacity": 0 },
    { "id": 3, "from": 2, "to": 3, "weight": 3,  "capacity": 0 },
    { "id": 4, "from": 2, "to": 4, "weight": 2,  "capacity": 0 },
    { "id": 5, "from": 3, "to": 5, "weight": 4,  "capacity": 0 },
    { "id": 6, "from": 4, "to": 5, "weight": 6,  "capacity": 0 }
  ]
}
```