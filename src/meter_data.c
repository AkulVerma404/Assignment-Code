/**
 * @file meter_data.c
 * @brief Implementation of meter data structure utilities
 */

#include "meter_data.h"
#include <string.h>

/**
 * @brief Initialize a MeterData structure to safe defaults
 */
void init_meter_data(MeterData* data) {
    if (data == NULL) {
        return;
    }
    
    /* Clear all memory */
    memset(data, 0, sizeof(MeterData));
    
    /* Set default values */
    data->interval_minutes = 0;
    data->total_readings = 0;
    data->device_count = 0;
}

/**
 * @brief Initialize a DeviceReading structure to safe defaults
 */
void init_device_reading(DeviceReading* reading) {
    if (reading == NULL) {
        return;
    }
    
    /* Clear all memory */
    memset(reading, 0, sizeof(DeviceReading));
    
    /* Set default values */
    reading->data_count = 0;
}

/**
 * @brief Initialize a MeterDataPoint structure to safe defaults
 */
void init_data_point(MeterDataPoint* point) {
    if (point == NULL) {
        return;
    }
    
    /* Clear all memory */
    memset(point, 0, sizeof(MeterDataPoint));
    
    /* Set default values */
    point->total_m3 = 0.0f;
}

/**
 * @brief Validate a MeterData structure
 */
int validate_meter_data(const MeterData* data) {
    if (data == NULL) {
        return 0;
    }
    
    /* Check device count is within limits */
    if (data->device_count > MAX_DEVICES) {
        return 0;
    }
    
    /* Validate each device reading */
    for (uint32_t i = 0; i < data->device_count; i++) {
        const DeviceReading* reading = &data->readings[i];
        
        /* Check data point count is within limits */
        if (reading->data_count > MAX_DATA_POINTS) {
            return 0;
        }
        
        /* Ensure strings are null-terminated */
        if (reading->media[MEDIA_SIZE - 1] != '\0' &&
            strlen(reading->media) >= MEDIA_SIZE) {
            return 0;
        }
        
        if (reading->meter[METER_SIZE - 1] != '\0' &&
            strlen(reading->meter) >= METER_SIZE) {
            return 0;
        }
        
        if (reading->device_id[DEVICE_ID_SIZE - 1] != '\0' &&
            strlen(reading->device_id) >= DEVICE_ID_SIZE) {
            return 0;
        }
        
        if (reading->unit[UNIT_SIZE - 1] != '\0' &&
            strlen(reading->unit) >= UNIT_SIZE) {
            return 0;
        }
    }
    
    /* Ensure gateway strings are null-terminated */
    if (data->gateway_id[GATEWAY_ID_SIZE - 1] != '\0' &&
        strlen(data->gateway_id) >= GATEWAY_ID_SIZE) {
        return 0;
    }
    
    if (data->date[DATE_SIZE - 1] != '\0' &&
        strlen(data->date) >= DATE_SIZE) {
        return 0;
    }
    
    if (data->device_type[DEVICE_TYPE_SIZE - 1] != '\0' &&
        strlen(data->device_type) >= DEVICE_TYPE_SIZE) {
        return 0;
    }
    
    return 1;
}
