# Godot GDExtension integration plan

Target: Godot 4.8-stable and the matching godot-cpp GDExtension API.

The portable C++ core is compiled and unit-tested independently. It is intentionally not advertised as a loaded GDExtension yet. Integration requires:
1. Add the matching godot-cpp source/submodule.
2. Add a GDExtension-facing Node that owns FixedStepClock and exposes per-system settings.
3. Create RenderingDevice resources on the render thread for the light field and particle/fire/sand storage buffers.
4. Dispatch compute in bounded chunks and synchronize only where required.
5. Export per-platform binaries and test the extension with the exact Godot 4.8 editor/export templates.

Do not create a .gdextension manifest pointing at missing binaries. Keep the project loadable until Windows/Linux extension builds are produced and tested.
