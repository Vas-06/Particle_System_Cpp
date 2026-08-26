# CPU Particle Simulation (Learning Project)

A small terminal-rendered particle simulation written in C++, built as a Data-Oriented Design exercise — applying Structure-of-Arrays layout, cache-friendly iteration, and reclaim-without-fragmentation techniques to something visible and simulated in real time, rather than a purely structural project.

This is a **basic/skeletal version** — the goal was internalizing the DOD update-loop pattern end to end (spawn → update → despawn → respawn) and actually *seeing* it run, not building a general-purpose particle engine.

## What it does

- Simulates a fixed-ish population of particles under constant gravity, each with a randomized initial velocity and a randomized lifetime.
- Stores particle state in parallel **Structure-of-Arrays** (`positions`, `velocity`, `life_time`) rather than an array-of-structs — every particle is just an index shared across all three arrays, with no per-particle object or wrapper struct.
- Integrates motion with basic Euler integration: velocity accumulates from gravity each frame (`velocity += gravity * dt`), then position accumulates from velocity (`position += velocity * dt`).
- Particles have a countdown lifetime; when it expires, the particle is removed and immediately replaced via a fresh respawn, keeping the system self-sustaining indefinitely.
- Dead particles are removed with **swap-and-pop** — swapping the dead slot with the last live element across all three arrays simultaneously, then shrinking — avoiding the O(n) shift cost of erasing from the middle of a vector.
- Renders live state each frame as an ASCII grid directly in the terminal, using ANSI escape codes to clear and redraw in place rather than scrolling.

## Concepts used

- Structure-of-Arrays (SoA) vs. Array-of-Structs — homogeneous particle data lives in separate contiguous arrays, keyed by index, instead of one array of per-particle objects.
- Swap-and-pop removal — O(1) deletion from an unordered collection by overwriting the removed element with the last one and shrinking, instead of shifting everything after it.
- The specific hazard of **mutating a container's size while iterating it** — a plain `for(i = 0; i < size; i++)` breaks when swap-and-pop can change what occupies index `i` mid-loop; fixed by only advancing the index when the current slot survives the pass, and rechecking the same index after a swap.
- Basic Euler integration — velocity from constant acceleration, position from velocity, both accumulated per-frame via `dt` (delta time), not recomputed from scratch each frame.
- `dt` as a single shared per-frame quantity, not per-object state — a conceptual mixup early on (conflating it with distance, and mistakenly vectorizing it per particle) that got corrected once the actual meaning clicked.
- Reusing memory rather than growing/shrinking a container repeatedly — swapping with `.back()` directly instead of `push_back`-then-immediately-`pop_back` to force a swap target.
- Minimal terminal rendering via ANSI escape sequences (`\033[2J\033[H`) to redraw a frame in place instead of scrolling output.

## What this builds on

Follows directly from an earlier custom pool allocator project — the underlying instinct (reserve once, reclaim without fragmentation, avoid per-object heap churn) carries over, though this project ended up solving reclaim via array indices and swap-and-pop rather than pointer-based free lists, since every particle here is homogeneous and doesn't need per-object type erasure the way the pool allocator did.

## Key takeaways

- The "aha" moment for SoA wasn't a performance number, it was realizing there's no `Particle` object at all — a particle's identity *is* just an index shared across independent arrays. Trying to reintroduce a wrapping struct or an explicit ID field was a step backward toward Array-of-Structs thinking, not a required piece of the design.
- The most damaging bug of the project came from `i++` living unconditionally in a `for` loop header while the array being iterated could shrink mid-loop via swap-and-pop. The bug didn't look like an off-by-one at first — it manifested as several particles mysteriously sharing identical velocity values, because whichever particle got swapped into a just-vacated slot was silently skipped for that entire frame's update, falling behind others by exactly one frame's `dt`.
- `dt` (delta time) is a single global "how much time passed this frame" value shared by everything in the simulation — not a per-particle quantity, and not the same thing as distance. Confusing the two led to compounding two growing quantities together and made velocity blow up unrealistically.
- Watching the simulation actually render — versus only reading raw velocity/position numbers in a terminal — surfaced problems that pure numeric inspection didn't make obvious, and made the payoff of getting the update loop correct tangible in a way prior structural-only projects hadn't been.

## Status

Core loop (spawn, gravity-driven motion, staggered lifetime-based despawn, respawn, ASCII visualization) is complete and stable. Not yet extended with things like spatial variation beyond initial velocity/lifetime randomization, particle-particle interaction, or anything beyond a single constant global force.
