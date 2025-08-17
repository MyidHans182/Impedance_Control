/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: battery.c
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

#include "battery.h"
#include "rtwtypes.h"

/* Block states (default storage) */
DW_battery_T battery_DW;

/* External inputs (root inport signals with default storage) */
ExtU_battery_T battery_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_battery_T battery_Y;

/* Real-time model */
static RT_MODEL_battery_T battery_M_;
RT_MODEL_battery_T *const battery_M = &battery_M_;
static void rate_scheduler(void);

/*
 *         This function updates active task flag for each subrate.
 *         The function is called at model base rate, hence the
 *         generated code self-manages all its subrates.
 */
static void rate_scheduler(void)
{
  /* Compute which subrates run during the next base time step.  Subrates
   * are an integer multiple of the base rate counter.  Therefore, the subtask
   * counter is reset when it reaches its limit (zero means run).
   */
  (battery_M->Timing.TaskCounters.TID[1])++;
  if ((battery_M->Timing.TaskCounters.TID[1]) > 99) {/* Sample time: [1.0s, 0.0s] */
    battery_M->Timing.TaskCounters.TID[1] = 0;
  }
}

/* Model step function */
void battery_step(void)
{
  real_T rtb_Gain;
  if (battery_M->Timing.TaskCounters.TID[1] == 0) {
    /* Gain: '<Root>/Gain' incorporates:
     *  Inport: '<Root>/In1'
     */
    rtb_Gain = 0.00027777777777777778 * battery_U.In1;

    /* Outputs for Iterator SubSystem: '<Root>/SOC Estimator (Coulomb Counting)' incorporates:
     *  ForEach: '<S1>/For Each'
     */
    /* DiscreteIntegrator: '<S3>/Integrator' incorporates:
     *  Inport: '<Root>/In2'
     */
    if (battery_DW.CoreSubsys[0].Integrator_IC_LOADING != 0) {
      battery_DW.CoreSubsys[0].Integrator_DSTATE = battery_U.In2;
    }

    /* ForEachSliceAssignment generated from: '<S1>/SOC' incorporates:
     *  DiscreteIntegrator: '<S3>/Integrator'
     */
    battery_Y.Out1 = battery_DW.CoreSubsys[0].Integrator_DSTATE;

    /* Update for DiscreteIntegrator: '<S3>/Integrator' incorporates:
     *  ForEachSliceSelector generated from: '<S1>/Current'
     *  Gain: '<S1>/Gain'
     */
    battery_DW.CoreSubsys[0].Integrator_IC_LOADING = 0U;
    battery_DW.CoreSubsys[0].Integrator_DSTATE += 1.02880658436214E-5 * rtb_Gain;

    /* End of Outputs for SubSystem: '<Root>/SOC Estimator (Coulomb Counting)' */
  }

  rate_scheduler();
}

/* Model initialize function */
void battery_initialize(void)
{
  /* SystemInitialize for Iterator SubSystem: '<Root>/SOC Estimator (Coulomb Counting)' */
  /* InitializeConditions for DiscreteIntegrator: '<S3>/Integrator' */
  battery_DW.CoreSubsys[0].Integrator_IC_LOADING = 1U;

  /* End of SystemInitialize for SubSystem: '<Root>/SOC Estimator (Coulomb Counting)' */
}

/* Model terminate function */
void battery_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
