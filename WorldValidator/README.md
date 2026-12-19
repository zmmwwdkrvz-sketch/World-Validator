# World Validator

Standalone Unreal Engine 5 editor plugin for non-destructive level and environment diagnostics.

**Source preview (v1.0.1):** Static source review completed; Unreal Engine compilation and editor functionality have not yet been verified. Target: UE 5.9 on Windows.

Performs read-only scans of the current editor world for common issues:

- Missing materials on static mesh components (null material on slot 0)
- Missing collision geometry (static mesh with no BodySetup)
- Invalid or missing PlayerStart actors (none present, or extreme Z height)
- Overlapping geometry (bounds intersection with volume threshold)
- Extreme actor scales (absolute scale > 100 or < 0.01)
- Navigation system presence (NavigationSystem not found)

Results appear in an editor window. Selecting an issue focuses and selects the related actor (using weak pointers to avoid stale references). Optional plain-text report export.

## Requirements

- Unreal Engine 5.x (structure targeted at 5.9; compile and test in a blank local project)
- Windows recommended (DesktopPlatform for export dialog)

## Installation

1. Copy the `WorldValidator` folder into your project's `Plugins/` directory (create it if needed).
2. Restart the Unreal Editor. Allow module compilation if prompted.
3. Enable via Edit → Plugins → Editor → World Validator .
4. Open from Window → World Validator.

A compatible C++ build toolchain may be required to compile this source plugin.

## Usage

1. Open a level in a blank or test project.
2. Window → World Validator.
3. Click **Run Validation**.
4. Review the issue list (color-coded by category).
5. Click an issue to select the actor and frame it in the viewport.
6. Optionally export a text report.

## Neutral Examples

Use standard Unreal content for testing:

- Place a Static Mesh Actor with a null material on slot 0.
- Use a mesh that has no BodySetup for the collision check.
- Delete all PlayerStarts or place one at extreme Z (below -10000 or above 100000).
- Overlap two simple cubes so their bounds intersect with significant volume.
- Scale an actor beyond 100x or below 0.01x.
- Ensure no Navigation System is active (or confirm the presence check).

## Non-Destructive

The plugin only reads the editor world. It does not modify actors, assets, levels, or project settings. Actor references in the issue list are weak pointers.

## License

MIT License. Copyright (c) 2026 Ryan Alucard. See LICENSE file.

## Build Notes

Source is structured as a standard Editor module. Dependencies include NavigationSystem for the navigation check. Compile and verify in a clean UE 5.9 blank project. No bundled third-party code or assets; dependencies are Unreal Engine modules and the engine DataValidation plugin.
