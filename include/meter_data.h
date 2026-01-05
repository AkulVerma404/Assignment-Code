/**
 * @file meter_data.h
 * @brief Data structure definitions for w-M-Bus meter data
 * 
 * This header defines the core data structures used to represent
 * meter readings and gateway metadata for JSON serialization.
 */

#ifndef METER_DATA_H
#define METER_DATA_H

#include <stdint.h>
#include <stddef.h>

/* Configuration: Maximum limits for data structures */
#define MAX_DEVICES 10          /* Maximum number of devices per gateway */
#define MAX_DATA_POINTS 100     /* Maximum data points per device */

/* String buffer sizes */
#define TIMESTAMP_SIZE 32       /* "YYYY-MM-DD HH:MM" */
#define STATUS_SIZE 16          /* "OK", "ERROR", etc. */
#define MEDIA_SIZE 32           /* "water", "electricity", etc. */
#define METER_SIZE 32           /* Meter type identifier */
#define DEVICE_ID_SIZE 64       /* Unique device identifier */
#define UNIT_SIZE 16            /* "m3", "kWh", etc. */
#define GATEWAY_ID_SIZE 64      /* Gateway identifier */
#define DATE_SIZE 16            /* "YYYY-MM-DD" */
#define DEVICE_TYPE_SIZE 32     /* "stromleser", etc. */

/**
 * @brief Represents a single measurement data point
 */
typedef struct {
    char timestamp[TIMESTAMP_SIZE];           /* Reading timestamp */
    char meter_datetime[TIMESTAMP_SIZE];      /* Meter's internal timestamp */
    float total_m3;                           /* Total meter value */
    char status[STATUS_SIZE];                 /* Status string */
} MeterDataPoint;

/**
 * @brief Represents readings from a single metering device
 */
typedef struct {
    char media[MEDIA_SIZE];                   /* Media type (water, gas, etc.) */
    char meter[METER_SIZE];                   /* Meter type/model */
    char device_id[DEVICE_ID_SIZE];           /* Unique device identifier */
    char unit[UNIT_SIZE];                     /* Measurement unit */
    MeterDataPoint data[MAX_DATA_POINTS];     /* Array of data points */
    uint32_t data_count;                      /* Number of valid data points */
} DeviceReading;

/**
 * @brief Complete meter data including gateway metadata
 */
typedef struct {
    /* Gateway metadata */
    char gateway_id[GATEWAY_ID_SIZE];         /* Gateway identifier */
    char date[DATE_SIZE];                     /* Date of reading */
    char device_type[DEVICE_TYPE_SIZE];       /* Device type */
    uint32_t interval_minutes;                /* Reading interval in minutes */
    uint32_t total_readings;                  /* Total number of readings */
    
    /* Device readings */
    DeviceReading readings[MAX_DEVICES];      /* Array of device readings */
    uint32_t device_count;                    /* Number of devices */
} MeterData;

/**
 * @brief Initialize a MeterData structure to safe defaults
 * 
 * @param data Pointer to MeterData structure to initialize
 */
void init_meter_data(MeterData* data);

/**
 * @brief Initialize a DeviceReading structure to safe defaults
 * 
 * @param reading Pointer to DeviceReading structure to initialize
 */
void init_device_reading(DeviceReading* reading);

/**
 * @brief Initialize a MeterDataPoint structure to safe defaults
 * 
 * @param point Pointer to MeterDataPoint structure to initialize
 */
void init_data_point(MeterDataPoint* point);

/**
 * @brief Validate a MeterData structure
 * 
 * @param data Pointer to MeterData structure to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_meter_data(const MeterData* data);

#endif /* METER_DATA_H */
