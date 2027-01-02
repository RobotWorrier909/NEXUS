<div align="center">

<img src="https://raw.githubusercontent.com/RobotWorrier909/RobotWorrier909/main/assets/NEXUS%20Neon%20AI%20Workstation%20Library.png" alt="NEXUS — Beyond the conventional cursor" width="100%">

### REDSTONE MOTION LAB · A cursor is an interface. What if it could become an experience?

**NEXUS** is an experimental human–computer interaction project exploring a fluid, crystalline pointer shaped by movement, momentum, and context.

[Project vision](NEXUS_GitHub_Repository/README.md) · [Source code](NEXUS_GitHub_Repository/src) · [Build configuration](NEXUS_GitHub_Repository/CMakeLists.txt)

</div>

---

## The idea

Traditional pointers report position. NEXUS explores how a pointer might communicate motion.

The current prototype experiments with a chain of individual crystalline facets that follow the pointer with lag and momentum. The visual language combines translucent geometry, cyan highlights, and a blue-to-violet gradient.

> Not just a pointer. A presence in motion. Like a redstone signal, movement becomes a visible chain reaction.

## Prototype

| Area | Current implementation |
|---|---|
| Language | C++17 |
| UI framework | Qt 6 (Widgets, Gui, Core) |
| Build system | CMake |
| Rendering | QPainter with antialiasing and polygon facets |
| Motion | Timer-driven follower-chain simulation |
| Input | Pointer position sampled through Qt |
| Target environment | Linux desktop; compositor behaviour may vary |

This is an early visual prototype, not a complete system-wide cursor replacement. Wayland compositors can restrict global pointer observation, overlay behaviour, and native cursor integration.

## Build

### Requirements

- C++17 compiler
- CMake 3.21 or newer
- Qt 6 development packages: Core, Gui, Widgets

### Compile

From the repository root:

```bash
cmake -S NEXUS_GitHub_Repository -B build
cmake --build build
```

Run the generated executable:

```bash
./build/nexus
```

## Explore the project

The detailed project document covers the design intent, prototype behaviour, build requirements, platform limitations, and development roadmap.

**[Read the full NEXUS project documentation →](NEXUS_GitHub_Repository/README.md)**

---

<div align="center">

**NEXUS** · An evolving experiment in motion and human–computer interaction.

<sub>Designed to question an interface element we usually take for granted.</sub>

</div>
