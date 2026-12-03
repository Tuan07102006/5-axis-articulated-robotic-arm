#include "servo_motion.h"
#include <stddef.h>

float ServoMotion_Interpolate(float start_angle, float target_angle, uint32_t elapsed_ms, uint32_t duration_ms)
{
    if (elapsed_ms >= duration_ms) {
        return target_angle;
    }

    float progress = (float)elapsed_ms / (float)duration_ms;
    return start_angle + (target_angle - start_angle) * progress;
}

Servo_Status ServoMotion_Update(ServoMotion *motion, uint32_t now_ms)
{
    if (!motion->active) {
        return SERVO_OK;
    }

    uint32_t elapsed_ms = now_ms - motion->start_ms;
    float angle = ServoMotion_Interpolate(
        motion->start_angle,
        motion->target_angle,
        elapsed_ms,
        motion->duration_ms
    );

    Servo_Status status = Servo_SetAngle(motion->servo_id, angle);

    if (status != SERVO_OK || elapsed_ms >= motion->duration_ms) {
        motion->active = false;
    }

    return status;
}

ServoMotion_StartStatus ServoMotion_Start(
    ServoMotion *motion, uint8_t servo_id, float target_angle,
    uint32_t duration_ms, uint32_t now_ms)
{
    if (motion == NULL || duration_ms == 0U) {
        return SERVO_MOTION_START_INVALID_ARGUMENT;
    }

    if (motion->active) {
        return SERVO_MOTION_START_BUSY;
    }

    Servo_Status status = Servo_ValidateAngle(servo_id, target_angle);
    if (status == SERVO_INVALID_ID) {
        return SERVO_MOTION_START_INVALID_ID;
    }

    if (status != SERVO_OK) {
        return SERVO_MOTION_START_INVALID_ANGLE;
    }

    float start_angle = Servo_GetAngle(servo_id);
    if (Servo_ValidateAngle(servo_id, start_angle) != SERVO_OK) {
        return SERVO_MOTION_START_INVALID_ANGLE;
    }

    *motion = (ServoMotion){
        .servo_id = servo_id,
        .start_angle = start_angle,
        .target_angle = target_angle,
        .start_ms = now_ms,
        .duration_ms = duration_ms,
        .active = true
    };

    return SERVO_MOTION_START_OK;
}