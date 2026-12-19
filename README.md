# World Validator

Standalone Unreal Engine 5 editor plugin for non-destructive level and environment diagnostics.

**Source preview (v1.0.1):** Static source review completed; Unreal Engine compilation and editor functionality have not yet been verified. Target: UE 5.9 on Windows.

The plugin source lives in the [`WorldValidator`](WorldValidator/) folder in this repository.

## What it checks

Read-only scans of the current editor world for common issues:

- Missing materials on static mesh components (null material on slot 0)
- Missing collision geometry (static mesh with no BodySetup)
- Invalid or missing PlayerStart actors (none present, or extreme Z height)
- Overlapping geometry (bounds intersection with volume threshold)
- Extreme actor scales (absolute scale > 100 or < 0.01)
- Navigation system presence (NavigationSystem not found)

Results appear in an editor window. Selecting an issue focuses and selects the related actor. Optional plain-text report export.

## Installation

1. Copy the `WorldValidator` folder into your project's `Plugins/` directory (create it if needed).
2. Restart the Unreal Editor. Allow module compilation if prompted.
3. Enable via Edit → Plugins → Editor → World Validator.
4. Open from Window → World Validator.

See [`WorldValidator/docs/INSTALLATION.md`](WorldValidator/docs/INSTALLATION.md) for details. A compatible C++ build toolchain may be required to compile this source plugin.

## Non-destructive

The plugin only reads the editor world. It does not modify actors, assets, levels, or project settings.

## License

MIT License. See [LICENSE](LICENSE).
