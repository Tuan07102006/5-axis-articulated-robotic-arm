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

Servo_Status ServoMotion_Update(ServoMotion *motion, uint32_t now_ms);

float ServoMotion_Interpolate(float start_angle, float target_angle, uint32_t elapsed_ms, uint32_t duration_ms);

#endif