extends Node
## Requests HDR monitor output only when explicitly enabled and the device reports support.
## Internal HDR rendering / bloom can work without HDR monitor output.

@export var request_hdr_output: bool = false
@export var print_capability_report: bool = true

func _ready() -> void:
    var report := RenderingDeviceCapabilityReport.collect()
    if print_capability_report:
        print("WCC HDR output capability: ", report.get("hdr_output", false))
    if not request_hdr_output:
        return
    if not bool(report.get("hdr_output", false)):
        push_warning("HDR output requested but the current RenderingDevice does not report HDR output support.")
        return
    var window := get_window()
    if window == null:
        push_warning("HDR output request skipped: no Window is available.")
        return
    window.hdr_output_requested = true
