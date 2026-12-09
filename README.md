# Solar System and Desert Island Explorer
An interactive computer graphics project featuring two connected scenes: a 3D solar system simulation and an explorable desert island environment. Users can navigate the solar system, focus on individual planets, and transition from Earth to the island scene, which features procedural terrain, an animated ocean, and a dynamic day/night cycle.

**Author**: Ciaran Heaney

## Compilation and Execution
Compile with `make`, then run the executable with `./exe`. Quit the application by pressing `Q`.

## Controls

### Global Controls

| Key | Action |
|---|---|
| `Enter` | Switch between the Solar System and Island scenes |
| `Q` | Quit the application |

**Note:** To enter the Island scene, Earth must be focused in the Solar System. Then, returning to the Solar System focuses Earth.

### Solar System Scene

| Key | Action |
|---|---|
| `Left / Right Arrow` | Rotate the camera around the solar system or focused planet |
| `Up / Down Arrow` | Adjust the camera's viewing angle |
| `<` (comma) | Zoom in |
| `>` (period) | Zoom out |
| `0` | Focus the Sun |
| `3` | Focus Earth |
| `1-9` | Focus an individual planet or the moon (depends on number) |
| `Space` | Pause or resume planetary orbits and rotations |
| `R` | Reset the solar system view and restart planetary motion |

**Scene transition:** Focus Earth with `3`, then press `Enter` to enter the Island scene.

### Island Scene

The Island scene has two camera modes: **Walk** and **Fly**. The scene starts in Walk mode.

#### Walk Mode

| Key | Action |
|---|---|
| `W` / `A` / `S` / `D` | Move forward / left / backward / right |
| `Arrow keys` | Look left / right / up / down |
| `V` | Switch to Fly mode |
| `R` | Reset the walking view to its starting position |

The walking view stays at a fixed height above the terrain as you move.

#### Fly Mode

| Key | Action |
|---|---|
| `W` / `A` / `S` / `D` | Move forward / left / backward / right |
| `Arrow keys` | Look left / right / up / down |
| `Space` / `Left Shift` | Move upward / downward |
| `V` | Switch to Walk mode |
| `R` | Reset the flying view to its starting position |

#### Day/Night Cycle Controls

| Key | Action |
|---|---|
| `P` | Pause or resume the day/night cycle |
| `T` | Advance the time of day by 3 hours |

The day/night cycle runs independently of the camera controls. <br>
The ocean animation continues while the day/night cycle is paused.
