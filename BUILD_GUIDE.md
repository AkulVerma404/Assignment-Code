# Build and Usage Guide

## Quick Start

### Windows (MinGW)

```bash
# Compile the basic demo
gcc -Wall -Wextra -std=c99 -I include src/meter_data.c src/json_serializer.c examples/demo_app.c -o demo.exe

# Run the demo
./demo.exe

# Compile the multi-device demo
gcc -Wall -Wextra -std=c99 -I include src/meter_data.c src/json_serializer.c examples/multi_device_demo.c -o multi_demo.exe

# Run multi-device demo
./multi_demo.exe
```

### Using the Build Script

```bash
# Windows
build.bat

# Linux/macOS
make
make run
```

## Integration into Your Project

### Step 1: Copy Files

Copy the following files to your project:
- `include/meter_data.h`
- `include/json_serializer.h`
- `src/meter_data.c`
- `src/json_serializer.c`

### Step 2: Include Headers

```c
#include "meter_data.h"
#include "json_serializer.h"
```

### Step 3: Use the API

```c
// Initialize data structure
MeterData data;
init_meter_data(&data);

// Populate data
strcpy(data.gateway_id, "my_gateway");
// ... fill in other fields ...

// Serialize to JSON
char buffer[4096];
size_t bytes_written;
JsonSerializerError err = serialize_to_json(&data, buffer, sizeof(buffer), &bytes_written);

if (err == JSON_SUCCESS) {
    // Send buffer via UART, network, etc.
    uart_send(buffer, bytes_written);
}
```

## Configuration

You can adjust the maximum limits by modifying `include/meter_data.h`:

```c
#define MAX_DEVICES 10          // Maximum devices per gateway
#define MAX_DATA_POINTS 100     // Maximum data points per device
```

## Memory Requirements

- `MeterData` structure: ~100 KB (with default limits)
- JSON output buffer: 4-8 KB typical, up to 132 KB for maximum data
- Stack usage: Safe for embedded systems with >128 KB RAM

## Troubleshooting

### Compilation Errors

**Error**: `gcc: command not found`
- **Solution**: Install MinGW, GCC, or Clang compiler

**Error**: `fatal error: meter_data.h: No such file or directory`
- **Solution**: Add `-I include` flag to compiler command

### Runtime Errors

**Error**: `JSON_ERROR_BUFFER_TOO_SMALL`
- **Solution**: Increase output buffer size or use `calculate_max_json_size()`

**Error**: `JSON_ERROR_INVALID_DATA`
- **Solution**: Check that device_count and data_count are within limits

## Platform-Specific Notes

### STM32

1. Replace `printf()` with UART output functions
2. Ensure sufficient heap/stack size in linker script
3. Use static buffers instead of stack allocation for large structures

### ESP32

1. Use `ESP_LOGI()` instead of `printf()`
2. Consider using PSRAM for large data structures
3. Test with `idf.py build flash monitor`

### Arduino

1. Rename `.c` files to `.cpp`
2. Add `extern "C"` wrapper if needed
3. Use `Serial.print()` instead of `printf()`
