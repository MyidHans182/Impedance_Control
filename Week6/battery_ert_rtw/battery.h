/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: battery.h
 *
 * Code generated for Simulink model 'battery'.
 *
 * Model version                  : 1.1
 * Simulink Coder version         : 23.2 (R2023b) 01-Aug-2023
 * C/C++ source code generated on : Mon Nov 25 15:46:01 2024
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef RTW_HEADER_battery_h_
#define RTW_HEADER_battery_h_
#ifndef battery_COMMON_INCLUDES_
#define battery_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* battery_COMMON_INCLUDES_ */

#include "battery_types.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block states (default storage) for system '<Root>/SOC Estimator (Coulomb Counting)' */
typedef struct {
  real_T Integrator_DSTATE;            /* '<S3>/Integrator' */
  uint8_T Integrator_IC_LOADING;       /* '<S3>/Integrator' */
} DW_CoreSubsys_battery_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  DW_CoreSubsys_battery_T CoreSubsys[1];
                                 /* '<Root>/SOC Estimator (Coulomb Counting)' */
} DW_battery_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T In1;                          /* '<Root>/In1' */
  real_T In2;                          /* '<Root>/In2' */
} ExtU_battery_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real_T Out1;                         /* '<Root>/Out1' */
} ExtY_battery_T;

/* Real-time Model Data Structure */
struct tag_RTM_battery_T {
  const char_T * volatile errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    struct {
      uint8_T TID[2];
    } TaskCounters;
  } Timing;
};

/* Block states (default storage) */
extern DW_battery_T battery_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_battery_T battery_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_battery_T battery_Y;

/* Model entry point functions */
extern void battery_initialize(void);
extern void battery_step(void);
extern void battery_terminate(void);

/* Real-time Model object */
extern RT_MODEL_battery_T *const battery_M;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'battery'
 * '<S1>'   : 'battery/SOC Estimator (Coulomb Counting)'
 * '<S2>'   : 'battery/SOC Estimator (Coulomb Counting)/Integrator'
 * '<S3>'   : 'battery/SOC Estimator (Coulomb Counting)/Integrator/Discrete'
 */
#endif                                 /* RTW_HEADER_battery_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
