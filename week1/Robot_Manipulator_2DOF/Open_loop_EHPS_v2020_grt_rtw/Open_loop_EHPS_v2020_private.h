/*
 * Open_loop_EHPS_v2020_private.h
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

#ifndef RTW_HEADER_Open_loop_EHPS_v2020_private_h_
#define RTW_HEADER_Open_loop_EHPS_v2020_private_h_
#include "rtwtypes.h"
#include "builtin_typeid_types.h"
#include "multiword_types.h"
#include "Open_loop_EHPS_v2020.h"
#include "Open_loop_EHPS_v2020_types.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"

/* Private macros used by the generated code to access rtModel */
#ifndef rtmIsMajorTimeStep
#define rtmIsMajorTimeStep(rtm)        (((rtm)->Timing.simTimeStep) == MAJOR_TIME_STEP)
#endif

#ifndef rtmIsMinorTimeStep
#define rtmIsMinorTimeStep(rtm)        (((rtm)->Timing.simTimeStep) == MINOR_TIME_STEP)
#endif

#ifndef rtmSetTFinal
#define rtmSetTFinal(rtm, val)         ((rtm)->Timing.tFinal = (val))
#endif

#ifndef rtmSetTPtr
#define rtmSetTPtr(rtm, val)           ((rtm)->Timing.t = (val))
#endif

extern real_T rt_powd_snf(real_T u0, real_T u1);
extern void Open_loop_EHPS_v2020_SOED(real_T rtu_ka1, real_T rtu_ka2, real_T
  rtu_x1, real_T rtu_z1, real_T rtu_z2, real_T rtu_z3,
  B_SOED_Open_loop_EHPS_v2020_T *localB);
extern void Open_loop_EHPS__valvecontrolled(real_T rtu_para, real_T rtu_para_e,
  real_T rtu_para_n, real_T rtu_para_l, real_T rtu_para_f, real_T rtu_para_c,
  real_T rtu_para_nz, real_T rtu_para_o, real_T rtu_para_p, real_T rtu_para_m,
  real_T rtu_para_i, real_T rtu_para_f0, real_T rtu_para_fx, real_T rtu_para_br,
  real_T rtu_para_j, real_T rtu_para_cb, real_T rtu_u, real_T rtu_x1, real_T
  rtu_x2, real_T rtu_P1, real_T rtu_P2, B_valvecontrolled_Open_loop_E_T *localB);

/* private model entry point functions */
extern void Open_loop_EHPS_v2020_derivatives(void);

#endif                          /* RTW_HEADER_Open_loop_EHPS_v2020_private_h_ */
