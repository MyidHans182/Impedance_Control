/*
 * Robot_2DOF_25_03_data.c
 *
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Code generation for model "Robot_2DOF_25_03".
 *
 * Model version              : 1.7
 * Simulink Coder version : 23.2 (R2023b) 01-Aug-2023
 * C source code generated on : Thu Mar 27 15:03:40 2025
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Robot_2DOF_25_03.h"

/* Block parameters (default storage) */
P_Robot_2DOF_25_03_T Robot_2DOF_25_03_P = {
  /* Mask Parameter: DiscreteDerivative_ICPrevScaled
   * Referenced by: '<S1>/UD'
   */
  0.0,

  /* Mask Parameter: DiscreteDerivative1_ICPrevScale
   * Referenced by: '<S2>/UD'
   */
  0.0,

  /* Expression: 0.6
   * Referenced by: '<Root>/xA'
   */
  0.6,

  /* Expression: 0.49
   * Referenced by: '<Root>/yA'
   */
  0.49,

  /* Expression: 0.6
   * Referenced by: '<Root>/xB'
   */
  0.6,

  /* Expression: 0.35
   * Referenced by: '<Root>/yB'
   */
  0.35,

  /* Expression: 0
   * Referenced by: '<Root>/v0'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/vf'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<Root>/t0'
   */
  0.0,

  /* Expression: 10
   * Referenced by: '<Root>/tf'
   */
  10.0,

  /* Expression: 1
   * Referenced by: '<Root>/Constant'
   */
  1.0,

  /* Computed Parameter: DiscreteTimeIntegrator4_gainval
   * Referenced by: '<Root>/Discrete-Time Integrator4'
   */
  0.001,

  /* Expression: [0;0]
   * Referenced by: '<Root>/Discrete-Time Integrator4'
   */
  { 0.0, 0.0 },

  /* Computed Parameter: DiscreteTimeIntegrator1_gainval
   * Referenced by: '<Root>/Discrete-Time Integrator1'
   */
  0.001,

  /* Expression: [0.2145;1.1767
     ]
   * Referenced by: '<Root>/Discrete-Time Integrator1'
   */
  { 0.2145, 1.1767 },

  /* Expression: 1.5
   * Referenced by: '<Root>/m1'
   */
  1.5,

  /* Expression: 1
   * Referenced by: '<Root>/m2'
   */
  1.0,

  /* Expression: 0.5
   * Referenced by: '<Root>/L1'
   */
  0.5,

  /* Expression: 0.4
   * Referenced by: '<Root>/L2'
   */
  0.4,

  /* Expression: 9.81
   * Referenced by: '<Root>/g'
   */
  9.81,

  /* Expression: 0.2
   * Referenced by: '<Root>/Fv'
   */
  0.2,

  /* Expression: 0.01
   * Referenced by: '<Root>/Fc'
   */
  0.01,

  /* Computed Parameter: TSamp_WtEt
   * Referenced by: '<S1>/TSamp'
   */
  1000.0,

  /* Computed Parameter: TSamp_WtEt_o
   * Referenced by: '<S2>/TSamp'
   */
  1000.0,

  /* Computed Parameter: DiscreteTimeIntegrator_gainval
   * Referenced by: '<Root>/Discrete-Time Integrator'
   */
  0.001,

  /* Expression: [0;0]
   * Referenced by: '<Root>/Discrete-Time Integrator'
   */
  { 0.0, 0.0 },

  /* Expression: 24
   * Referenced by: '<Root>/Driver'
   */
  24.0,

  /* Expression: -24
   * Referenced by: '<Root>/Driver'
   */
  -24.0,

  /* Expression: [0.59;0.4]
   * Referenced by: '<Root>/Constant1'
   */
  { 0.59, 0.4 },

  /* Computed Parameter: DiscreteTimeIntegrator2_gainval
   * Referenced by: '<Root>/Discrete-Time Integrator2'
   */
  0.001,

  /* Expression: [0;0]
   * Referenced by: '<Root>/Discrete-Time Integrator2'
   */
  { 0.0, 0.0 },

  /* Computed Parameter: DiscreteTimeIntegrator3_gainval
   * Referenced by: '<Root>/Discrete-Time Integrator3'
   */
  0.001,

  /* Expression: [0;0]
   * Referenced by: '<Root>/Discrete-Time Integrator3'
   */
  { 0.0, 0.0 }
};
