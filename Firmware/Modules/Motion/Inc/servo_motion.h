#ifndef SERVO_MOTION_H
#define SERVO_MOTION_H

#include <stdbool.h>
#include <stdint.h>

#include "servo.h"

typedef struct {
    uint8_t servo_id;
    float start_angle;
    float target_angle;
    uint32_t start_ms;
    uint32_t duration_ms;
    bool active;
} ServoMotion;

typedef enum {
    SERVO_MOTION_START_OK = 0,
    SERVO_MOTION_START_BUSY,
    SERVO_MOTION_START_INVALID_ARGUMENT,
    SERVO_MOTION_START_INVALID_ID,
    SERVO_MOTION_START_INVALID_ANGLE
} ServoMotion_StartStatus;

ServoMotion_StartStatus ServoMotion_Start(
    ServoMotion *motion, uint8_t servo_id, float target_angle,
    uint32_t duration_ms, uint32_t now_ms);

Servo_Status ServoMotion_Update(ServoMotion *motion, uint32_t now_ms);

float ServoMotion_Interpolate(float start_angle, float target_angle,
                              uint32_t elapsed_ms, uint32_t duration_ms);

#endif