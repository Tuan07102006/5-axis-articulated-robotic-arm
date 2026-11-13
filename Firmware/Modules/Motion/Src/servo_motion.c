#include "servo_motion.h"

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