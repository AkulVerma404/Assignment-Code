/**
 * @file multi_device_demo.c
 * @brief Extended example with multiple devices and data points
 * 
 * This demonstrates the library's ability to handle multiple devices
 * with multiple data points per device.
 */

#include "meter_data.h"
#include "json_serializer.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Create sample data with multiple devices
 */
void create_multi_device_data(MeterData* data) {
    init_meter_data(data);
    
    /* Gateway metadata */
    strcpy(data->gateway_id, "gateway_5678");
    strcpy(data->date, "2026-01-05");
    strcpy(data->device_type, "multi_meter");
    data->interval_minutes = 30;
    data->total_readings = 5;
    data->device_count = 3;
    
    /* Device 1: Water meter */
    DeviceReading* water = &data->readings[0];
    init_device_reading(water);
    strcpy(water->media, "water");
    strcpy(water->meter, "waterstarm");
    strcpy(water->device_id, "water_meter_001");
    strcpy(water->unit, "m3");
    water->data_count = 2;
    
    strcpy(water->data[0].timestamp, "2026-01-05 08:00");
    strcpy(water->data[0].meter_datetime, "2026-01-05 08:00");
    water->data[0].total_m3 = 245.123f;
    strcpy(water->data[0].status, "OK");
    
    strcpy(water->data[1].timestamp, "2026-01-05 08:30");
    strcpy(water->data[1].meter_datetime, "2026-01-05 08:30");
    water->data[1].total_m3 = 245.456f;
    strcpy(water->data[1].status, "OK");
    
    /* Device 2: Electricity meter */
    DeviceReading* electricity = &data->readings[1];
    init_device_reading(electricity);
    strcpy(electricity->media, "electricity");
    strcpy(electricity->meter, "powermeter_pro");
    strcpy(electricity->device_id, "elec_meter_042");
    strcpy(electricity->unit, "kWh");
    electricity->data_count = 2;
    
    strcpy(electricity->data[0].timestamp, "2026-01-05 08:00");
    strcpy(electricity->data[0].meter_datetime, "2026-01-05 08:00");
    electricity->data[0].total_m3 = 1523.789f;
    strcpy(electricity->data[0].status, "OK");
    
    strcpy(electricity->data[1].timestamp, "2026-01-05 08:30");
    strcpy(electricity->data[1].meter_datetime, "2026-01-05 08:30");
    electricity->data[1].total_m3 = 1525.234f;
    strcpy(electricity->data[1].status, "OK");
    
    /* Device 3: Gas meter */
    DeviceReading* gas = &data->readings[2];
    init_device_reading(gas);
    strcpy(gas->media, "gas");
    strcpy(gas->meter, "gasmeter_v2");
    strcpy(gas->device_id, "gas_meter_099");
    strcpy(gas->unit, "m3");
    gas->data_count = 1;
    
    strcpy(gas->data[0].timestamp, "2026-01-05 08:00");
    strcpy(gas->data[0].meter_datetime, "2026-01-05 08:00");
    gas->data[0].total_m3 = 89.456f;
    strcpy(gas->data[0].status, "OK");
}

int main(void) {
    printf("=================================================\n");
    printf("  Multi-Device JSON Serialization Demo\n");
    printf("=================================================\n\n");
    
    /* Create multi-device data */
    MeterData meter_data;
    create_multi_device_data(&meter_data);
    
    printf("Sample data created:\n");
    printf("  Gateway ID: %s\n", meter_data.gateway_id);
    printf("  Devices: %u\n", meter_data.device_count);
    printf("    - Water meter: %u readings\n", meter_data.readings[0].data_count);
    printf("    - Electricity meter: %u readings\n", meter_data.readings[1].data_count);
    printf("    - Gas meter: %u readings\n\n", meter_data.readings[2].data_count);
    
    /* Calculate buffer size */
    size_t required_size = calculate_max_json_size(&meter_data);
    printf("Maximum JSON size: %zu bytes\n\n", required_size);
    
    /* Allocate buffer */
    char json_buffer[8192];
    size_t bytes_written = 0;
    
    /* Serialize */
    JsonSerializerError error = serialize_to_json(
        &meter_data,
        json_buffer,
        sizeof(json_buffer),
        &bytes_written
    );
    
    if (error != JSON_SUCCESS) {
        printf("ERROR: %s\n", json_error_to_string(error));
        return 1;
    }
    
    printf("Serialization successful!\n");
    printf("Bytes written: %zu\n\n", bytes_written);
    
    printf("=================================================\n");
    printf("  JSON Output:\n");
    printf("=================================================\n");
    printf("%s\n", json_buffer);
    printf("=================================================\n");
    
    return 0;
}
