# Changelog

## 1.0.1 (Source Preview)

- Marked source preview and synchronized plugin descriptor version.
- Added NavigationSystem dependency to WorldValidator.Build.cs.
- Fixed editor menu command binding (replaced broken PluginCommands reference with direct FUIAction that opens the tab).
- Replaced raw AActor* with TWeakObjectPtr<AActor> in validation issues to prevent stale actor references.
- Updated copyright attribution to Ryan Alucard.
- Aligned README and documentation with the exact checks implemented (null material slot 0, no BodySetup, extreme Z thresholds, bounds volume overlap, scale limits, NavigationSystem presence only).
- Selection handler now validates the weak pointer before use.

## 1.0.0 (Public Release)

- Initial open-source edition.
- Core diagnostics: missing materials, missing collision, player starts, overlapping geometry (bounds), extreme scaling, navigation presence.
- Editor window with issue list, selection-to-viewport focus, and text report export.
- Standard UE Editor module structure.
- Non-destructive, project-independent.
- MIT license.
- Neutral examples only. No project-specific references.

## Notes

This public version is a cleaned, standalone edition prepared for open-source distribution. Original internal archive is preserved separately. Source has been inspected, sanitized of confidential references, and corrected for the issues listed above.
