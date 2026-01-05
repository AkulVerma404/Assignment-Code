/**
 * @file json_serializer.c
 * @brief Implementation of JSON serialization for meter data
 * 
 * This file implements manual JSON serialization without external libraries.
 * All operations are buffer-safe and use fixed-size allocations.
 */

#include "json_serializer.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

/* Internal helper macros */
#define MIN(a, b) ((a) < (b) ? (a) : (b))

/**
 * @brief Internal state for JSON serialization
 */
typedef struct {
    char* buffer;           /* Output buffer */
    size_t buffer_size;     /* Total buffer size */
    size_t position;        /* Current write position */
    JsonSerializerError error; /* Error state */
} JsonWriter;

/**
 * @brief Initialize JSON writer
 */
static void json_writer_init(JsonWriter* writer, char* buffer, size_t buffer_size) {
    writer->buffer = buffer;
    writer->buffer_size = buffer_size;
    writer->position = 0;
    writer->error = JSON_SUCCESS;
    
    /* Ensure buffer is null-terminated from the start */
    if (buffer && buffer_size > 0) {
        buffer[0] = '\0';
    }
}

/**
 * @brief Write string to JSON buffer with bounds checking
 */
static void json_write_string(JsonWriter* writer, const char* str) {
    if (writer->error != JSON_SUCCESS || str == NULL) {
        return;
    }
    
    size_t str_len = strlen(str);
    size_t remaining = writer->buffer_size - writer->position;
    
    /* Check if string fits (including null terminator) */
    if (str_len >= remaining) {
        writer->error = JSON_ERROR_BUFFER_TOO_SMALL;
        return;
    }
    
    /* Copy string */
    memcpy(writer->buffer + writer->position, str, str_len);
    writer->position += str_len;
    writer->buffer[writer->position] = '\0';
}

/**
 * @brief Write formatted string to JSON buffer
 */
static void json_write_formatted(JsonWriter* writer, const char* format, ...) {
    if (writer->error != JSON_SUCCESS) {
        return;
    }
    
    va_list args;
    va_start(args, format);
    
    size_t remaining = writer->buffer_size - writer->position;
    int written = vsnprintf(writer->buffer + writer->position, remaining, format, args);
    
    va_end(args);
    
    /* Check for errors or buffer overflow */
    if (written < 0 || (size_t)written >= remaining) {
        writer->error = JSON_ERROR_BUFFER_TOO_SMALL;
        return;
    }
    
    writer->position += written;
}

/**
 * @brief Serialize a single data point to JSON
 */
static void serialize_data_point(JsonWriter* writer, const MeterDataPoint* point, int is_last) {
    json_write_string(writer, "            {\n");
    json_write_formatted(writer, "              \"timestamp\": \"%s\",\n", point->timestamp);
    json_write_formatted(writer, "              \"meter_datetime\": \"%s\",\n", point->meter_datetime);
    json_write_formatted(writer, "              \"total_m3\": %.3f,\n", point->total_m3);
    json_write_formatted(writer, "              \"status\": \"%s\"\n", point->status);
    
    if (is_last) {
        json_write_string(writer, "            }\n");
    } else {
        json_write_string(writer, "            },\n");
    }
}

/**
 * @brief Serialize a device reading to JSON
 */
static void serialize_device_reading(JsonWriter* writer, const DeviceReading* reading, int is_last) {
    json_write_string(writer, "        {\n");
    json_write_formatted(writer, "          \"media\": \"%s\",\n", reading->media);
    json_write_formatted(writer, "          \"meter\": \"%s\",\n", reading->meter);
    json_write_formatted(writer, "          \"deviceId\": \"%s\",\n", reading->device_id);
    json_write_formatted(writer, "          \"unit\": \"%s\",\n", reading->unit);
    json_write_string(writer, "          \"data\": [\n");
    
    /* Serialize data points */
    for (uint32_t i = 0; i < reading->data_count; i++) {
        serialize_data_point(writer, &reading->data[i], (i == reading->data_count - 1));
    }
    
    json_write_string(writer, "          ]\n");
    
    if (is_last) {
        json_write_string(writer, "        }\n");
    } else {
        json_write_string(writer, "        },\n");
    }
}

/**
 * @brief Serialize complete meter data to JSON
 */
JsonSerializerError serialize_to_json(
    const MeterData* input_data,
    char* output_buffer,
    size_t buffer_size,
    size_t* bytes_written
) {
    /* Validate inputs */
    if (input_data == NULL || output_buffer == NULL) {
        return JSON_ERROR_NULL_POINTER;
    }
    
    if (buffer_size == 0) {
        return JSON_ERROR_BUFFER_TOO_SMALL;
    }
    
    /* Validate data structure */
    if (!validate_meter_data(input_data)) {
        return JSON_ERROR_INVALID_DATA;
    }
    
    /* Initialize writer */
    JsonWriter writer;
    json_writer_init(&writer, output_buffer, buffer_size);
    
    /* Start JSON array */
    json_write_string(&writer, "[\n");
    json_write_string(&writer, "  {\n");
    
    /* Write gateway metadata */
    json_write_formatted(&writer, "    \"gatewayId\": \"%s\",\n", input_data->gateway_id);
    json_write_formatted(&writer, "    \"date\": \"%s\",\n", input_data->date);
    json_write_formatted(&writer, "    \"deviceType\": \"%s\",\n", input_data->device_type);
    json_write_formatted(&writer, "    \"interval_minutes\": %u,\n", input_data->interval_minutes);
    json_write_formatted(&writer, "    \"total_readings\": %u,\n", input_data->total_readings);
    
    /* Write values object */
    json_write_string(&writer, "    \"values\": {\n");
    json_write_formatted(&writer, "      \"device_count\": %u,\n", input_data->device_count);
    json_write_string(&writer, "      \"readings\": [\n");
    
    /* Serialize device readings */
    for (uint32_t i = 0; i < input_data->device_count; i++) {
        serialize_device_reading(&writer, &input_data->readings[i], 
                                (i == input_data->device_count - 1));
    }
    
    /* Close structures */
    json_write_string(&writer, "      ]\n");
    json_write_string(&writer, "    }\n");
    json_write_string(&writer, "  }\n");
    json_write_string(&writer, "]");
    
    /* Check for errors */
    if (writer.error != JSON_SUCCESS) {
        return writer.error;
    }
    
    /* Return bytes written if requested */
    if (bytes_written != NULL) {
        *bytes_written = writer.position + 1; /* Include null terminator */
    }
    
    return JSON_SUCCESS;
}

/**
 * @brief Calculate maximum possible JSON size
 */
size_t calculate_max_json_size(const MeterData* data) {
    if (data == NULL) {
        return 0;
    }
    
    size_t size = 0;
    
    /* Base structure overhead */
    size += 200; /* Array wrapper, object wrapper, field names */
    
    /* Gateway metadata */
    size += GATEWAY_ID_SIZE + DATE_SIZE + DEVICE_TYPE_SIZE;
    size += 50; /* Numbers and formatting */
    
    /* Per device */
    for (uint32_t i = 0; i < data->device_count; i++) {
        const DeviceReading* reading = &data->readings[i];
        
        /* Device fields */
        size += MEDIA_SIZE + METER_SIZE + DEVICE_ID_SIZE + UNIT_SIZE;
        size += 100; /* Field names and formatting */
        
        /* Per data point */
        for (uint32_t j = 0; j < reading->data_count; j++) {
            size += TIMESTAMP_SIZE * 2; /* timestamp + meter_datetime */
            size += 20; /* total_m3 as string */
            size += STATUS_SIZE;
            size += 100; /* Field names and formatting */
        }
    }
    
    /* Add safety margin */
    size += 500;
    
    return size;
}

/**
 * @brief Get error message string
 */
const char* json_error_to_string(JsonSerializerError error) {
    switch (error) {
        case JSON_SUCCESS:
            return "Success";
        case JSON_ERROR_NULL_POINTER:
            return "NULL pointer provided";
        case JSON_ERROR_BUFFER_TOO_SMALL:
            return "Output buffer too small";
        case JSON_ERROR_INVALID_DATA:
            return "Invalid input data";
        case JSON_ERROR_OVERFLOW:
            return "Buffer overflow detected";
        default:
            return "Unknown error";
    }
}
