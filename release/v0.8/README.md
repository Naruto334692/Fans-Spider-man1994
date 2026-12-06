# Update 0.8 — Encounter Director

This is an incremental source-code update for the Web City Chronicles / Spider-Man 1994 fan-game repository.

## Contents

- PrototypeModules/EncounterDirector/ — portable C++17 source, CMake build, automated tests, enemy archetype JSON, and UE 5.3 integration notes.
- README.md and CHANGELOG.md — repository status and release history.

## Install on top of the v0.7 repository

Copy the PrototypeModules/EncounterDirector/ folder into the repository root. No existing v0.7 files need to be removed or overwritten.

## Verify

Run PrototypeModules/EncounterDirector/run_tests.sh with CMake and a C++17 compiler installed.

## Important

This package is an incremental module update, not a reconstructed full Unreal project archive. The full cumulative Unreal project source snapshot remains in release/v0.7/. Unreal Engine 5.3 integration and in-editor testing are still pending.
