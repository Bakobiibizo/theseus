# Sprite transparency and draw order

The orthographic camera faces the XY plane from positive Z. Higher Z appears in front:

| Content | Z |
| --- | --- |
| Ship destruction | 22 |
| Impacts, assembly and other bursts | 20 |
| Player/enemy projectiles, lasers and charge glow | 12 |
| Engine exhaust | Ship Z + 5 (normally 10) |
| Mounted weapons | 7 |
| Ships | 5 |
| Salvage | 3 |
| Scrolling stars | -20 |
| Full-screen backdrop | -30 |

Stars are world geometry rather than HUD rectangles, so they cannot paint over ships or particles. HUD text, menus and the bomb flash remain screen overlays. Collision and targeting use the XY plane.

All weapon impacts, including lasers, use the 11-frame Missle Hit.png sequence. Destroy Ship.png remains the ship destruction animation.

Tools/audit_sprite_alpha.py checks all 37 shipped PNGs and every declared animation frame. All are RGBA; every foreground frame contains transparent pixels. T_PlanetBackground is intentionally opaque because it fills the screen. The audit writes Saved/Automation/sprite-alpha.json. Source pixels are unchanged.

Static and animated pixel sprites use texture alpha as the opacity mask; shield assets use translucent alpha, and laser charge uses additive radial opacity. Solid star pixels and the backdrop intentionally use opaque coverage. The rendered explosion regression checks transparent corners against a colored backing, while the laser-charge regression checks the compact glow and absence of a rectangular warning bar.

The title and pause menus show the complete keyboard/mouse map, including menu-only restart and quit restrictions.

Player weapon mounts rotate 180 degrees. Hull and equipped mounts share the same damage-flash visibility phase; empty or destroyed bays stay hidden, including when a pickup refreshes the loadout mid-flash.
