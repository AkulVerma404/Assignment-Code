# Examples

This directory contains example applications demonstrating the JSON serialization library.

## Available Examples

### 1. demo_app.c - Basic Demo

**Purpose**: Demonstrates basic library usage with a single device and single data point.

**Features**:
- Creates sample meter data matching specification
- Serializes to JSON
- Demonstrates error handling (buffer too small, NULL pointer)
- Shows buffer size calculation

**Build**:
```bash
gcc -Wall -Wextra -std=c99 -I ../include ../src/meter_data.c ../src/json_serializer.c demo_app.c -o demo.exe
```

**Run**:
```bash
./demo.exe
```

**Expected Output**: JSON matching the specification format with gateway_1234, water meter reading.

---

### 2. multi_device_demo.c - Multi-Device Demo

**Purpose**: Demonstrates handling multiple devices with multiple data points.

**Features**:
- Three different meter types (water, electricity, gas)
- Multiple data points per device
- Shows realistic use case for gateway aggregation

**Build**:
```bash
gcc -Wall -Wextra -std=c99 -I ../include ../src/meter_data.c ../src/json_serializer.c multi_device_demo.c -o multi_demo.exe
```

**Run**:
```bash
./multi_demo.exe
```

**Expected Output**: JSON with 3 devices, each with 1-2 data points.

---

## Creating Your Own Example

1. Include the headers:
```c
#include "meter_data.h"
#include "json_serializer.h"
```

2. Initialize data structure:
```c
MeterData data;
init_meter_data(&data);
```

3. Populate with your data:
```c
strcpy(data.gateway_id, "your_gateway");
// ... fill other fields ...
```

4. Serialize:
```c
char buffer[4096];
size_t bytes;
JsonSerializerError err = serialize_to_json(&data, buffer, sizeof(buffer), &bytes);
```

5. Handle result:
```c
if (err == JSON_SUCCESS) {
    // Use the JSON in buffer
} else {
    // Handle error
}
```

## Tips

- Always call `init_meter_data()` before populating data
- Use `calculate_max_json_size()` to determine buffer size
- Check return codes for error handling
- Test with different device counts and data point counts
- Verify JSON output format matches specification
