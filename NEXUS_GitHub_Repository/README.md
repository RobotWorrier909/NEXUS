<div align="center">

<img src="assets/nexus-banner.svg" alt="NEXUS — Beyond the Conventional Cursor" width="100%">

### A different way to inhabit the desktop.

**NEXUS** is an experimental cursor concept exploring what happens when a pointer stops behaving like an icon and starts behaving like a living, responsive digital organism.

[Vision](#the-vision) · [Design language](#design-language) · [Development](#development-status) · [Roadmap](#roadmap)

</div>

---

## The question

The computer cursor is one of the most familiar parts of the desktop—and one of the least questioned.

For decades, it has remained a small, rigid symbol. NEXUS began with a simple thought:

> **What if the cursor could express movement instead of merely reporting position?**

What if it had momentum, a sense of direction, a body that followed naturally, and forms that adapted to the task?

NEXUS is an exploration of that possibility.

## The vision

NEXUS reimagines the pointer as a fluid swarm of tiny crystalline elements. The crystals are individual, but their motion creates one continuous presence.

| Element | Intended behaviour |
|---|---|
| **Leading structure** | Establishes direction and guides the formation. |
| **Fluid body** | Follows with inertia, delay, and organic curvature. |
| **Tapered tail** | Stretches and responds to speed and momentum. |
| **Adaptive crystals** | Shift, rotate, and reposition as connected individuals. |
| **Contextual forms** | Transform for text, selection, hovering, and precision tasks. |

The objective is not a decorative skin over the pointer. It is a new interaction language.

## Design language

<div align="center">

| 01 · MOTION | 02 · MATERIAL | 03 · RESPONSE |
|:---:|:---:|:---:|
| Momentum with continuity | Faceted crystalline fragments | Forms shaped by intent |
| Smooth turns and deceleration | Cyan, electric blue, violet | Context-aware transitions |

</div>

**Visual direction**
- Deep, quiet backgrounds with luminous crystal accents.
- Translucent, faceted geometry rather than a single glowing blob.
- A cyan-to-violet colour progression with restrained highlights.
- Organic movement: no rigid chain, mechanical snapping, or abrupt state changes.

## Development status

NEXUS is an early-stage experiment. The repository currently contains a small **Qt 6 / C++17 visual prototype** intended to explore a transparent overlay and a follower-chain crystal model.

The prototype is not yet a complete desktop cursor replacement. In particular, Wayland compositors can restrict global pointer observation, overlay placement, and native cursor integration. Behaviour may differ across desktop environments.

### Current prototype

- Qt 6 Widgets and C++17
- Screen-sized transparent overlay window
- Timer-driven animation loop
- Individual crystal follower simulation
- Faceted polygon rendering with cyan / blue / violet colours

## Build the prototype

### Requirements

- C++17 compiler
- CMake 3.21+
- Qt 6 development packages: Core, Gui, Widgets

### Build

```bash
cmake -S NEXUS_GitHub_Repository -B build
cmake --build build
```

Run the generated `nexus` executable from the build directory.

> **Platform note:** This is an experimental overlay prototype, not a guaranteed global cursor replacement. Wayland security and compositor policies may prevent the expected behaviour.

## Roadmap

- [ ] Refine crystal geometry, material response, and visual hierarchy.
- [ ] Develop a continuous, physically coherent swarm model.
- [ ] Improve turning, acceleration, deceleration, and rest behaviour.
- [ ] Design context-sensitive text and interaction morphs.
- [ ] Investigate reliable compositor-native integration.
- [ ] Add demonstrations, recordings, and reproducible test cases.

## Why NEXUS exists

NEXUS comes from curiosity about an interface element that almost everyone accepts as finished.

It is an attempt to question that assumption—to explore whether a cursor can feel less like a tool moving over a screen and more like an extension of the user's movement.

<div align="center">

**Not just a pointer. A presence in motion.**

<sub>NEXUS · An evolving experiment in human–computer interaction</sub>

</div>
