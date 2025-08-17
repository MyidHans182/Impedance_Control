/*
 * Open_loop_EHPS_v2020_data.c
 *
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Code generation for model "Open_loop_EHPS_v2020".
 *
 * Model version              : 8.22
 * Simulink Coder version : 23.2 (R2023b) 01-Aug-2023
 * C source code generated on : Mon Nov 18 15:16:54 2024
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Open_loop_EHPS_v2020.h"

/* Block parameters (default storage) */
P_Open_loop_EHPS_v2020_T Open_loop_EHPS_v2020_P = {
  /* Variable: Ps
   * Referenced by:
   *   '<S3>/Integrator2'
   *   '<S3>/Integrator3'
   *   '<S4>/Integrator2'
   *   '<S4>/Integrator3'
   *   '<S8>/Integrator2'
   *   '<S8>/Integrator3'
   */
  1.0E+7,

  /* Variable: Pt
   * Referenced by:
   *   '<S3>/Integrator2'
   *   '<S3>/Integrator3'
   *   '<S4>/Integrator2'
   *   '<S4>/Integrator3'
   *   '<S8>/Integrator2'
   *   '<S8>/Integrator3'
   */
  100000.0,

  /* Mask Parameter: PIDController_D
   * Referenced by: '<S39>/Derivative Gain'
   */
  0.1,

  /* Mask Parameter: PIDController2DOF_D
   * Referenced by: '<S89>/Derivative Gain'
   */
  0.0,

  /* Mask Parameter: PIDController_I
   * Referenced by: '<S42>/Integral Gain'
   */
  100.0,

  /* Mask Parameter: PIDController2DOF_I
   * Referenced by: '<S92>/Integral Gain'
   */
  1.0,

  /* Mask Parameter: PIDController_InitialConditionF
   * Referenced by: '<S40>/Filter'
   */
  0.0,

  /* Mask Parameter: PIDController2DOF_InitialCondit
   * Referenced by: '<S90>/Filter'
   */
  0.0,

  /* Mask Parameter: PIDController_InitialConditio_j
   * Referenced by: '<S45>/Integrator'
   */
  0.0,

  /* Mask Parameter: PIDController2DOF_InitialCond_d
   * Referenced by: '<S95>/Integrator'
   */
  0.0,

  /* Mask Parameter: PIDController_N
   * Referenced by: '<S48>/Filter Coefficient'
   */
  1000.0,

  /* Mask Parameter: PIDController2DOF_N
   * Referenced by: '<S98>/Filter Coefficient'
   */
  100.0,

  /* Mask Parameter: PIDController_P
   * Referenced by: '<S50>/Proportional Gain'
   */
  1000.0,

  /* Mask Parameter: PIDController2DOF_c
   * Referenced by: '<S111>/Setpoint Weighting (Derivative)'
   */
  1.0,

  /* Expression: 0
   * Referenced by: '<S4>/Integrator'
   */
  0.0,

  /* Expression: 60*pi/180
   * Referenced by: '<S4>/Integrator'
   */
  1.0471975511965976,

  /* Expression: -60*pi/180
   * Referenced by: '<S4>/Integrator'
   */
  -1.0471975511965976,

  /* Expression: 0
   * Referenced by: '<S3>/Integrator'
   */
  0.0,

  /* Computed Parameter: Integrator_gainval
   * Referenced by: '<S45>/Integrator'
   */
  0.0001,

  /* Computed Parameter: Filter_gainval
   * Referenced by: '<S40>/Filter'
   */
  0.0001,

  /* Expression: 300
   * Referenced by: '<Root>/Saturation3'
   */
  300.0,

  /* Expression: -300
   * Referenced by: '<Root>/Saturation3'
   */
  -300.0,

  /* Expression: 1
   * Referenced by: '<Root>/Gain'
   */
  1.0,

  /* Expression: 0
   * Referenced by: '<S3>/Integrator1'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/Unit Delay2'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/Unit Delay1'
   */
  0.0,

  /* Expression: 5.8442e-6
   * Referenced by: '<S9>/A1'
   */
  5.8442E-6,

  /* Expression: 1
   * Referenced by: '<S9>/Gain6'
   */
  1.0,

  /* Expression: 5.8442e-6
   * Referenced by: '<S9>/A2'
   */
  5.8442E-6,

  /* Expression: 1
   * Referenced by: '<S9>/Gain7'
   */
  1.0,

  /* Expression: 0.5
   * Referenced by: '<S9>/L'
   */
  0.5,

  /* Expression: 0.2
   * Referenced by: '<S9>/inertia J'
   */
  0.2,

  /* Expression: 10
   * Referenced by: '<S9>/b1*x2'
   */
  10.0,

  /* Expression: 1
   * Referenced by: '<S9>/Gain4'
   */
  1.0,

  /* Expression: 10
   * Referenced by: '<S9>/b2*sign(x2)'
   */
  10.0,

  /* Expression: 1
   * Referenced by: '<S9>/Gain5'
   */
  1.0,

  /* Expression: 1.544*10^-7
   * Referenced by: '<S9>/Dp=D*eta'
   */
  1.544E-7,

  /* Expression: 10
   * Referenced by: '<S9>/lambda'
   */
  10.0,

  /* Expression: 1
   * Referenced by: '<S9>/Gain3'
   */
  1.0,

  /* Expression: 1.5e9
   * Referenced by: '<S9>/beta'
   */
  1.5E+9,

  /* Expression: 0
   * Referenced by: '<S9>/Ct2'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S9>/Gain'
   */
  0.0,

  /* Expression: 6
   * Referenced by: '<S9>/Step1'
   */
  6.0,

  /* Expression: 0
   * Referenced by: '<S9>/Step1'
   */
  0.0,

  /* Expression: 4.267e-12
   * Referenced by: '<S9>/Step1'
   */
  4.267E-12,

  /* Expression: 1
   * Referenced by: '<S9>/Gain1'
   */
  1.0,

  /* Expression: 0
   * Referenced by: '<S9>/Ct0'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S9>/Gain2'
   */
  0.0,

  /* Expression: 1
   * Referenced by: '<S9>/Kpump'
   */
  1.0,

  /* Expression: 5
   * Referenced by: '<S9>/ref'
   */
  5.0,

  /* Expression: 0
   * Referenced by: '<S9>/ref'
   */
  0.0,

  /* Expression: 2*pi/1.5
   * Referenced by: '<S9>/ref'
   */
  4.1887902047863905,

  /* Computed Parameter: ref_Hsin
   * Referenced by: '<S9>/ref'
   */
  0.00041887900822924594,

  /* Computed Parameter: ref_HCos
   * Referenced by: '<S9>/ref'
   */
  0.99999991227018437,

  /* Computed Parameter: ref_PSin
   * Referenced by: '<S9>/ref'
   */
  -0.00041887900822924594,

  /* Computed Parameter: ref_PCos
   * Referenced by: '<S9>/ref'
   */
  0.99999991227018437,

  /* Expression: 2
   * Referenced by: '<S9>/ref1'
   */
  2.0,

  /* Expression: 0
   * Referenced by: '<S9>/ref1'
   */
  0.0,

  /* Expression: 2*pi/2.5
   * Referenced by: '<S9>/ref1'
   */
  2.5132741228718345,

  /* Computed Parameter: ref1_Hsin
   * Referenced by: '<S9>/ref1'
   */
  0.00025132740964131455,

  /* Computed Parameter: ref1_HCos
   * Referenced by: '<S9>/ref1'
   */
  0.99999996841726613,

  /* Computed Parameter: ref1_PSin
   * Referenced by: '<S9>/ref1'
   */
  0.7069290435385267,

  /* Computed Parameter: ref1_PCos
   * Referenced by: '<S9>/ref1'
   */
  0.70728447416983764,

  /* Expression: 0
   * Referenced by: '<S9>/Gain9'
   */
  0.0,

  /* Expression: 12
   * Referenced by: '<S9>/Step2'
   */
  12.0,

  /* Expression: 0
   * Referenced by: '<S9>/Step2'
   */
  0.0,

  /* Expression: -20
   * Referenced by: '<S9>/Step2'
   */
  -20.0,

  /* Expression: 1
   * Referenced by: '<S9>/Gain8'
   */
  1.0,

  /* Expression: 0
   * Referenced by: '<S3>/Delay27'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S3>/Delay28'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S3>/Delay29'
   */
  0.0,

  /* Computed Parameter: DiscreteTimeIntegrator8_gainval
   * Referenced by: '<S3>/Discrete-Time Integrator8'
   */
  0.0001,

  /* Expression: 0
   * Referenced by: '<S3>/Discrete-Time Integrator8'
   */
  0.0,

  /* Computed Parameter: DiscreteTimeIntegrator9_gainval
   * Referenced by: '<S3>/Discrete-Time Integrator9'
   */
  0.0001,

  /* Expression: 0
   * Referenced by: '<S3>/Discrete-Time Integrator9'
   */
  0.0,

  /* Expression: 5
   * Referenced by: '<S3>/choice1'
   */
  5.0,

  /* Expression: 10
   * Referenced by: '<S3>/choice3'
   */
  10.0,

  /* Expression: 5
   * Referenced by: '<S3>/choice4'
   */
  5.0,

  /* Expression: 0
   * Referenced by: '<S4>/Delay27'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S4>/Delay28'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S4>/Delay29'
   */
  0.0,

  /* Computed Parameter: DiscreteTimeIntegrator8_gainv_b
   * Referenced by: '<S4>/Discrete-Time Integrator8'
   */
  0.0001,

  /* Expression: 0
   * Referenced by: '<S4>/Discrete-Time Integrator8'
   */
  0.0,

  /* Computed Parameter: DiscreteTimeIntegrator9_gainv_p
   * Referenced by: '<S4>/Discrete-Time Integrator9'
   */
  0.0001,

  /* Expression: 0
   * Referenced by: '<S4>/Discrete-Time Integrator9'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S4>/Integrator1'
   */
  0.0,

  /* Expression: 5
   * Referenced by: '<S4>/choice1'
   */
  5.0,

  /* Expression: 10
   * Referenced by: '<S4>/choice3'
   */
  10.0,

  /* Expression: 5
   * Referenced by: '<S4>/choice4'
   */
  5.0,

  /* Expression: 12
   * Referenced by: '<Root>/Sine Wave'
   */
  12.0,

  /* Expression: 0
   * Referenced by: '<Root>/Sine Wave'
   */
  0.0,

  /* Expression: 2*pi/5
   * Referenced by: '<Root>/Sine Wave'
   */
  1.2566370614359172,

  /* Computed Parameter: SineWave_Hsin
   * Referenced by: '<Root>/Sine Wave'
   */
  0.00012566370581285812,

  /* Computed Parameter: SineWave_HCos
   * Referenced by: '<Root>/Sine Wave'
   */
  0.99999999210431645,

  /* Computed Parameter: SineWave_PSin
   * Referenced by: '<Root>/Sine Wave'
   */
  -0.00012566370581285812,

  /* Computed Parameter: SineWave_PCos
   * Referenced by: '<Root>/Sine Wave'
   */
  0.99999999210431645,

  /* Expression: 0
   * Referenced by: '<S8>/Integrator'
   */
  0.0,

  /* Expression: 60*pi/180
   * Referenced by: '<S8>/Integrator'
   */
  1.0471975511965976,

  /* Expression: -60*pi/180
   * Referenced by: '<S8>/Integrator'
   */
  -1.0471975511965976,

  /* Expression: 1
   * Referenced by: '<S8>/Gain'
   */
  1.0,

  /* Expression: 0
   * Referenced by: '<S8>/Integrator1'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S8>/Delay27'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S8>/Delay28'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S8>/Delay29'
   */
  0.0,

  /* Computed Parameter: DiscreteTimeIntegrator8_gainv_c
   * Referenced by: '<S8>/Discrete-Time Integrator8'
   */
  0.0001,

  /* Expression: 0
   * Referenced by: '<S8>/Discrete-Time Integrator8'
   */
  0.0,

  /* Computed Parameter: DiscreteTimeIntegrator9_gainv_l
   * Referenced by: '<S8>/Discrete-Time Integrator9'
   */
  0.0001,

  /* Expression: 0
   * Referenced by: '<S8>/Discrete-Time Integrator9'
   */
  0.0,

  /* Expression: 5
   * Referenced by: '<S8>/choice1'
   */
  5.0,

  /* Expression: 10
   * Referenced by: '<S8>/choice3'
   */
  10.0,

  /* Expression: 5
   * Referenced by: '<S8>/choice4'
   */
  5.0
};
