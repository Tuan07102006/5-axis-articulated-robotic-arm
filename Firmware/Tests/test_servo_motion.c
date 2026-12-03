#include <assert.h>
#include <stdio.h>

#include "servo_motion.h"
#include "bsp_servo_pwm.h"

static unsigned pwm_calls;

BSP_ServoPWM_Status BSP_ServoPWM_SetPulse(uint8_t servo_id, uint16_t pulse_us)
{
    assert(servo_id == 0U);
    assert(pulse_us >= 1000U && pulse_us <= 2000U);
    ++pwm_calls;
    return BSP_SERVO_PWM_OK;
}

int main(void)
{
    assert(ServoMotion_Interpolate(90.0f, 100.0f, 0U, 1000U) == 90.0f);
    assert(ServoMotion_Interpolate(90.0f, 100.0f, 250U, 1000U) == 92.5f);
    assert(ServoMotion_Interpolate(90.0f, 100.0f, 1000U, 1000U) == 100.0f);
    assert(ServoMotion_Interpolate(90.0f, 100.0f, 1500U, 1000U) == 100.0f);
    assert(ServoMotion_Interpolate(100.0f, 90.0f, 250U, 1000U) == 97.5f);
    assert(ServoMotion_Interpolate(90.0f, 100.0f, 0U, 0U) == 100.0f);

    Servo_Init();
    assert(Servo_SetAngle(0U, 90.0f) == SERVO_OK);

    ServoMotion motion = {0};

    assert(ServoMotion_Start(&motion, SERVO_COUNT, 100.0f, 1000U, 5000U)
           == SERVO_MOTION_START_INVALID_ID);
    assert(ServoMotion_Start(&motion, 0U, 200.0f, 1000U, 5000U)
           == SERVO_MOTION_START_INVALID_ANGLE);
    assert(ServoMotion_Start(&motion, 0U, 100.0f, 0U, 5000U)
           == SERVO_MOTION_START_INVALID_ARGUMENT);
    assert(!motion.active && pwm_calls == 1U);

    assert(ServoMotion_Start(&motion, 0U, 100.0f, 1000U, 5000U)
           == SERVO_MOTION_START_OK);
    assert(ServoMotion_Start(&motion, 0U, 150.0f, 500U, 5100U)
           == SERVO_MOTION_START_BUSY);
    assert(pwm_calls == 1U);

    assert(ServoMotion_Update(&motion, 5250U) == SERVO_OK);
    assert(Servo_GetAngle(0U) == 92.5f && motion.active);

    assert(ServoMotion_Update(&motion, 6000U) == SERVO_OK);
    assert(Servo_GetAngle(0U) == 100.0f && !motion.active);

    assert(ServoMotion_Update(&motion, 6020U) == SERVO_OK);
    assert(pwm_calls == 3U);

    assert(ServoMotion_Start(&motion, 0U, 90.0f, 500U, 6020U)
           == SERVO_MOTION_START_OK);
    assert(motion.start_angle == 100.0f);

    assert(ServoMotion_Update(&motion, 6270U) == SERVO_OK);
    assert(Servo_GetAngle(0U) == 95.0f && motion.active);

    assert(ServoMotion_Update(&motion, 6520U) == SERVO_OK);
    assert(Servo_GetAngle(0U) == 90.0f && !motion.active);

    puts("Servo motion tests passed");
    return 0;
}