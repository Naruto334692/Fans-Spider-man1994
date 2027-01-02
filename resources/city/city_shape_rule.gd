class_name CityShapeRule
extends Resource
## One weighted production rule for procedural city/building shape grammar.

@export var symbol: StringName = &"FACADE"
@export var replacement_symbols: Array[StringName] = []
@export_range(0.0, 100.0, 0.1) var weight: float = 1.0
@export_range(0, 8, 1) var max_depth: int = 8
