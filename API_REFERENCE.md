# API Reference

## Data Structures

### MeterDataPoint

Represents a single measurement reading from a meter.

**Fields**:
- `char timestamp[32]` - Reading timestamp (format: "YYYY-MM-DD HH:MM")
- `char meter_datetime[32]` - Meter's internal timestamp
- `float total_m3` - Total accumulated meter value
- `char status[16]` - Status string (e.g., "OK", "ERROR", "WARNING")

**Example**:
```c
MeterDataPoint point;
init_data_point(&point);
strcpy(point.timestamp, "2026-01-05 14:30");
strcpy(point.meter_datetime, "2026-01-05 14:30");
point.total_m3 = 123.456f;
strcpy(point.status, "OK");
```

---

### DeviceReading

Represents all readings from a single metering device.

**Fields**:
- `char media[32]` - Media type (e.g., "water", "electricity", "gas")
- `char meter[32]` - Meter model/type identifier
- `char device_id[64]` - Unique device identifier
- `char unit[16]` - Measurement unit (e.g., "m3", "kWh", "L")
- `MeterDataPoint data[MAX_DATA_POINTS]` - Array of data points
- `uint32_t data_count` - Number of valid data points in array

**Example**:
```c
DeviceReading reading;
init_device_reading(&reading);
strcpy(reading.media, "water");
strcpy(reading.meter, "waterstarm");
strcpy(reading.device_id, "device_001");
strcpy(reading.unit, "m3");
reading.data_count = 1;
// ... populate reading.data[0] ...
```

---

### MeterData

Complete dataset including gateway metadata and all device readings.

**Fields**:

*Gateway Metadata*:
- `char gateway_id[64]` - Gateway identifier
- `char date[16]` - Date of reading (format: "YYYY-MM-DD")
- `char device_type[32]` - Device type classification
- `uint32_t interval_minutes` - Reading interval in minutes
- `uint32_t total_readings` - Total number of readings

*Device Data*:
- `DeviceReading readings[MAX_DEVICES]` - Array of device readings
- `uint32_t device_count` - Number of valid devices in array

**Example**:
```c
MeterData data;
init_meter_data(&data);
strcpy(data.gateway_id, "gateway_001");
strcpy(data.date, "2026-01-05");
strcpy(data.device_type, "multi_meter");
data.interval_minutes = 15;
data.total_readings = 10;
data.device_count = 2;
// ... populate data.readings[] ...
```

---

## Functions

### init_meter_data()

Initialize a MeterData structure to safe defaults (all zeros).

**Signature**:
```c
void init_meter_data(MeterData* data);
```

**Parameters**:
- `data` - Pointer to MeterData structure to initialize

**Returns**: void

**Notes**: Always call this before populating a MeterData structure to ensure clean state.

---

### init_device_reading()

Initialize a DeviceReading structure to safe defaults.

**Signature**:
```c
void init_device_reading(DeviceReading* reading);
```

**Parameters**:
- `reading` - Pointer to DeviceReading structure to initialize

**Returns**: void

---

### init_data_point()

Initialize a MeterDataPoint structure to safe defaults.

**Signature**:
```c
void init_data_point(MeterDataPoint* point);
```

**Parameters**:
- `point` - Pointer to MeterDataPoint structure to initialize

**Returns**: void

---

### validate_meter_data()

Validate a MeterData structure for correctness.

**Signature**:
```c
int validate_meter_data(const MeterData* data);
```

**Parameters**:
- `data` - Pointer to MeterData structure to validate

**Returns**:
- `1` if valid
- `0` if invalid

**Validation Checks**:
- NULL pointer check
- device_count within MAX_DEVICES limit
- data_count within MAX_DATA_POINTS limit for each device
- String null-termination

---

### serialize_to_json()

Serialize MeterData structure to JSON format.

**Signature**:
```c
JsonSerializerError serialize_to_json(
    const MeterData* input_data,
    char* output_buffer,
    size_t buffer_size,
    size_t* bytes_written
);
```

**Parameters**:
- `input_data` - Pointer to MeterData structure to serialize (must not be NULL)
- `output_buffer` - Pointer to output buffer for JSON string (must not be NULL)
- `buffer_size` - Size of output buffer in bytes (must be > 0)
- `bytes_written` - Optional pointer to store actual bytes written (can be NULL)

**Returns**: `JsonSerializerError` code

**Error Codes**:
- `JSON_SUCCESS` (0) - Serialization successful
- `JSON_ERROR_NULL_POINTER` - NULL pointer provided
- `JSON_ERROR_BUFFER_TOO_SMALL` - Output buffer too small
- `JSON_ERROR_INVALID_DATA` - Invalid input data
- `JSON_ERROR_OVERFLOW` - Internal buffer overflow

**Example**:
```c
MeterData data;
char buffer[4096];
size_t bytes_written;

// ... populate data ...

JsonSerializerError err = serialize_to_json(&data, buffer, sizeof(buffer), &bytes_written);
if (err == JSON_SUCCESS) {
    printf("JSON: %s\n", buffer);
    printf("Size: %zu bytes\n", bytes_written);
} else {
    printf("Error: %s\n", json_error_to_string(err));
}
```

---

### calculate_max_json_size()

Calculate maximum possible JSON size for given data.

**Signature**:
```c
size_t calculate_max_json_size(const MeterData* data);
```

**Parameters**:
- `data` - Pointer to MeterData structure

**Returns**: Maximum buffer size needed in bytes (including null terminator)

**Notes**: 
- Calculation is conservative and may overestimate
- Use this to determine appropriate buffer size before serialization

**Example**:
```c
MeterData data;
// ... populate data ...

size_t required = calculate_max_json_size(&data);
char* buffer = malloc(required);  // Or use static buffer
serialize_to_json(&data, buffer, required, NULL);
```

---

### json_error_to_string()

Get human-readable error message for error code.

**Signature**:
```c
const char* json_error_to_string(JsonSerializerError error);
```

**Parameters**:
- `error` - Error code from serialize_to_json()

**Returns**: Pointer to constant string describing the error

**Example**:
```c
JsonSerializerError err = serialize_to_json(&data, buffer, size, NULL);
if (err != JSON_SUCCESS) {
    printf("Serialization failed: %s\n", json_error_to_string(err));
}
```

---

## Configuration Macros

Defined in `meter_data.h`:

```c
#define MAX_DEVICES 10          // Maximum devices per gateway
#define MAX_DATA_POINTS 100     // Maximum data points per device
#define TIMESTAMP_SIZE 32       // Timestamp string buffer size
#define STATUS_SIZE 16          // Status string buffer size
#define MEDIA_SIZE 32           // Media type string buffer size
#define METER_SIZE 32           // Meter type string buffer size
#define DEVICE_ID_SIZE 64       // Device ID string buffer size
#define UNIT_SIZE 16            // Unit string buffer size
#define GATEWAY_ID_SIZE 64      // Gateway ID string buffer size
#define DATE_SIZE 16            // Date string buffer size
#define DEVICE_TYPE_SIZE 32     // Device type string buffer size
```

Modify these values to adjust memory usage and limits for your application.
