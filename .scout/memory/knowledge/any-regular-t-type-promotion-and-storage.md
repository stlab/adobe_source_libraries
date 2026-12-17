---
title: "any_regular_t type promotion and storage"
entity_type: concept
confidence: 0.75
created: 2026-12-17T17:52:31Z
last_accessed: 2026-12-17T17:52:31Z
last_reinforced: 2026-12-17T17:52:31Z
access_count: 1
sources:
  - "include/adobe/conversion.hpp:20-32"
  - "include/adobe/any_regular.hpp:356-388"
  - "include/adobe/dictionary_fwd.hpp:26"
  - "include/adobe/array_fwd.hpp:23"
  - "include/adobe/virtual_machine.hpp:40-55"
tags: ["any-regular", "any-regular-t", "promote", "dictionary-t", "array-t", "type-erasure", "value-model"]
tier: knowledge
source: inferred
---

# any_regular_t type promotion and storage

`adobe::any_regular_t` is ASL's type-erased regular value; `array_t` is `std::vector<any_regular_t>` and `dictionary_t` is `closed_hash_map<name_t, any_regular_t>`. These three form the value model shared by Adam, Eve, the expression parser/VM, JSON helpers, and serialization.

Non-obvious rule: values are stored as `promote_t<T>` (include/adobe/conversion.hpp): arithmetic types of size 2..4 bytes (int, float, short, ...) are stored as `double`, and `const char*` as `std::string`. So `any_regular_t(42).cast<double>()` is the stored type; `type_info()` reports the promoted type, and a check like `type_info() == typeid(int)` fails. `cast<T>` for non-promoted T returns a converted value rather than a reference. Bitwise VM ops cast doubles down to uint32. Types must model RegularConcept; the value is stored in-place only if it fits the local storage and is nothrow-move-constructible, otherwise on the heap.

When adding a type to the value model or comparing types, compare against `promote_t<T>` (see `adobe::cast` helper in virtual_machine.hpp which reports "expected X found Y").

Aliases / also known as: adobe::any_regular_t, any_regular, promote, promote_t, dictionary_t, array_t, value_t, type-erased value
