# Architecture and Design

## Overview

This document describes the architecture and design decisions for the embedded JSON serialization library.

## System Architecture

```
┌─────────────────────────────────────────────────┐
│              Application Layer                   │
│  (User code, demo apps, integration code)       │
└────────────────┬────────────────────────────────┘
                 │
                 ▼
┌─────────────────────────────────────────────────┐
│           Public API Layer                       │
│  json_serializer.h - serialize_to_json()        │
│  meter_data.h - Data structures & validation    │
└────────────────┬────────────────────────────────┘
                 │
                 ▼
┌─────────────────────────────────────────────────┐
│         Implementation Layer                     │
│  json_serializer.c - JSON generation logic      │
│  meter_data.c - Data structure utilities        │
└─────────────────────────────────────────────────┘
```

## Design Principles

### 1. Embedded-First Design

**No Dynamic Allocation**:
- All data structures use fixed-size arrays
- No `malloc()`, `calloc()`, or `realloc()`
- Predictable memory usage at compile time

**Rationale**: Embedded systems often have limited RAM and no memory management unit. Dynamic allocation can lead to fragmentation and unpredictable behavior.

### 2. Transport Agnostic

**Separation of Concerns**:
- Core library only handles JSON serialization
- No UART, SPI, I2C, network, or file I/O code
- Caller provides output buffer

**Rationale**: Different embedded systems use different communication methods. Keeping the library transport-agnostic makes it universally applicable.

### 3. Safety First

**Buffer Overflow Protection**:
- All string operations use bounded functions (`snprintf`, `memcpy` with size checks)
- Continuous buffer position tracking
- Error on buffer exhaustion

**Input Validation**:
- NULL pointer checks on all public functions
- Bounds checking on array indices
- String termination validation

**Rationale**: Embedded systems often run critical infrastructure. Buffer overflows and memory corruption are unacceptable.

### 4. Zero External Dependencies

**Manual JSON Generation**:
- No JSON libraries (cJSON, jansson, etc.)
- Hand-crafted string building
- Standard C library only

**Rationale**: Reduces binary size, eliminates licensing concerns, and ensures full control over behavior.

## Data Structure Design

### Fixed-Size Buffers

All strings use fixed-size character arrays:

```c
char gateway_id[64];  // Not: char* gateway_id;
```

**Advantages**:
- No allocation needed
- Predictable memory layout
- Cache-friendly (contiguous memory)

**Trade-offs**:
- Larger structure size
- Potential waste if strings are short
- Maximum length limits

**Decision**: For embedded systems, predictability > efficiency

### Array-Based Collections

Device readings and data points use arrays:

```c
DeviceReading readings[MAX_DEVICES];
uint32_t device_count;
```

**Advantages**:
- No linked list overhead
- Direct indexing (O(1) access)
- Better cache locality

**Trade-offs**:
- Fixed maximum capacity
- Unused array elements waste memory

**Decision**: Acceptable trade-off for embedded constraints

## JSON Serialization Strategy

### Incremental Writing

The serializer builds JSON incrementally:

```c
typedef struct {
    char* buffer;
    size_t position;
    size_t buffer_size;
    JsonSerializerError error;
} JsonWriter;
```

**Process**:
1. Initialize writer with buffer
2. Write each JSON element sequentially
3. Track position after each write
4. Check bounds before every write
5. Set error flag on overflow

**Advantages**:
- Single pass through data
- Minimal temporary storage
- Early error detection

### Format Precision

Numbers are formatted with specific precision:

```c
json_write_formatted(writer, "\"total_m3\": %.3f", point->total_m3);
```

**Decision**: 3 decimal places balances precision and readability for meter data.

### String Escaping

**Current Implementation**: No escaping (assumes clean input)

**Rationale**: For controlled embedded environments, input is typically validated. Adding full JSON escaping would increase code size.

**Future Enhancement**: Add optional escaping for production systems.

## Error Handling Strategy

### Return Codes Over Exceptions

All functions return error codes:

```c
JsonSerializerError serialize_to_json(...);
```

**Rationale**: C has no exceptions. Return codes are explicit and force error handling.

### Error Propagation

Errors propagate through the JsonWriter:

```c
if (writer->error != JSON_SUCCESS) {
    return;  // Skip further processing
}
```

**Advantages**:
- Fail-fast behavior
- No partial JSON output
- Clear error state

## Memory Layout

### Structure Sizes (Approximate)

```
MeterDataPoint:     ~100 bytes
DeviceReading:      ~10 KB  (100 data points)
MeterData:          ~100 KB (10 devices × 100 points)
```

### Stack vs Heap

**Recommendation**: Use static or global allocation for `MeterData`:

```c
static MeterData meter_data;  // BSS section, not stack
```

**Rationale**: 100 KB exceeds typical embedded stack sizes (4-32 KB).

## Performance Characteristics

### Time Complexity

- **Serialization**: O(n × m) where n = devices, m = data points per device
- **Validation**: O(n × m)
- **Size Calculation**: O(n × m)

### Space Complexity

- **Input**: O(1) - fixed size structures
- **Output**: O(n × m) - proportional to data
- **Temporary**: O(1) - only JsonWriter state

## Platform Adaptations

### STM32

- Use linker script to place `MeterData` in specific RAM section
- Replace `printf` with UART functions
- Consider using DMA for large JSON transmission

### ESP32

- Use PSRAM for large structures if available
- Integrate with ESP-IDF logging
- Consider WiFi/MQTT transmission

### Arduino

- Rename `.c` to `.cpp`
- Use `Serial.print()` for output
- Be mindful of limited RAM (2-8 KB on AVR)

## Future Enhancements

### Potential Improvements

1. **Streaming API**: Write JSON directly to output stream
2. **Compression**: Optional gzip compression
3. **Deserialization**: Parse JSON back to structures
4. **Schema Validation**: Runtime schema checking
5. **String Escaping**: Full JSON string escaping
6. **Floating Point Control**: Configurable precision

### Backward Compatibility

Any future changes must maintain:
- Same JSON output format
- Compatible API signatures
- No breaking changes to data structures

## Testing Strategy

### Unit Testing

Test individual functions:
- `init_meter_data()` - verify zero initialization
- `validate_meter_data()` - test validation logic
- `serialize_to_json()` - verify JSON correctness

### Integration Testing

Test complete workflows:
- Single device serialization
- Multi-device serialization
- Error handling paths
- Buffer size edge cases

### Embedded Testing

Test on actual hardware:
- STM32 development board
- ESP32 DevKit
- Arduino Mega (for sufficient RAM)

## Conclusion

This architecture prioritizes:
1. **Safety** - No buffer overflows, validated inputs
2. **Predictability** - Fixed memory, no dynamic allocation
3. **Portability** - Standard C, no platform dependencies
4. **Simplicity** - Clear API, minimal complexity

These principles make the library suitable for embedded systems while maintaining code quality and maintainability.
