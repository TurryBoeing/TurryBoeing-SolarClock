# SolarClock — Coding Conventions

These conventions apply to the clean C++ implementation of SolarClock. They are intended to keep the code consistent and readable, not to impose unnecessary rules. The UML is the reference for the names of the designed components.

## Naming

| Element | Convention | Example |
| --- | --- | --- |
| Classes | `PascalCase`, singular | `MatrixDisplay` |
| Methods | `camelCase` | `updateTime()` |
| Attributes | `camelCase` | `currentBrightness` |
| Local variables | `camelCase` | `elapsedTime` |
| Parameters | `pCamelCase` | `pForceSync` |
| Constants | `UPPER_SNAKE_CASE` | `NTP_SYNC_INTERVAL` |
| Boolean queries | Prefix `is` | `isWifiConnected()` |
| Class files | Match the class name | `MatrixDisplay.h`, `MatrixDisplay.cpp` |

For boolean queries, use `is...()` when the name describes a condition. Methods that change state should instead have a name describing the action.

## Formatting

- Use **four spaces** for indentation; do not use tabs in source code.
- Put opening braces on the **same line** as the declaration or control statement.
- Use spaces around binary operators and after commas.
- Separate logical sections with blank lines where they improve readability.
- Prefer comments that explain *why* a choice was made or clarify non-obvious behavior; avoid repeating what the code already says.

Example:

```cpp
class MatrixDisplay {
private:
    uint8_t currentBrightness;

public:
    void setBrightness(uint8_t pBrightness) {
        currentBrightness = pBrightness;
    }

    bool isBrightnessAtMaximum() const {
        return currentBrightness >= MATRIX_MAX_BRIGHTNESS;
    }
};
```

The example illustrates naming and formatting only; it does not define an additional SolarClock component or change the UML.

## Scope

- Write the final implementation from a clean `main.cpp`, guided by the UML.
- Preserve the existing prototype separately as `main.cpp.prototype`.
- Revisit these conventions only when a concrete need arises during implementation.
- A contributor guide (`CONTRIBUTING.md`) is deferred until it becomes useful.
