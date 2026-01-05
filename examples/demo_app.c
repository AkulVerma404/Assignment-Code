/**
 * @file demo_app.c
 * @brief Example application demonstrating JSON serialization library
 * 
 * This application creates sample meter data and serializes it to JSON
 * format using the embedded JSON serialization library.
 */

#include "meter_data.h"
#include "json_serializer.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Create sample meter data matching specification
 */
void create_sample_data(MeterData* data) {
    /* Initialize structure */
    init_meter_data(data);
    
    /* Set gateway metadata */
    strcpy(data->gateway_id, "gateway_1234");
    strcpy(data->date, "1970-01-01");
    strcpy(data->device_type, "stromleser");
    data->interval_minutes = 15;
    data->total_readings = 1;
    
    /* Set device count */
    data->device_count = 1;
    
    /* Configure first device reading */
    DeviceReading* reading = &data->readings[0];
    init_device_reading(reading);
    
    strcpy(reading->media, "water");
    strcpy(reading->meter, "waterstarm");
    strcpy(reading->device_id, "stromleser_50898527");
    strcpy(reading->unit, "m3");
    
    /* Add data point */
    reading->data_count = 1;
    MeterDataPoint* point = &reading->data[0];
    init_data_point(point);
    
    strcpy(point->timestamp, "1970-01-01 00:00");
    strcpy(point->meter_datetime, "1970-01-01 00:00");
    point->total_m3 = 107.752f;
    strcpy(point->status, "OK");
}

/**
 * @brief Main application entry point
 */
int main(void) {
    printf("=================================================\n");
    printf("  JSON Serialization Library Demo\n");
    printf("  w-M-Bus Meter Data Serialization\n");
    printf("=================================================\n\n");
    
    /* Create sample data */
    MeterData meter_data;
    create_sample_data(&meter_data);
    
    printf("Sample data created:\n");
    printf("  Gateway ID: %s\n", meter_data.gateway_id);
    printf("  Date: %s\n", meter_data.date);
    printf("  Device Type: %s\n", meter_data.device_type);
    printf("  Devices: %u\n", meter_data.device_count);
    printf("  Total Readings: %u\n\n", meter_data.total_readings);
    
    /* Calculate required buffer size */
    size_t required_size = calculate_max_json_size(&meter_data);
    printf("Maximum JSON size: %zu bytes\n\n", required_size);
    
    /* Allocate buffer (using stack for embedded compatibility) */
    char json_buffer[4096];
    size_t bytes_written = 0;
    
    /* Serialize to JSON */
    printf("Serializing to JSON...\n");
    JsonSerializerError error = serialize_to_json(
        &meter_data,
        json_buffer,
        sizeof(json_buffer),
        &bytes_written
    );
    
    /* Check for errors */
    if (error != JSON_SUCCESS) {
        printf("ERROR: Serialization failed!\n");
        printf("Error code: %d\n", error);
        printf("Error message: %s\n", json_error_to_string(error));
        return 1;
    }
    
    /* Display results */
    printf("Serialization successful!\n");
    printf("Bytes written: %zu\n\n", bytes_written);
    
    printf("=================================================\n");
    printf("  JSON Output:\n");
    printf("=================================================\n");
    printf("%s\n", json_buffer);
    printf("=================================================\n\n");
    
    /* Demonstrate error handling - buffer too small */
    printf("Testing error handling (buffer too small)...\n");
    char small_buffer[100];
    error = serialize_to_json(&meter_data, small_buffer, sizeof(small_buffer), NULL);
    
    if (error == JSON_ERROR_BUFFER_TOO_SMALL) {
        printf("✓ Correctly detected buffer too small\n");
        printf("  Error message: %s\n\n", json_error_to_string(error));
    } else {
        printf("✗ Error detection failed\n\n");
    }
    
    /* Demonstrate NULL pointer handling */
    printf("Testing error handling (NULL pointer)...\n");
    error = serialize_to_json(NULL, json_buffer, sizeof(json_buffer), NULL);
    
    if (error == JSON_ERROR_NULL_POINTER) {
        printf("✓ Correctly detected NULL pointer\n");
        printf("  Error message: %s\n\n", json_error_to_string(error));
    } else {
        printf("✗ Error detection failed\n\n");
    }
    
    printf("=================================================\n");
    printf("  Demo Complete\n");
    printf("=================================================\n");
    
    return 0;
}
