/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: AE_Project_v3.c
 *
 * Code generated for Simulink model 'AE_Project_v3'.
 *
 * Model version                  : 1.28
 * Simulink Coder version         : 26.1 (R2026a) 20-Nov-2025
 * C/C++ source code generated on : Mon Jun  1 15:37:10 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-A (32-bit)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "AE_Project_v3.h"
#include "MW_gpio.h"
#include "MW_pigs.h"
#include "linuxTimeLogger.h"
#include "MW_Raspi_PulseIn.h"
#include "rtwtypes.h"
#include <math.h>
#include "AE_Project_v3_private.h"

/* Named constants for Chart: '<Root>/Chart' */
#define AE_Project_v3_IN_ALL_OFF       (1U)
#define AE_Project_v3_IN_AMBIENT_ON    (2U)
#define AE_Project_v3_IN_BOTH_ON       (3U)
#define AE_Project_v3_IN_INTERIOR_ON   (4U)

/* Block signals (default storage) */
B_AE_Project_v3_T AE_Project_v3_B;

/* Block states (default storage) */
DW_AE_Project_v3_T AE_Project_v3_DW;

/* Real-time model */
static RT_MODEL_AE_Project_v3_T AE_Project_v3_M_;
RT_MODEL_AE_Project_v3_T *const AE_Project_v3_M = &AE_Project_v3_M_;

/* Model step function */
void AE_Project_v3_step(void)
{
  real_T lastSin_tmp;
  int32_T interior_led;
  uint32_T duration;
  uint8_T ambient_active;

  /* Reshape: '<Root>/Reshape' incorporates:
   *  MATLABSystem: '<Root>/LDR'
   * */
  EXT_GPIO_read(22U, &AE_Project_v3_B.Reshape);

  /* MATLABSystem: '<Root>/IR' */
  EXT_GPIO_read(17U, &AE_Project_v3_B.IR);

  /* Chart: '<Root>/Chart' */
  if (AE_Project_v3_DW.is_active_c3_AE_Project_v3 == 0) {
    AE_Project_v3_DW.is_active_c3_AE_Project_v3 = 1U;
    AE_Project_v3_DW.is_c3_AE_Project_v3 = AE_Project_v3_IN_ALL_OFF;
    interior_led = 0;
    ambient_active = 0U;
  } else {
    switch (AE_Project_v3_DW.is_c3_AE_Project_v3) {
     case AE_Project_v3_IN_ALL_OFF:
      interior_led = 0;
      ambient_active = 0U;
      if (!AE_Project_v3_B.IR && AE_Project_v3_B.Reshape) {
        AE_Project_v3_DW.is_c3_AE_Project_v3 = AE_Project_v3_IN_AMBIENT_ON;
        ambient_active = 1U;
      } else if (AE_Project_v3_B.IR && AE_Project_v3_B.Reshape) {
        AE_Project_v3_DW.is_c3_AE_Project_v3 = AE_Project_v3_IN_BOTH_ON;
        interior_led = 1;
        ambient_active = 1U;
      } else if (AE_Project_v3_B.IR && !AE_Project_v3_B.Reshape) {
        AE_Project_v3_DW.is_c3_AE_Project_v3 = AE_Project_v3_IN_INTERIOR_ON;
        interior_led = 1;
      }
      break;

     case AE_Project_v3_IN_AMBIENT_ON:
      interior_led = 0;
      ambient_active = 1U;
      if (AE_Project_v3_B.IR && AE_Project_v3_B.Reshape) {
        AE_Project_v3_DW.is_c3_AE_Project_v3 = AE_Project_v3_IN_BOTH_ON;
        interior_led = 1;
      } else if (!AE_Project_v3_B.IR && !AE_Project_v3_B.Reshape) {
        AE_Project_v3_DW.is_c3_AE_Project_v3 = AE_Project_v3_IN_ALL_OFF;
        ambient_active = 0U;
      }
      break;

     case AE_Project_v3_IN_BOTH_ON:
      interior_led = 1;
      ambient_active = 1U;
      if (!AE_Project_v3_B.IR && AE_Project_v3_B.Reshape) {
        AE_Project_v3_DW.is_c3_AE_Project_v3 = AE_Project_v3_IN_AMBIENT_ON;
        interior_led = 0;
      } else if (AE_Project_v3_B.IR && !AE_Project_v3_B.Reshape) {
        AE_Project_v3_DW.is_c3_AE_Project_v3 = AE_Project_v3_IN_INTERIOR_ON;
        ambient_active = 0U;
      }
      break;

     default:
      /* case IN_INTERIOR_ON: */
      interior_led = 1;
      ambient_active = 0U;
      if (!AE_Project_v3_B.IR && !AE_Project_v3_B.Reshape) {
        AE_Project_v3_DW.is_c3_AE_Project_v3 = AE_Project_v3_IN_ALL_OFF;
        interior_led = 0;
      } else if (AE_Project_v3_B.IR && AE_Project_v3_B.Reshape) {
        AE_Project_v3_DW.is_c3_AE_Project_v3 = AE_Project_v3_IN_BOTH_ON;
        ambient_active = 1U;
      }
      break;
    }
  }

  /* End of Chart: '<Root>/Chart' */

  /* Sin: '<Root>/Sine Wave' */
  if (AE_Project_v3_DW.systemEnable != 0) {
    lastSin_tmp = AE_Project_v3_P.SineWave_Freq *
      ((AE_Project_v3_M->Timing.clockTick0) * 0.1);
    AE_Project_v3_DW.lastSin = sin(lastSin_tmp);
    AE_Project_v3_DW.lastCos = cos(lastSin_tmp);
    AE_Project_v3_DW.systemEnable = 0;
  }

  /* Product: '<Root>/Product' incorporates:
   *  Gain: '<Root>/Gain'
   *  Sin: '<Root>/Sine Wave'
   */
  lastSin_tmp = (((AE_Project_v3_DW.lastSin * AE_Project_v3_P.SineWave_PCos +
                   AE_Project_v3_DW.lastCos * AE_Project_v3_P.SineWave_PSin) *
                  AE_Project_v3_P.SineWave_HCos + (AE_Project_v3_DW.lastCos *
    AE_Project_v3_P.SineWave_PCos - AE_Project_v3_DW.lastSin *
    AE_Project_v3_P.SineWave_PSin) * AE_Project_v3_P.SineWave_Hsin) *
                 AE_Project_v3_P.SineWave_Amp + AE_Project_v3_P.SineWave_Bias) *
    AE_Project_v3_P.Gain_Gain * (real_T)ambient_active;

  /* Start for MATLABSystem: '<Root>/Ambient' */
  if (!(lastSin_tmp <= 1.0)) {
    lastSin_tmp = 1.0;
  }

  if (!(lastSin_tmp >= 0.0)) {
    lastSin_tmp = 0.0;
  }

  /* MATLABSystem: '<Root>/Ambient' */
  EXT_PWMBlock_setDutyCycle(AE_Project_v3_DW.obj.PinNumber, lastSin_tmp);

  /* MATLABSystem: '<Root>/Interior' */
  EXT_GPIO_write(27U, (uint8_T)interior_led);

  /* MATLABSystem: '<Root>/Ultrasonic Sensor' */
  MW_UltrasonicRead(&duration, 1, 25U, 6U, 10, 5);

  /* Gain: '<Root>/Gain1' incorporates:
   *  MATLABSystem: '<Root>/Ultrasonic Sensor'
   * */
  AE_Project_v3_B.Gain1 = (real_T)duration * 0.000343 / 2.0 *
    AE_Project_v3_P.Gain1_Gain;

  /* Update for Sin: '<Root>/Sine Wave' */
  lastSin_tmp = AE_Project_v3_DW.lastSin;
  AE_Project_v3_DW.lastSin = AE_Project_v3_DW.lastSin *
    AE_Project_v3_P.SineWave_HCos + AE_Project_v3_DW.lastCos *
    AE_Project_v3_P.SineWave_Hsin;
  AE_Project_v3_DW.lastCos = AE_Project_v3_DW.lastCos *
    AE_Project_v3_P.SineWave_HCos - lastSin_tmp * AE_Project_v3_P.SineWave_Hsin;

  /* Update absolute time for base rate */
  /* The "clockTick0" counts the number of times the code of this task has
   * been executed. The resolution of this integer timer is 0.1, which is the step size
   * of the task. Size of "clockTick0" ensures timer will not overflow during the
   * application lifespan selected.
   */
  AE_Project_v3_M->Timing.clockTick0++;
}

/* Model initialize function */
void AE_Project_v3_initialize(void)
{
  /* Registration code */
  rtmSetTFinal(AE_Project_v3_M, -1);

  /* External mode info */
  AE_Project_v3_M->Sizes.checksums[0] = (1841355414U);
  AE_Project_v3_M->Sizes.checksums[1] = (2747128394U);
  AE_Project_v3_M->Sizes.checksums[2] = (2407419521U);
  AE_Project_v3_M->Sizes.checksums[3] = (37551041U);

  {
    static const sysRanDType rtAlwaysEnabled = SUBSYS_RAN_BC_ENABLE;
    static RTWExtModeInfo rt_ExtModeInfo;
    static const sysRanDType *systemRan[7];
    AE_Project_v3_M->extModeInfo = (&rt_ExtModeInfo);
    rteiSetSubSystemActiveVectorAddresses(&rt_ExtModeInfo, systemRan);
    systemRan[0] = &rtAlwaysEnabled;
    systemRan[1] = &rtAlwaysEnabled;
    systemRan[2] = &rtAlwaysEnabled;
    systemRan[3] = &rtAlwaysEnabled;
    systemRan[4] = &rtAlwaysEnabled;
    systemRan[5] = &rtAlwaysEnabled;
    systemRan[6] = &rtAlwaysEnabled;
    rteiSetModelMappingInfoPtr(AE_Project_v3_M->extModeInfo,
      &AE_Project_v3_M->SpecialInfo.mappingInfo);
    rteiSetChecksumsPtr(AE_Project_v3_M->extModeInfo,
                        AE_Project_v3_M->Sizes.checksums);
    rteiSetTFinalTicks(AE_Project_v3_M->extModeInfo, -1);
  }

  {
    int32_T ret;
    char_T b[45];
    static const char_T b_0[45] =
      "Unable to configure pin %u for PWM output.\\n";

    /* Start for MATLABSystem: '<Root>/LDR' */
    AE_Project_v3_DW.obj_j.matlabCodegenIsDeleted = false;
    AE_Project_v3_DW.obj_j.isInitialized = 1;
    EXT_GPIO_init(22U, false);
    AE_Project_v3_DW.obj_j.isSetupComplete = true;

    /* Start for MATLABSystem: '<Root>/IR' */
    AE_Project_v3_DW.obj_i.matlabCodegenIsDeleted = false;
    AE_Project_v3_DW.obj_i.isInitialized = 1;
    EXT_GPIO_init(17U, false);
    AE_Project_v3_DW.obj_i.isSetupComplete = true;

    /* Start for MATLABSystem: '<Root>/Ambient' */
    AE_Project_v3_DW.obj.matlabCodegenIsDeleted = false;
    AE_Project_v3_DW.obj.isInitialized = 1;
    AE_Project_v3_DW.obj.PinNumber = 23U;
    ret = EXT_PWMBlock_init(23U, 500U, 0.0);
    if (ret != 0) {
      for (ret = 0; ret < 45; ret++) {
        b[ret] = b_0[ret];
      }

      printf(&b[0], 23U);
    }

    AE_Project_v3_DW.obj.isSetupComplete = true;

    /* End of Start for MATLABSystem: '<Root>/Ambient' */

    /* Start for MATLABSystem: '<Root>/Interior' */
    AE_Project_v3_DW.obj_n.matlabCodegenIsDeleted = false;
    AE_Project_v3_DW.obj_n.isInitialized = 1;
    EXT_GPIO_init(27U, true);
    AE_Project_v3_DW.obj_n.isSetupComplete = true;

    /* Start for MATLABSystem: '<Root>/Ultrasonic Sensor' */
    AE_Project_v3_DW.obj_jv.matlabCodegenIsDeleted = false;
    AE_Project_v3_DW.obj_jv.isInitialized = 1;
    EXT_GPIO_init(25U, 1);
    EXT_GPIO_init(6U, 0);
    AE_Project_v3_DW.obj_jv.isSetupComplete = true;

    /* Enable for Sin: '<Root>/Sine Wave' */
    AE_Project_v3_DW.systemEnable = 1;
  }
}

/* Model terminate function */
void AE_Project_v3_terminate(void)
{
  /* Terminate for MATLABSystem: '<Root>/LDR' */
  if (!AE_Project_v3_DW.obj_j.matlabCodegenIsDeleted) {
    AE_Project_v3_DW.obj_j.matlabCodegenIsDeleted = true;
    if ((AE_Project_v3_DW.obj_j.isInitialized == 1) &&
        AE_Project_v3_DW.obj_j.isSetupComplete) {
      EXT_GPIO_terminate(22U);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/LDR' */

  /* Terminate for MATLABSystem: '<Root>/IR' */
  if (!AE_Project_v3_DW.obj_i.matlabCodegenIsDeleted) {
    AE_Project_v3_DW.obj_i.matlabCodegenIsDeleted = true;
    if ((AE_Project_v3_DW.obj_i.isInitialized == 1) &&
        AE_Project_v3_DW.obj_i.isSetupComplete) {
      EXT_GPIO_terminate(17U);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/IR' */

  /* Terminate for MATLABSystem: '<Root>/Ambient' */
  if (!AE_Project_v3_DW.obj.matlabCodegenIsDeleted) {
    AE_Project_v3_DW.obj.matlabCodegenIsDeleted = true;
    if ((AE_Project_v3_DW.obj.isInitialized == 1) &&
        AE_Project_v3_DW.obj.isSetupComplete) {
      EXT_PWMBlock_terminate(AE_Project_v3_DW.obj.PinNumber);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Ambient' */

  /* Terminate for MATLABSystem: '<Root>/Interior' */
  if (!AE_Project_v3_DW.obj_n.matlabCodegenIsDeleted) {
    AE_Project_v3_DW.obj_n.matlabCodegenIsDeleted = true;
    if ((AE_Project_v3_DW.obj_n.isInitialized == 1) &&
        AE_Project_v3_DW.obj_n.isSetupComplete) {
      EXT_GPIO_terminate(27U);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Interior' */

  /* Terminate for MATLABSystem: '<Root>/Ultrasonic Sensor' */
  if (!AE_Project_v3_DW.obj_jv.matlabCodegenIsDeleted) {
    AE_Project_v3_DW.obj_jv.matlabCodegenIsDeleted = true;
    if ((AE_Project_v3_DW.obj_jv.isInitialized == 1) &&
        AE_Project_v3_DW.obj_jv.isSetupComplete) {
      EXT_GPIO_terminate(6U);
      EXT_GPIO_terminate(25U);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Ultrasonic Sensor' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
