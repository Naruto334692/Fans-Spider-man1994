class_name CityShapeGrammarGenerator
extends RefCounted
## Deterministic weighted symbol expansion. Geometry interpretation is a separate pass.

static func expand(
    seed_symbols: Array[StringName],
    rules: Array[CityShapeRule],
    iterations: int,
    random_seed: int = 1337
) -> Array[StringName]:
    var rng := RandomNumberGenerator.new()
    rng.seed = random_seed
    var current: Array[StringName] = []
    for symbol in seed_symbols:
        current.append(symbol)

    for _pass in range(clampi(iterations, 0, 8)):
        var next_symbols: Array[StringName] = []
        for symbol in current:
            var candidates: Array[CityShapeRule] = []
            var total_weight := 0.0
            for rule in rules:
                if rule != null and rule.symbol == symbol and rule.weight > 0.0 and _pass < rule.max_depth:
                    candidates.append(rule)
                    total_weight += rule.weight
            if candidates.is_empty():
                next_symbols.append(symbol)
                continue

            var choice := rng.randf() * total_weight
            var selected: CityShapeRule = candidates[0]
            for candidate in candidates:
                choice -= candidate.weight
                if choice <= 0.0:
                    selected = candidate
                    break
            for replacement in selected.replacement_symbols:
                next_symbols.append(replacement)
        current = next_symbols
    return current

static func count_symbol(symbols: Array[StringName], target: StringName) -> int:
    var count := 0
    for symbol in symbols:
        if symbol == target:
            count += 1
    return count
