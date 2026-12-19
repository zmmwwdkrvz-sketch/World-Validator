# Installation Instructions

## Prerequisites

- Unreal Engine 5.9 installed (target version; compatibility not yet verified).
- Compatible C++ build toolchain.
- A blank or non-production project for testing.

## Steps

1. Download and extract the source ZIP.
2. Locate or create the `Plugins` folder in your Unreal project root (next to the `.uproject` file).
3. Copy the entire `WorldValidator` directory into `YourProject/Plugins/`.
4. Launch the project in the Unreal Editor.
5. If prompted to rebuild modules, click Yes.
6. Go to **Edit → Plugins**.
7. Search for "World Validator" under the Editor category.
8. Ensure it is enabled. Restart the editor if required.
9. The tool is available under **Window → World Validator**.

## Verification in a Blank Project

1. Create a new Blank project (or use an existing clean one).
2. Install the plugin as above.
3. Add a few test actors matching the implemented checks:
   - Static Mesh Actor with null material on slot 0.
   - Mesh lacking a BodySetup.
   - No PlayerStart, or one at extreme Z (below -10000 or above 100000).
   - Two overlapping cubes with significant bounds volume.
   - Actor scaled > 100 or < 0.01.
   - Confirm NavigationSystem presence or absence.
4. Run Validation and confirm issues appear and selection works (weak pointers prevent issues with destroyed actors).
5. Export a report and verify contents.

## Troubleshooting

- Module fails to compile: Ensure NavigationSystem is listed in Build.cs (it is). Check Output Log for errors.
- Tab does not appear: Confirm plugin is enabled and restart editor. Menu entry is registered under the Window menu.
- No issues detected: Verify the level contains the expected test cases matching the exact thresholds in the checks.
- Stale references: Actor pointers are TWeakObjectPtr; selection is skipped if the actor is no longer valid.

This source preview has not yet been compiled or functionally tested in Unreal Engine.
