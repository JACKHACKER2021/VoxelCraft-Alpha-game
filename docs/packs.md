# Packs reference (3.0.3)

Packs (add-ons) live in `VoxelCraft/packs/<id>/` on the device. Enabled packs
apply top to bottom; where two packs set the same thing, the later one wins.
The built-in `default` pack holds the game's own content, so its files are the
best examples to copy. `packs/template/` in this repository is a starting
skeleton.

A world keeps a copy of the settings it was created with (`generator.json`,
`portals.json` in the world's folder), so editing a pack never breaks an old
save: changes apply to worlds created afterwards.

## manifest.json

```json
{"name": "My Pack", "description": "What it changes", "version": "1.0"}
```

## portals.json (new in 3.0.3)

Declares portal links: which portal block leads between which dimensions, and
the coordinate scale.

```json
{
  "links": [
    {"id": "nether", "portal_block": "portal", "frame": "obsidian",
     "a": "overworld", "b": "nether", "scale": 8}
  ]
}
```

- `id` - links merge across packs by id: a later link with the same id
  replaces the earlier one; `"enabled": false` switches a link off.
- `portal_block` - the block that fills the frame. A mod block works as
  `"namespace:id"`. The live see-through view and the seamless walk-through
  work for every block that has a link.
- `frame` - the block the frame is built from (informational today; building
  and lighting portals still uses the game's own portal shapes).
- `a`, `b` - the two dimensions, either way round. The engine knows
  `overworld`, `nether`, `void` and `celestial`; an unknown key gives a
  warning and the link stays inert, so a pack written for a future version is
  safe to load.
- `scale` - one block in `b` is this many blocks in `a` (Nether: 8; Crimson
  Void: 1).

The game always starts from its built-in links, so travel works even with the
default pack switched off.

## dimensions/overworld.json, dimensions/cornerstone.json (nether)

Keys replace the same keys from earlier packs (the whole `ores` list is one
key). New in 3.0.3: `add_ores` in `dimensions/overworld.json` APPENDS to the
merged ore list, so a pack can add an ore without copying every vanilla ore:

```json
{"add_ores": [{"block": "mymod:copper_ore", "veins": 8, "size": 6, "min_y": 0, "max_y": 64}]}
```

An ore whose block is unknown is skipped with a warning.

## biomes/*.json

One biome per file, merged by `id`. `"enabled": false` removes a biome that
came from an earlier pack.

## recipes/*.json

Recipes, smelting and fuels, merged by output. `"replace": true` starts the
book from scratch.

## Validation

The pack list shows a warning for: invalid json, an unknown block, an unknown
dimension in a portal link, a bad `scale`, a key a dimension file does not
know (a typo guard), and `add_ores` that is not a list. Warnings never stop a
world from loading; the offending piece is skipped.
