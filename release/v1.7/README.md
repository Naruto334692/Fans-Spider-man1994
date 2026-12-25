# v1.7 cumulative incremental patch

This release contains the v1.6 CityActivityPolicy patch plus v1.7 runtime state tracking and the Blueprint-facing `UCityActivitySubsystem` source files.

It is an incremental overlay, not a standalone Unreal project. Restore the base Unreal source snapshot and apply the cumulative version patches according to the root repository documentation. This archive does not include the absent `.uproject`, Target.cs or Build.cs scaffolding.

The portable C++17 module is self-contained and can be built/tested from `PrototypeModules/CityActivityPolicy`.
