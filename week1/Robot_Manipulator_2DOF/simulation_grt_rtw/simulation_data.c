/*
 * simulation_data.c
 *
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Code generation for model "simulation".
 *
 * Model version              : 1.153
 * Simulink Coder version : 23.2 (R2023b) 01-Aug-2023
 * C source code generated on : Sat Oct 26 17:49:58 2024
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "simulation.h"

/* Block parameters (default storage) */
P_simulation_T simulation_P = {
  /* Expression: -0.2
   * Referenced by: '<S3>/Constant1'
   */
  -0.2,

  /* Expression: 1.5
   * Referenced by: '<S3>/Constant2'
   */
  1.5,

  /* Expression: 0.4
   * Referenced by: '<S3>/Constant3'
   */
  0.4,

  /* Computed Parameter: TransferFcn_A
   * Referenced by: '<S3>/Transfer Fcn'
   */
  { -66.666666666666657, -1111.1111111111111 },

  /* Computed Parameter: TransferFcn_C
   * Referenced by: '<S3>/Transfer Fcn'
   */
  { 0.0, 1111.1111111111111 },

  /* Computed Parameter: TransferFcn1_A
   * Referenced by: '<S3>/Transfer Fcn1'
   */
  { -66.666666666666657, -1111.1111111111111 },

  /* Computed Parameter: TransferFcn1_C
   * Referenced by: '<S3>/Transfer Fcn1'
   */
  { 0.0, 1111.1111111111111 },

  /* Computed Parameter: DiscreteTimeIntegrator1_gainval
   * Referenced by: '<Root>/Discrete-Time Integrator1'
   */
  0.01,

  /* Expression: [0;0]
   * Referenced by: '<Root>/Discrete-Time Integrator1'
   */
  { 0.0, 0.0 },

  /* Computed Parameter: DiscreteTimeIntegrator_gainval
   * Referenced by: '<Root>/Discrete-Time Integrator'
   */
  0.01,

  /* Expression: [0;0]
   * Referenced by: '<Root>/Discrete-Time Integrator'
   */
  { 0.0, 0.0 },

  /* Expression: 1
   * Referenced by: '<Root>/Sine Wave'
   */
  1.0,

  /* Expression: 0
   * Referenced by: '<Root>/Sine Wave'
   */
  0.0,

  /* Expression: 0.2*pi
   * Referenced by: '<Root>/Sine Wave'
   */
  0.62831853071795862,

  /* Expression: 0
   * Referenced by: '<Root>/Sine Wave'
   */
  0.0,

  /* Expression: 1
   * Referenced by: '<Root>/Sine Wave1'
   */
  1.0,

  /* Expression: 0
   * Referenced by: '<Root>/Sine Wave1'
   */
  0.0,

  /* Expression: 0.2*pi
   * Referenced by: '<Root>/Sine Wave1'
   */
  0.62831853071795862,

  /* Expression: 0
   * Referenced by: '<Root>/Sine Wave1'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/Gain'
   */
  0.0,

  /* Expression: 0.0
   * Referenced by: '<Root>/Delay'
   */
  0.0,

  /* Expression: 0.0
   * Referenced by: '<Root>/Delay1'
   */
  0.0,

  /* Expression: 0.7
   * Referenced by: '<Root>/l3'
   */
  0.7,

  /* Expression: 0.5
   * Referenced by: '<Root>/l4'
   */
  0.5,

  /* Expression: 0.5
   * Referenced by: '<Root>/m3'
   */
  0.5,

  /* Expression: 0.3
   * Referenced by: '<Root>/m4'
   */
  0.3,

  /* Expression: 9.81
   * Referenced by: '<Root>/g1'
   */
  9.81,

  /* Expression: 12
   * Referenced by: '<Root>/Saturation1'
   */
  12.0,

  /* Expression: -12
   * Referenced by: '<Root>/Saturation1'
   */
  -12.0,

  /* Expression: pi/4
   * Referenced by: '<S3>/Sine Wave'
   */
  0.78539816339744828,

  /* Expression: 0
   * Referenced by: '<S3>/Sine Wave'
   */
  0.0,

  /* Expression: 0.2*pi
   * Referenced by: '<S3>/Sine Wave'
   */
  0.62831853071795862,

  /* Expression: 0
   * Referenced by: '<S3>/Sine Wave'
   */
  0.0,

  /* Expression: pi/2
   * Referenced by: '<S3>/Sine Wave1'
   */
  1.5707963267948966,

  /* Expression: 0
   * Referenced by: '<S3>/Sine Wave1'
   */
  0.0,

  /* Expression: 0.2*pi
   * Referenced by: '<S3>/Sine Wave1'
   */
  0.62831853071795862,

  /* Expression: 0
   * Referenced by: '<S3>/Sine Wave1'
   */
  0.0,

  /* Computed Parameter: ManualSwitch_CurrentSetting
   * Referenced by: '<S3>/Manual Switch'
   */
  0U
};
