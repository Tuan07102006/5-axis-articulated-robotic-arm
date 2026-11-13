#include <assert.h>
#include <stdio.h>
#include "servo_motion.h"

static float last_angle;
static unsigned set_angle_calls;

Servo_Status Servo_SetAngle(uint8_t servo_id, float angle)
{
    assert(servo_id == 0U);
    last_angle = angle;
    ++set_angle_calls;
    return SERVO_OK;
}

int main(void)
{
    assert(ServoMotion_Interpolate(90.0f, 100.0f,    0U, 1000U) == 90.0f);
    assert(ServoMotion_Interpolate(90.0f, 100.0f,  250U, 1000U) == 92.5f);
    assert(ServoMotion_Interpolate(90.0f, 100.0f, 1000U, 1000U) == 100.0f);
    assert(ServoMotion_Interpolate(90.0f, 100.0f, 1500U, 1000U) == 100.0f);
    assert(ServoMotion_Interpolate(100.0f, 90.0f,  250U, 1000U) == 97.5f);
    assert(ServoMotion_Interpolate(90.0f, 100.0f,    0U,    0U) == 100.0f);

    ServoMotion motion = {
        .servo_id = 0U,
        .start_angle = 90.0f,
        .target_angle = 100.0f,
        .start_ms = 5000U,
        .duration_ms = 1000U,
        .active = true
    };

    assert(ServoMotion_Update(&motion, 5250U) == SERVO_OK);
    assert(last_angle == 92.5f);
    assert(motion.active);

    assert(ServoMotion_Update(&motion, 6000U) == SERVO_OK);
    assert(last_angle == 100.0f);
    assert(!motion.active);

    assert(ServoMotion_Update(&motion, 6020U) == SERVO_OK);
    assert(set_angle_calls == 2U);

    puts("Servo motion tests passed");
    return 0;
}