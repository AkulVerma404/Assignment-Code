# Embedded JSON Serialization Library for w-M-Bus Meter Data

## Project Overview

This project implements an embedded-friendly JSON serialization library for smart meter data in the context of w-M-Bus (Wireless Meter-Bus) systems. The library converts structured meter measurement data into a standardized JSON format suitable for transmission to gateways and backend systems.

**Key Features**:
- Zero dynamic memory allocation (embedded-safe)
- Transport-agnostic API design
- Comprehensive error handling
- Buffer overflow protection
- Manual JSON serialization (no external dependencies)

**Scope**: This library focuses solely on JSON serialization. w-M-Bus radio communication, OMS protocol handling, encryption, and actual meter interaction are explicitly out of scope.

---

## Platform & Programming Language

**Selected Platform**: C language (C99 standard) targeting STM32 microcontrollers

**Justification**:
1. **Industry Standard**: C is the de facto standard for embedded systems, especially in industrial IoT and metering applications
2. **Portability**: Code can be easily adapted to ESP32, Arduino, or other embedded platforms
3. **Memory Control**: Direct control over memory layout and allocation, critical for resource-constrained devices
4. **Performance**: Minimal runtime overhead, no garbage collection, predictable execution time
5. **Toolchain Support**: Excellent support across all embedded development environments (STM32CubeIDE, ESP-IDF, GCC ARM)
6. **No Dependencies**: Can implement JSON serialization from scratch without external libraries

**Compatibility**: While designed for STM32CubeIDE, this library uses standard C99 and can compile with:
- GCC (ARM, x86, x64)
- Clang
- MSVC (with minor adjustments)
- ESP-IDF toolchain
- Arduino IDE (as .cpp with extern "C")

---

## Build Instructions

### Prerequisites

- **GCC Compiler** (ARM or native)
- **Make** (optional, for build automation)
- **Git** (for version control)

### Building on Windows (Native)

```bash
# Navigate to project directory
cd "d:\Assignment Code"

# Compile the library and demo application
gcc -Wall -Wextra -std=c99 -I include src/meter_data.c src/json_serializer.c examples/demo_app.c -o demo.exe

# Run the demo
demo.exe
```

### Building on Linux/macOS

```bash
# Navigate to project directory
cd /path/to/Assignment\ Code

# Compile
gcc -Wall -Wextra -std=c99 -I include src/meter_data.c src/json_serializer.c examples/demo_app.c -o demo

# Run
./demo
```

### Building for STM32

1. Open STM32CubeIDE
2. Import project or create new project
3. Add `src/` and `include/` to build paths
4. Include `meter_data.c` and `json_serializer.c` in build
5. Adapt `demo_app.c` to use UART output instead of printf
6. Build and flash to target

### Building for ESP32

```bash
# Add files to ESP-IDF component
# Modify demo_app.c to use ESP_LOGI instead of printf
idf.py build
idf.py flash monitor
```

---

## Public API Documentation

### Data Structures

#### `MeterDataPoint`
Represents a single measurement reading:
```c
typedef struct {
    char timestamp[32];        // Format: "YYYY-MM-DD HH:MM"
    char meter_datetime[32];   // Format: "YYYY-MM-DD HH:MM"
    float total_m3;            // Total meter value
    char status[16];           // Status string (e.g., "OK")
} MeterDataPoint;
```

#### `DeviceReading`
Represents data from a single metering device:
```c
typedef struct {
    char media[32];            // Media type (e.g., "water", "electricity")
    char meter[32];            // Meter type (e.g., "waterstarm")
    char device_id[64];        // Unique device identifier
    char unit[16];             // Measurement unit (e.g., "m3", "kWh")
    MeterDataPoint data[MAX_DATA_POINTS];  // Array of measurements
    uint32_t data_count;       // Number of valid data points
} DeviceReading;
```

#### `MeterData`
Complete dataset including gateway metadata:
```c
typedef struct {
    char gateway_id[64];       // Gateway identifier
    char date[16];             // Date: "YYYY-MM-DD"
    char device_type[32];      // Device type (e.g., "stromleser")
    uint32_t interval_minutes; // Reading interval
    uint32_t total_readings;   // Total number of readings
    DeviceReading readings[MAX_DEVICES];  // Array of device readings
    uint32_t device_count;     // Number of devices
} MeterData;
```

### Error Codes

```c
typedef enum {
    JSON_SUCCESS = 0,              // Serialization successful
    JSON_ERROR_NULL_POINTER,       // NULL pointer passed to function
    JSON_ERROR_BUFFER_TOO_SMALL,   // Output buffer insufficient
    JSON_ERROR_INVALID_DATA,       // Invalid input data
    JSON_ERROR_OVERFLOW            // Internal buffer overflow detected
} JsonSerializerError;
```

### Core Functions

#### `serialize_to_json()`
Main serialization function:

```c
JsonSerializerError serialize_to_json(
    const MeterData* input_data,    // Input: meter data to serialize
    char* output_buffer,             // Output: caller-provided buffer
    size_t buffer_size,              // Size of output buffer
    size_t* bytes_written            // Output: actual bytes written
);
```

**Parameters**:
- `input_data`: Pointer to populated `MeterData` structure
- `output_buffer`: Pre-allocated buffer for JSON output
- `buffer_size`: Size of output buffer in bytes
- `bytes_written`: Returns actual number of bytes written (including null terminator)

**Returns**: `JsonSerializerError` code

**Usage Example**:
```c
MeterData data;
char json_buffer[4096];
size_t bytes_written;

// ... populate data ...

JsonSerializerError err = serialize_to_json(&data, json_buffer, sizeof(json_buffer), &bytes_written);
if (err == JSON_SUCCESS) {
    printf("%s\n", json_buffer);
}
```

#### `calculate_max_json_size()`
Calculates maximum possible JSON size for given data:

```c
size_t calculate_max_json_size(const MeterData* data);
```

**Parameters**:
- `data`: Pointer to `MeterData` structure

**Returns**: Maximum buffer size needed in bytes

**Usage**:
```c
size_t required_size = calculate_max_json_size(&data);
char* buffer = malloc(required_size);  // Or use static buffer
```

---

## Example JSON Output

The library generates JSON in the following exact format:

```json
[
  {
    "gatewayId": "gateway_1234",
    "date": "1970-01-01",
    "deviceType": "stromleser",
    "interval_minutes": 15,
    "total_readings": 1,
    "values": {
      "device_count": 1,
      "readings": [
        {
          "media": "water",
          "meter": "waterstarm",
          "deviceId": "stromleser_50898527",
          "unit": "m3",
          "data": [
            {
              "timestamp": "1970-01-01 00:00",
              "meter_datetime": "1970-01-01 00:00",
              "total_m3": 107.752,
              "status": "OK"
            }
          ]
        }
      ]
    }
  }
]
```

**Format Requirements**:
- Outer element is always an array
- Numbers are serialized as numbers (not strings)
- Field names match exactly as specified
- No additional fields
- Proper nesting structure maintained

---

## Design Decisions & Assumptions

### Memory Management
- **No Dynamic Allocation**: All data structures use fixed-size arrays
- **Stack-Safe**: Structures designed to fit comfortably on embedded stacks
- **Configurable Limits**: Maximum devices and data points defined via preprocessor macros
- **Default Limits**: 10 devices, 100 data points per device (adjustable)

### String Handling
- **Fixed Buffers**: All strings use fixed-size character arrays
- **Null Termination**: All strings are properly null-terminated
- **Buffer Sizes**: Chosen based on realistic field lengths (e.g., 64 bytes for device IDs)

### JSON Serialization
- **Manual Implementation**: No external JSON libraries (reduces dependencies and binary size)
- **Safe String Operations**: Uses `snprintf()` for all formatting (prevents buffer overflows)
- **Incremental Writing**: Tracks buffer position throughout serialization
- **Validation**: Each write operation checks remaining buffer space

### Error Handling
- **Return Codes**: Functions return explicit error codes
- **Defensive Programming**: Validates all inputs (NULL checks, bounds checks)
- **Fail-Safe**: Returns error on any anomaly rather than producing invalid JSON

### Floating-Point Formatting
- **Precision**: Floats formatted to 3 decimal places (e.g., 107.752)
- **No Trailing Zeros**: Standard printf formatting
- **Locale-Independent**: Uses standard C formatting (decimal point, not comma)

### Assumptions
1. Input data is in UTF-8 or ASCII (no special character escaping needed for demo)
2. Timestamps are pre-formatted as strings (no date/time parsing)
3. Status strings are simple (no quotes or special characters)
4. Single-threaded execution (no mutex protection needed)
5. Little-endian architecture (standard for STM32, ESP32)

---

## Memory Requirements

### Maximum JSON Size Calculation

For a single device with one data point (minimum):
- Base structure: ~150 bytes
- Per device: ~100 bytes
- Per data point: ~120 bytes

**Formula**:
```
max_size = 200 + (device_count * 150) + (total_data_points * 130)
```

**Examples**:
- 1 device, 1 data point: ~500 bytes
- 5 devices, 10 data points each: ~8 KB
- 10 devices, 100 data points each: ~132 KB

**Recommendation**: Allocate 4 KB buffer for typical use cases (1-3 devices, <20 data points)

### Structure Sizes (Approximate)
- `MeterDataPoint`: ~100 bytes
- `DeviceReading`: ~10 KB (with 100 data points)
- `MeterData`: ~100 KB (with 10 devices, 100 data points each)

---

## Possible Extensions

### Future Enhancements

1. **Deserialization Support**
   - Parse JSON back into `MeterData` structures
   - Useful for configuration or bidirectional communication

2. **Streaming API**
   - Serialize directly to UART/SPI/I2C without intermediate buffer
   - Reduces memory footprint for large datasets

3. **Compression**
   - Add optional gzip compression for transmission
   - Reduce bandwidth usage

4. **Multiple Data Formats**
   - Support for CSV, MessagePack, or Protocol Buffers
   - Allow format selection at runtime

5. **Timestamp Utilities**
   - Built-in RTC integration for automatic timestamp generation
   - Timezone support

6. **Validation Layer**
   - Schema validation before serialization
   - Range checking for sensor values

7. **Encryption Support**
   - AES encryption wrapper for secure transmission
   - Integration with w-M-Bus encryption standards

8. **Dynamic Memory Option**
   - Compile-time flag to enable dynamic allocation for non-embedded platforms
   - Useful for testing on PC

9. **Pretty Printing**
   - Optional formatted JSON output with indentation
   - Helpful for debugging

10. **Batch Processing**
    - Serialize multiple `MeterData` objects into single JSON array
    - Optimize for bulk uploads

---

## Project Structure

```
d:\Assignment Code\
├── src/
│   ├── json_serializer.c      # Core JSON serialization implementation
│   └── meter_data.c            # Data structure utilities
├── include/
│   ├── json_serializer.h      # Public API header
│   └── meter_data.h            # Data structure definitions
├── examples/
│   └── demo_app.c              # Example application
├── README.md                   # This file
├── LICENSE                     # MIT License
└── .gitignore                  # Git ignore patterns
```

---

## Usage Example

```c
#include "meter_data.h"
#include "json_serializer.h"
#include <stdio.h>

int main(void) {
    // Initialize data structure
    MeterData meter_data;
    init_meter_data(&meter_data);
    
    // Populate gateway metadata
    strcpy(meter_data.gateway_id, "gateway_1234");
    strcpy(meter_data.date, "1970-01-01");
    strcpy(meter_data.device_type, "stromleser");
    meter_data.interval_minutes = 15;
    meter_data.total_readings = 1;
    
    // Add device reading
    DeviceReading* reading = &meter_data.readings[0];
    strcpy(reading->media, "water");
    strcpy(reading->meter, "waterstarm");
    strcpy(reading->device_id, "stromleser_50898527");
    strcpy(reading->unit, "m3");
    
    // Add data point
    MeterDataPoint* point = &reading->data[0];
    strcpy(point->timestamp, "1970-01-01 00:00");
    strcpy(point->meter_datetime, "1970-01-01 00:00");
    point->total_m3 = 107.752f;
    strcpy(point->status, "OK");
    
    reading->data_count = 1;
    meter_data.device_count = 1;
    
    // Serialize to JSON
    char json_buffer[4096];
    size_t bytes_written;
    
    JsonSerializerError err = serialize_to_json(
        &meter_data, 
        json_buffer, 
        sizeof(json_buffer), 
        &bytes_written
    );
    
    if (err == JSON_SUCCESS) {
        printf("JSON Output:\n%s\n", json_buffer);
        printf("Bytes written: %zu\n", bytes_written);
    } else {
        printf("Error: %d\n", err);
    }
    
    return 0;
}
```

---

## Testing

The demo application (`examples/demo_app.c`) provides a complete working example that:
1. Creates sample meter data
2. Serializes to JSON
3. Outputs the result
4. Demonstrates error handling

Run the demo to verify the library functionality.

---

## License

This project is released under the MIT License. See [LICENSE](LICENSE) file for details.

---

## Author

Created as part of an embedded firmware development assignment focusing on JSON serialization for w-M-Bus meter data systems.

---

## Contributing

This is an assignment project. For educational purposes, feel free to fork and experiment with extensions listed above.
