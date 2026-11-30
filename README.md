# Ecosystem Simulation

My take on the ecosystem simulation assignment. It's a C++20 console app: plants, herbivores and carnivores on a 2D grid, and after every tick it prints how many of each are alive.

```
Starting population
Tick 0 | Plants: 200 | Herbivores: 20 | Carnivores: 5

======================================
Tick 1 | Plants: 191 | Herbivores: 20 | Carnivores: 6
Tick 2 | Plants: 185 | Herbivores: 20 | Carnivores: 6
...
Tick 100 | Plants: 275 | Herbivores: 15 | Carnivores: 14
======================================

Population after the simulation finishes
Tick 100 | Plants: 275 | Herbivores: 15 | Carnivores: 14
```

## How to run

You need CMake (3.25+, or 4.x for the VS 2026 generator) and a C++20 compiler. I wrote it in Visual Studio 2026, but it also builds with GCC/Clang.

**On Windows**, there are two batch files in the root:

```bat
GenerateSolutionVS2026_64.bat
BuildSolutionVS2026_64.bat Release
build\Ecosystem\Release\Ecosystem.exe
```

### Config

All the rules live in `Config.json`, which gets copied next to the exe on build. By default it looks in the working directory first and then next to the exe, so the commands above work from the repo root. You can also pass a different file as an argument:

```sh
Ecosystem my_config.json
```

If the file is missing or broken, it prints a warning and runs with the defaults. Any key you leave out also falls back to its default.

Most of the keys are named after the rules in the assignment (`EnergyGain`, `ReproduceAt`, `EatGain`, `ChildEnergy`, etc.). A few I added myself:

- `World` → grid size and how many of each type to spawn at the start
- `Plant.MaxPerCell` → cap on plants per cell (more on that below)
- `Herbivore/Carnivore.MoveDistance` → how far they move each tick
- `Carnivore.MinEnergyToReproduce` → explained below
- `Simulation.Ticks` and `Simulation.Seed` → same seed + same config = same run every time, which made debugging a lot easier

I also clamp the obvious bad values (like a 0x0 grid or negative counts). It's not bulletproof, though: absurdly large values (a 100000x100000 grid, say) or negative energy rates aren't guarded against.

## Design decisions and assumptions

The assignment left a lot open, so here's what I went with and why.

**The grid**\
It's bounded and doesn't wrap around. At the edge, animals just can't pick a cell outside the grid. Any number of animals can share a cell.

**Movement**\
Moves are random. Animals don't go looking for food, since the task didn't ask for it and I wanted to keep it simple. I count diagonals as adjacent, so a herbivore picks one of its 8 neighbours. For carnivores I read "moves two cells away" literally: they always land exactly 2 steps away (one of up to 16 cells), never 1.

**Order within a tick**\
Plants update first, then herbivores, then carnivores, and the dead are removed at the end. That way, at each step the food has already updated and the eaters see the up-to-date state. I shuffle each group before updating it. Without that, whoever is first in the list always gets to eat first, which skews things over time.

Babies get added once their group has finished updating, so they don't act on the tick they're born. They can still get eaten that tick, though: a plant born this tick is fair game for herbivores, and the same goes for a herbivore and carnivores.

**Eating**\
An animal eats at most one thing per tick, on the cell it moves to.

**Dying**\
I check energy at the end of the update rather than the start. So if an animal drops to 0 but lands on food that same tick, it survives. Felt fairer, and the populations last a bit longer.

**Plant cap per cell**\
Not in the original rules. Without it the plants grow exponentially and the whole thing turns into a plant counter within a few dozen ticks. When a cell is full, a plant just doesn't reproduce and keeps its energy, so it'll reproduce as soon as there's room.

**Carnivore reproduction**\
I took "every 10 ticks" to mean every 10 ticks of the carnivore's own life, not global ticks 10, 20, 30... The starting carnivores get a random age so they don't all reproduce on the same tick. The parent keeps half its energy (rounded up) and the child gets the other half.

I added `MinEnergyToReproduce` because without it, a carnivore with 1 energy splits into 1 and 0, and the baby dies on its first tick. If you want the original rule exactly, feel free to set it to 0.

**Starting energy**\
The task doesn't say what animals start with. Herbivores start at 7, same as a newborn. Carnivores start at 30. Anything much lower and they usually starved before finding any herbivores.

## Code layout

- `Entity` - base class: position, energy, alive flag, `Update()`
- `Animal` - the shared animal logic (losing energy, random movement, starving)
- `Plant`, `Herbivore`, `Carnivore` - each one's `Update()` implements that entity's rules from the assignment (energy, moving, eating, reproducing, dying)
- `World` - the grid, storage, tick order, and the "is there food on this cell" lookups
- `Config` - rule structs + JSON loading (using [nlohmann/json](https://github.com/nlohmann/json), single header in `ThirdParty/`)

Entities don't hold pointers to each other. They only go through a few `World` functions (`EatPlantAt`, `SpawnHerbivore`, ...), which kept the rule code pretty small.

## Performance

Small tidbits:

- Each type is stored by value in its own `std::vector`, so there are no per-entity allocations.
- To check whether there's a plant or herbivore on a cell, I use per-cell index tables that get rebuilt once per phase. Eating is then a lookup instead of a scan over every plant.
- Dead entities only get flagged during the tick and are removed in one `erase_if` at the end. Babies are buffered and added after each phase. That way nothing gets resized while I'm iterating over it.

## If I had more time

- Smarter movement (herbivores heading toward plants, carnivores hunting)
- A simple ASCII view of the grid, so you can actually watch it
- Unit tests for the individual rules
- Tighter config validation (upper bounds on grid size and per-cell caps, no negative energy rates)