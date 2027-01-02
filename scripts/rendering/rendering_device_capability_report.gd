class_name RenderingDeviceCapabilityReport
extends RefCounted
## Reports actual runtime device features. A positive feature bit is not a performance guarantee.

static func collect() -> Dictionary:
    var rd := RenderingServer.get_rendering_device()
    if rd == null:
        return {
            "rendering_device": false,
            "compute": false,
            "ray_query": false,
            "raytracing_pipeline": false,
            "hdr_output": false,
            "reason": "RenderingDevice unavailable; Compatibility renderer or headless mode."
        }

    return {
        "rendering_device": true,
        "compute": true,
        "ray_query": rd.has_feature(RenderingDevice.SUPPORTS_RAY_QUERY),
        "raytracing_pipeline": rd.has_feature(RenderingDevice.SUPPORTS_RAYTRACING_PIPELINE),
        "hdr_output": rd.has_feature(RenderingDevice.SUPPORTS_HDR_OUTPUT),
        "reason": "Runtime feature flags only; check GPU memory, driver and frame-time budget."
    }
