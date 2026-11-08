# Mechanics

An Appeal module project.

## Development status

This repository was separated from the Appeal beta development tree. Its build and installer configuration will be modernized before the first standalone release.

Generated binaries and intermediate objects are intentionally excluded from version control.

## Default mechanics plugins

These are separate local Git projects beneath this module, each with its own
Makefile, manifest, installer, tests, and documentation:

| Plugin | Ground movement | Height | Additional controls |
| --- | --- | --- | --- |
| [Appeal_Default_2D_Side_Scrolling_Mechanics](Appeal_Default_2D_Side_Scrolling_Mechanics/README.md) | X | Y | Left, right, stop |
| [Appeal_Default_2D_Top_Down_Mechanics](Appeal_Default_2D_Top_Down_Mechanics/README.md) | X/Y | Z | Four directions, capped diagonals, retained facing |
| [Appeal_Default_3D_Mechanics](Appeal_Default_3D_Mechanics/README.md) | X/Z relative to yaw | Y | Forward/backward, strafing, turning, looking |

All include standing, walking, running, jumping, duck-standing, and duck-walking,
with argument-free digital actions and one-integer analog actions (-100..100).
Input handles device mapping and dead zones. Players and NPCs use the same API.

The checkout selects the side-scrolling default in Setup/Config. Choose another
default there, or register more slots with Add_Plugin and assign entities with
Use. See [the HTML API](Docs/Mechanics.html) for module commands and shared globals.
The plugins simulate flat-ground movement; World/collision/Graphics integration
and transferring state across plugin switches remain future work.

