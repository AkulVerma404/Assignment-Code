/**
 * @file json_serializer.h
 * @brief JSON serialization API for meter data
 * 
 * This header defines the public API for serializing MeterData
 * structures into JSON format. The implementation is transport-agnostic
 * and requires the caller to provide an output buffer.
 */

#ifndef JSON_SERIALIZER_H
#define JSON_SERIALIZER_H

#include "meter_data.h"
#include <stddef.h>

/**
 * @brief Error codes returned by JSON serializer functions
 */
typedef enum {
    JSON_SUCCESS = 0,              /* Serialization successful */
    JSON_ERROR_NULL_POINTER,       /* NULL pointer passed to function */
    JSON_ERROR_BUFFER_TOO_SMALL,   /* Output buffer is too small */
    JSON_ERROR_INVALID_DATA,       /* Invalid input data */
    JSON_ERROR_OVERFLOW            /* Internal buffer overflow detected */
} JsonSerializerError;

/**
 * @brief Serialize MeterData structure to JSON format
 * 
 * This function converts a MeterData structure into a JSON string
 * according to the predefined format specification. The output is
 * written to a caller-provided buffer.
 * 
 * @param input_data Pointer to MeterData structure to serialize
 * @param output_buffer Pointer to output buffer for JSON string
 * @param buffer_size Size of output buffer in bytes
 * @param bytes_written Pointer to store actual bytes written (optional, can be NULL)
 * 
 * @return JSON_SUCCESS on success, error code otherwise
 * 
 * @note The output buffer must be large enough to hold the entire JSON string
 *       plus null terminator. Use calculate_max_json_size() to determine
 *       the required buffer size.
 * 
 * @warning This function does NOT perform dynamic memory allocation.
 *          All operations are performed within the provided buffer.
 */
JsonSerializerError serialize_to_json(
    const MeterData* input_data,
    char* output_buffer,
    size_t buffer_size,
    size_t* bytes_written
);

/**
 * @brief Calculate maximum possible JSON size for given data
 * 
 * This function calculates the maximum number of bytes needed to
 * serialize the given MeterData structure, including null terminator.
 * 
 * @param data Pointer to MeterData structure
 * 
 * @return Maximum buffer size needed in bytes
 * 
 * @note This calculation is conservative and may overestimate slightly
 *       to ensure buffer safety.
 */
size_t calculate_max_json_size(const MeterData* data);

/**
 * @brief Get error message string for error code
 * 
 * @param error Error code
 * @return Human-readable error message
 */
const char* json_error_to_string(JsonSerializerError error);

#endif /* JSON_SERIALIZER_H */
