# Changelog

## Unreleased

### Added

- With SCISSORS: a round your target's armor held leaves no wound, and a
  lethal head shot's wound and push match the round instead of the health it
  took.
- Energy cells of Munitions, the Van Graff pack, the recharger weapons, Unique
  Uniques, the T6M laser cannon, the Fens Sheriff's Department and ExpandED-E
  take the energy model, so their lasers and plasma guns no longer deal the
  game's flat damage.
- The Creation Club sub-machine gun's 12.7mm round is ours.

### Fixed

- Armament's 7.62x51mm kit sets 7.62x51 and its 6.8mm kit 6.8 SPC; both had
  left the gun on 5.56.
- Guns Armament leaves without damage get it back: the Creation Club gyrojet
  revolvers, BFG and scavenger syringer, More Uniques' gauss, railway and
  harpoon guns, the Damn Apocalypse, Underground Hideout and America Rising 2
  copies of such guns, the Capital Wasteland Rock-It Launcher, and guns whose
  part loads nails, caps, bananas or special shells.

- Patch files cover compacted, ESL-flagged copies of 98 weapon plugins, whose
  guns, caliber parts and own rounds have other form IDs than the copies the
  files were written for. Those guns had kept the round their plugin gave
  them, and the plugins' own rounds had kept their damage and flight.
- The Browning Hi-Power fires 9x19: its patch file's first row was not read.

## 1.0.2

### Added

- Laser, plasma and fire damage on the caliber scale, after the lore: lasers
  are held by reflective metal, polymer plate and power armor, plasma goes
  through most armor, fire soaks through soft armor. Attachments and a laser
  musket's charge scale damage by energy; perks, criticals and difficulty no
  longer do. Power armor pieces wear under energy fire. A Molotov's burst burns
  on the same scale.
- Ammunition follows a loot overhaul. When one changes the game's own ammo
  lists, such as Damn Apocalypse, our lists and those of every round we added
  (Munitions, Armament and weapon mod rounds included) give counts scaled the
  same way, and our rounds join vendor and loot lists the way the overhaul built
  them, so they stay behind its scarcity instead of adding to it. Without an
  overhaul nothing changes.
- Patch files for More Uniques, the EBR-14 and Tumbajamba's Gunner Collection.
- Patch files can mark another mod's ammunition or projectile as laser,
  plasma or fire (`[[energy]]` rows), so its energy weapons take the energy
  model too.

### Fixed

- Ammunition works again with the ESL-flagged `Flying_BRICKS.esp`. Since 1.0.1
  its rounds were not matched to their calibers, so they lost Flying BRICKS
  damage; creatures, armor and weapon mods from ESL-flagged plugins were missed
  the same way.

## 1.0.1

### Changed

- `Flying_BRICKS.esp` is ESL-flagged and no longer takes a load-order slot. Its file
  name and form IDs are unchanged.

## 1.0.0

First release.

- The plugin holds only calibers a supported weapon fires. Other real calibers
  are listed in `docs/Calibers.md` as mapped but not shipped. A patch file row
  naming a caliber that is not shipped is logged and skipped.

- Per-caliber damage for conventional ammunition, independent of weapon mods,
  perks, criticals and difficulty, with blocking kept. Damage and armor
  penetration follow the energy a round keeps over the distance it flew.
- Armor levels 1 to 4 on worn armor, compared with NIJ ratings; head and limb
  rules, head explosions and limb removal by caliber. Clothing and hats are not
  armor; hand hits count as the arm. Ballistic Weave tiers show the armor level
  they give.
- Creatures read their own body as armor by hit zone, with anatomy-based limb
  multipliers in place of vanilla values that contradicted it.
- Power armor rule per piece by projectile energy, with piece wear.
- Real-world flight for every caliber: its own muzzle velocity, G1 air drag
  and true gravity. Shotguns fire a real pellet cone.
- Locational melee damage through the same limb and armor rules, by weapon
  class.
- New calibers as ammunition items, and a world ammunition list that brings our
  rounds to vendors and loot for the calibers loaded weapons fire (through
  RobCo Patcher).
- Compatibility with Munitions, Armament, BIBFX and Weapons of Fate: their
  ammunition is replaced by ours and their models are borrowed. Caliber Complex
  is incompatible and gives a warning after each load.
- Patch files for several hundred weapon mods in
  `F4SE/Plugins/Flying_BRICKS/Patches/`, one per mod, read only when that mod
  is loaded. Anyone can add one (format in `src/PatchFormat.h`).
- Settings in `Flying_BRICKS.toml` (`Mods_Config\Flying_BRICKS\`): damage model,
  force preset, player head shots, hit labels and hit log.
- Hooks chain behind another plugin's patch of the same game code (SCISSORS and
  others) instead of refusing.
- RobCo PALM's Item Spawner lists every Flying BRICKS round under All ammo.
