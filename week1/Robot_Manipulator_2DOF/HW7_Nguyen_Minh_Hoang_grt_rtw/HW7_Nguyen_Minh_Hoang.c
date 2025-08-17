/*
 * HW7_Nguyen_Minh_Hoang.c
 *
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Code generation for model "HW7_Nguyen_Minh_Hoang".
 *
 * Model version              : 1.305
 * Simulink Coder version : 23.2 (R2023b) 01-Aug-2023
 * C source code generated on : Thu Nov 28 22:27:53 2024
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "HW7_Nguyen_Minh_Hoang.h"
#include <math.h>
#include "rtwtypes.h"
#include "HW7_Nguyen_Minh_Hoang_private.h"
#include <string.h>
#include "rt_nonfinite.h"

/* Block signals (default storage) */
B_HW7_Nguyen_Minh_Hoang_T HW7_Nguyen_Minh_Hoang_B;

/* Continuous states */
X_HW7_Nguyen_Minh_Hoang_T HW7_Nguyen_Minh_Hoang_X;

/* Disabled State Vector */
XDis_HW7_Nguyen_Minh_Hoang_T HW7_Nguyen_Minh_Hoang_XDis;

/* Block states (default storage) */
DW_HW7_Nguyen_Minh_Hoang_T HW7_Nguyen_Minh_Hoang_DW;

/* Real-time model */
static RT_MODEL_HW7_Nguyen_Minh_Hoan_T HW7_Nguyen_Minh_Hoang_M_;
RT_MODEL_HW7_Nguyen_Minh_Hoan_T *const HW7_Nguyen_Minh_Hoang_M =
  &HW7_Nguyen_Minh_Hoang_M_;

/*
 * This function updates continuous states using the ODE3 fixed-step
 * solver algorithm
 */
static void rt_ertODEUpdateContinuousStates(RTWSolverInfo *si )
{
  /* Solver Matrices */
  static const real_T rt_ODE3_A[3] = {
    1.0/2.0, 3.0/4.0, 1.0
  };

  static const real_T rt_ODE3_B[3][3] = {
    { 1.0/2.0, 0.0, 0.0 },

    { 0.0, 3.0/4.0, 0.0 },

    { 2.0/9.0, 1.0/3.0, 4.0/9.0 }
  };

  time_T t = rtsiGetT(si);
  time_T tnew = rtsiGetSolverStopTime(si);
  time_T h = rtsiGetStepSize(si);
  real_T *x = rtsiGetContStates(si);
  ODE3_IntgData *id = (ODE3_IntgData *)rtsiGetSolverData(si);
  real_T *y = id->y;
  real_T *f0 = id->f[0];
  real_T *f1 = id->f[1];
  real_T *f2 = id->f[2];
  real_T hB[3];
  int_T i;
  int_T nXc = 4;
  rtsiSetSimTimeStep(si,MINOR_TIME_STEP);

  /* Save the state values at time t in y, we'll use x as ynew. */
  (void) memcpy(y, x,
                (uint_T)nXc*sizeof(real_T));

  /* Assumes that rtsiSetT and ModelOutputs are up-to-date */
  /* f0 = f(t,y) */
  rtsiSetdX(si, f0);
  HW7_Nguyen_Minh_Hoang_derivatives();

  /* f(:,2) = feval(odefile, t + hA(1), y + f*hB(:,1), args(:)(*)); */
  hB[0] = h * rt_ODE3_B[0][0];
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[0]);
  rtsiSetdX(si, f1);
  HW7_Nguyen_Minh_Hoang_step();
  HW7_Nguyen_Minh_Hoang_derivatives();

  /* f(:,3) = feval(odefile, t + hA(2), y + f*hB(:,2), args(:)(*)); */
  for (i = 0; i <= 1; i++) {
    hB[i] = h * rt_ODE3_B[1][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[1]);
  rtsiSetdX(si, f2);
  HW7_Nguyen_Minh_Hoang_step();
  HW7_Nguyen_Minh_Hoang_derivatives();

  /* tnew = t + hA(3);
     ynew = y + f*hB(:,3); */
  for (i = 0; i <= 2; i++) {
    hB[i] = h * rt_ODE3_B[2][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1] + f2[i]*hB[2]);
  }

  rtsiSetT(si, tnew);
  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);
}

/* Model step function */
void HW7_Nguyen_Minh_Hoang_step(void)
{
  if (rtmIsMajorTimeStep(HW7_Nguyen_Minh_Hoang_M)) {
    /* set solver stop time */
    if (!(HW7_Nguyen_Minh_Hoang_M->Timing.clockTick0+1)) {
      rtsiSetSolverStopTime(&HW7_Nguyen_Minh_Hoang_M->solverInfo,
                            ((HW7_Nguyen_Minh_Hoang_M->Timing.clockTickH0 + 1) *
        HW7_Nguyen_Minh_Hoang_M->Timing.stepSize0 * 4294967296.0));
    } else {
      rtsiSetSolverStopTime(&HW7_Nguyen_Minh_Hoang_M->solverInfo,
                            ((HW7_Nguyen_Minh_Hoang_M->Timing.clockTick0 + 1) *
        HW7_Nguyen_Minh_Hoang_M->Timing.stepSize0 +
        HW7_Nguyen_Minh_Hoang_M->Timing.clockTickH0 *
        HW7_Nguyen_Minh_Hoang_M->Timing.stepSize0 * 4294967296.0));
    }
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(HW7_Nguyen_Minh_Hoang_M)) {
    HW7_Nguyen_Minh_Hoang_M->Timing.t[0] = rtsiGetT
      (&HW7_Nguyen_Minh_Hoang_M->solverInfo);
  }

  {
    real_T (*lastU)[2];
    real_T Sum2_tmp;
    real_T Sum3_tmp;
    real_T r;
    real_T rtb_Derivative1_idx_0;
    real_T rtb_Derivative1_idx_1;
    real_T tb;
    real_T theta_2dot;
    real_T tmp;
    real_T u_tmp;

    /* Clock: '<S5>/Clock1' incorporates:
     *  Clock: '<S5>/Clock2'
     *  Derivative: '<S5>/Derivative'
     *  Derivative: '<S5>/Derivative1'
     */
    r = HW7_Nguyen_Minh_Hoang_M->Timing.t[0];
    if (rtmIsMajorTimeStep(HW7_Nguyen_Minh_Hoang_M)) {
      /* Gain: '<S7>/Gain1' incorporates:
       *  Constant: '<S5>/Constant'
       */
      HW7_Nguyen_Minh_Hoang_B.Gain1 = HW7_Nguyen_Minh_Hoang_P.Gain1_Gain *
        HW7_Nguyen_Minh_Hoang_P.Constant_Value;

      /* Gain: '<S8>/Gain1' incorporates:
       *  Constant: '<S5>/Constant4'
       */
      HW7_Nguyen_Minh_Hoang_B.Gain1_a = HW7_Nguyen_Minh_Hoang_P.Gain1_Gain_m *
        HW7_Nguyen_Minh_Hoang_P.Constant4_Value;
    }

    /* MATLAB Function: '<S5>/MATLAB Function' incorporates:
     *  Clock: '<S5>/Clock1'
     *  Constant: '<S5>/Constant5'
     */
    tb = HW7_Nguyen_Minh_Hoang_P.Constant5_Value *
      HW7_Nguyen_Minh_Hoang_P.Constant5_Value;
    rtb_Derivative1_idx_0 = HW7_Nguyen_Minh_Hoang_B.Gain1_a -
      HW7_Nguyen_Minh_Hoang_B.Gain1;
    theta_2dot = rtb_Derivative1_idx_0 * 4.0 / tb;
    tb = HW7_Nguyen_Minh_Hoang_P.Constant5_Value / 2.0 - sqrt(theta_2dot *
      theta_2dot * tb - 4.0 * theta_2dot * rtb_Derivative1_idx_0) / (2.0 *
      theta_2dot);
    if (r < tb) {
      HW7_Nguyen_Minh_Hoang_B.theta_d = r * r * theta_2dot / 2.0 +
        HW7_Nguyen_Minh_Hoang_B.Gain1;
    } else if (r < HW7_Nguyen_Minh_Hoang_P.Constant5_Value - tb) {
      HW7_Nguyen_Minh_Hoang_B.theta_d = (tb * tb * theta_2dot / 2.0 +
        HW7_Nguyen_Minh_Hoang_B.Gain1) + theta_2dot * tb * (r - tb);
    } else {
      tb = r - HW7_Nguyen_Minh_Hoang_P.Constant5_Value;
      HW7_Nguyen_Minh_Hoang_B.theta_d = HW7_Nguyen_Minh_Hoang_B.Gain1_a - tb *
        tb * theta_2dot / 2.0;
    }

    /* End of MATLAB Function: '<S5>/MATLAB Function' */

    /* Integrator: '<S2>/Integrator' */
    HW7_Nguyen_Minh_Hoang_B.Integrator[0] =
      HW7_Nguyen_Minh_Hoang_X.Integrator_CSTATE[0];
    HW7_Nguyen_Minh_Hoang_B.Integrator[1] =
      HW7_Nguyen_Minh_Hoang_X.Integrator_CSTATE[1];

    /* Gain: '<S4>/Gain' */
    HW7_Nguyen_Minh_Hoang_B.Gain[0] = HW7_Nguyen_Minh_Hoang_P.Gain_Gain *
      HW7_Nguyen_Minh_Hoang_B.theta_d;
    HW7_Nguyen_Minh_Hoang_B.Gain[1] = HW7_Nguyen_Minh_Hoang_P.Gain_Gain *
      HW7_Nguyen_Minh_Hoang_B.Integrator[0];
    if (rtmIsMajorTimeStep(HW7_Nguyen_Minh_Hoang_M)) {
      /* Gain: '<S9>/Gain1' incorporates:
       *  Constant: '<S5>/Constant6'
       */
      HW7_Nguyen_Minh_Hoang_B.Gain1_j = HW7_Nguyen_Minh_Hoang_P.Gain1_Gain_p *
        HW7_Nguyen_Minh_Hoang_P.Constant6_Value;

      /* Gain: '<S10>/Gain1' incorporates:
       *  Constant: '<S5>/Constant7'
       */
      HW7_Nguyen_Minh_Hoang_B.Gain1_c = HW7_Nguyen_Minh_Hoang_P.Gain1_Gain_pz *
        HW7_Nguyen_Minh_Hoang_P.Constant7_Value;
    }

    /* MATLAB Function: '<S5>/MATLAB Function3' incorporates:
     *  Constant: '<S5>/Constant8'
     */
    tb = HW7_Nguyen_Minh_Hoang_P.Constant8_Value *
      HW7_Nguyen_Minh_Hoang_P.Constant8_Value;
    rtb_Derivative1_idx_0 = HW7_Nguyen_Minh_Hoang_B.Gain1_c -
      HW7_Nguyen_Minh_Hoang_B.Gain1_j;
    theta_2dot = rtb_Derivative1_idx_0 * 4.0 / tb;
    HW7_Nguyen_Minh_Hoang_B.theta = 0.0;
    tb = HW7_Nguyen_Minh_Hoang_P.Constant8_Value / 2.0 - sqrt(theta_2dot *
      theta_2dot * tb - 4.0 * theta_2dot * rtb_Derivative1_idx_0) / (2.0 *
      theta_2dot);
    if (r < tb) {
      HW7_Nguyen_Minh_Hoang_B.theta = r * r * theta_2dot / 2.0 +
        HW7_Nguyen_Minh_Hoang_B.Gain1_j;
    } else {
      rtb_Derivative1_idx_0 = HW7_Nguyen_Minh_Hoang_P.Constant8_Value - tb;
      if (r <= rtb_Derivative1_idx_0) {
        HW7_Nguyen_Minh_Hoang_B.theta = (tb * tb * theta_2dot / 2.0 +
          HW7_Nguyen_Minh_Hoang_B.Gain1_j) + theta_2dot * tb * (r - tb);
      } else if ((r > rtb_Derivative1_idx_0) && (r <=
                  HW7_Nguyen_Minh_Hoang_P.Constant8_Value)) {
        tb = r - HW7_Nguyen_Minh_Hoang_P.Constant8_Value;
        HW7_Nguyen_Minh_Hoang_B.theta = HW7_Nguyen_Minh_Hoang_B.Gain1_c - tb *
          tb * theta_2dot / 2.0;
      }
    }

    /* End of MATLAB Function: '<S5>/MATLAB Function3' */

    /* Gain: '<S3>/Gain' */
    HW7_Nguyen_Minh_Hoang_B.Gain_b[0] = HW7_Nguyen_Minh_Hoang_P.Gain_Gain_l *
      HW7_Nguyen_Minh_Hoang_B.theta;
    HW7_Nguyen_Minh_Hoang_B.Gain_b[1] = HW7_Nguyen_Minh_Hoang_P.Gain_Gain_l *
      HW7_Nguyen_Minh_Hoang_B.Integrator[1];

    /* Sum: '<Root>/Sum2' incorporates:
     *  MATLAB Function: '<Root>/Controller'
     */
    Sum2_tmp = HW7_Nguyen_Minh_Hoang_B.theta_d -
      HW7_Nguyen_Minh_Hoang_B.Integrator[0];

    /* Sum: '<Root>/Sum2' */
    HW7_Nguyen_Minh_Hoang_B.Sum2 = Sum2_tmp;

    /* Sum: '<Root>/Sum3' incorporates:
     *  MATLAB Function: '<Root>/Controller'
     */
    Sum3_tmp = HW7_Nguyen_Minh_Hoang_B.theta -
      HW7_Nguyen_Minh_Hoang_B.Integrator[1];

    /* Sum: '<Root>/Sum3' */
    HW7_Nguyen_Minh_Hoang_B.Sum3 = Sum3_tmp;

    /* Integrator: '<S2>/Integrator1' */
    HW7_Nguyen_Minh_Hoang_B.Integrator1[0] =
      HW7_Nguyen_Minh_Hoang_X.Integrator1_CSTATE[0];
    HW7_Nguyen_Minh_Hoang_B.Integrator1[1] =
      HW7_Nguyen_Minh_Hoang_X.Integrator1_CSTATE[1];

    /* Derivative: '<S5>/Derivative' */
    if ((HW7_Nguyen_Minh_Hoang_DW.TimeStampA >= r) &&
        (HW7_Nguyen_Minh_Hoang_DW.TimeStampB >= r)) {
      /* Derivative: '<S5>/Derivative' */
      HW7_Nguyen_Minh_Hoang_B.Derivative[0] = 0.0;
      HW7_Nguyen_Minh_Hoang_B.Derivative[1] = 0.0;
    } else {
      theta_2dot = HW7_Nguyen_Minh_Hoang_DW.TimeStampA;
      lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeA;
      if (HW7_Nguyen_Minh_Hoang_DW.TimeStampA <
          HW7_Nguyen_Minh_Hoang_DW.TimeStampB) {
        if (HW7_Nguyen_Minh_Hoang_DW.TimeStampB < r) {
          theta_2dot = HW7_Nguyen_Minh_Hoang_DW.TimeStampB;
          lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeB;
        }
      } else if (HW7_Nguyen_Minh_Hoang_DW.TimeStampA >= r) {
        theta_2dot = HW7_Nguyen_Minh_Hoang_DW.TimeStampB;
        lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeB;
      }

      theta_2dot = r - theta_2dot;

      /* Derivative: '<S5>/Derivative' */
      HW7_Nguyen_Minh_Hoang_B.Derivative[0] = (HW7_Nguyen_Minh_Hoang_B.theta_d -
        (*lastU)[0]) / theta_2dot;
      HW7_Nguyen_Minh_Hoang_B.Derivative[1] = (HW7_Nguyen_Minh_Hoang_B.theta - (*
        lastU)[1]) / theta_2dot;
    }

    /* Derivative: '<S5>/Derivative1' */
    if ((HW7_Nguyen_Minh_Hoang_DW.TimeStampA_l >= r) &&
        (HW7_Nguyen_Minh_Hoang_DW.TimeStampB_b >= r)) {
      rtb_Derivative1_idx_0 = 0.0;
      rtb_Derivative1_idx_1 = 0.0;
    } else {
      theta_2dot = HW7_Nguyen_Minh_Hoang_DW.TimeStampA_l;
      lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeA_b;
      if (HW7_Nguyen_Minh_Hoang_DW.TimeStampA_l <
          HW7_Nguyen_Minh_Hoang_DW.TimeStampB_b) {
        if (HW7_Nguyen_Minh_Hoang_DW.TimeStampB_b < r) {
          theta_2dot = HW7_Nguyen_Minh_Hoang_DW.TimeStampB_b;
          lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeB_m;
        }
      } else if (HW7_Nguyen_Minh_Hoang_DW.TimeStampA_l >= r) {
        theta_2dot = HW7_Nguyen_Minh_Hoang_DW.TimeStampB_b;
        lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeB_m;
      }

      theta_2dot = r - theta_2dot;
      rtb_Derivative1_idx_0 = (HW7_Nguyen_Minh_Hoang_B.Derivative[0] - (*lastU)
        [0]) / theta_2dot;
      rtb_Derivative1_idx_1 = (HW7_Nguyen_Minh_Hoang_B.Derivative[1] - (*lastU)
        [1]) / theta_2dot;
    }

    /* MATLAB Function: '<Root>/Controller' incorporates:
     *  Constant: '<Root>/Constant'
     *  Constant: '<Root>/L1'
     *  Constant: '<Root>/L2'
     *  Constant: '<Root>/g'
     *  Constant: '<Root>/m1'
     *  Constant: '<Root>/m2'
     */
    switch ((int32_T)HW7_Nguyen_Minh_Hoang_P.Constant_Value_h) {
     case 1:
      tb = HW7_Nguyen_Minh_Hoang_B.Derivative[0] -
        HW7_Nguyen_Minh_Hoang_B.Integrator1[0];
      tmp = HW7_Nguyen_Minh_Hoang_B.Derivative[1] -
        HW7_Nguyen_Minh_Hoang_B.Integrator1[1];
      HW7_Nguyen_Minh_Hoang_B.u[0] = (240.0 * Sum2_tmp + 0.0 * Sum3_tmp) + (60.0
        * tb + 0.0 * tmp);
      HW7_Nguyen_Minh_Hoang_B.u[1] = (0.0 * Sum2_tmp + 240.0 * Sum3_tmp) + (0.0 *
        tb + 40.0 * tmp);
      break;

     case 2:
      tb = HW7_Nguyen_Minh_Hoang_B.Derivative[0] -
        HW7_Nguyen_Minh_Hoang_B.Integrator1[0];
      tmp = HW7_Nguyen_Minh_Hoang_B.Derivative[1] -
        HW7_Nguyen_Minh_Hoang_B.Integrator1[1];
      u_tmp = HW7_Nguyen_Minh_Hoang_P.m2_Value * HW7_Nguyen_Minh_Hoang_P.g_Value
        * HW7_Nguyen_Minh_Hoang_P.L2_Value * cos
        (HW7_Nguyen_Minh_Hoang_B.Integrator[0] +
         HW7_Nguyen_Minh_Hoang_B.Integrator[1]);
      HW7_Nguyen_Minh_Hoang_B.u[0] = ((HW7_Nguyen_Minh_Hoang_P.m1_Value +
        HW7_Nguyen_Minh_Hoang_P.m2_Value) * HW7_Nguyen_Minh_Hoang_P.g_Value *
        HW7_Nguyen_Minh_Hoang_P.L1_Value * cos
        (HW7_Nguyen_Minh_Hoang_B.Integrator[0]) + u_tmp) + ((240.0 * Sum2_tmp +
        0.0 * Sum3_tmp) + (60.0 * tb + 0.0 * tmp));
      HW7_Nguyen_Minh_Hoang_B.u[1] = ((0.0 * Sum2_tmp + 240.0 * Sum3_tmp) + (0.0
        * tb + 40.0 * tmp)) + u_tmp;
      break;

     case 3:
      r = cos(HW7_Nguyen_Minh_Hoang_B.Integrator[1]);
      theta_2dot = sin(HW7_Nguyen_Minh_Hoang_B.Integrator[1]);
      tb = HW7_Nguyen_Minh_Hoang_B.Derivative[0] -
        HW7_Nguyen_Minh_Hoang_B.Integrator1[0];
      tmp = HW7_Nguyen_Minh_Hoang_B.Derivative[1] -
        HW7_Nguyen_Minh_Hoang_B.Integrator1[1];
      rtb_Derivative1_idx_0 = ((240.0 * Sum2_tmp + 0.0 * Sum3_tmp) +
        rtb_Derivative1_idx_0) + (60.0 * tb + 0.0 * tmp);
      rtb_Derivative1_idx_1 = ((0.0 * Sum2_tmp + 240.0 * Sum3_tmp) +
        rtb_Derivative1_idx_1) + (0.0 * tb + 40.0 * tmp);
      u_tmp = HW7_Nguyen_Minh_Hoang_P.L2_Value *
        HW7_Nguyen_Minh_Hoang_P.L2_Value;
      tb = -HW7_Nguyen_Minh_Hoang_P.m2_Value * HW7_Nguyen_Minh_Hoang_P.L1_Value *
        HW7_Nguyen_Minh_Hoang_P.L2_Value * theta_2dot;
      tmp = (HW7_Nguyen_Minh_Hoang_P.L1_Value * HW7_Nguyen_Minh_Hoang_P.L2_Value
             * r + u_tmp) * HW7_Nguyen_Minh_Hoang_P.m2_Value;
      Sum2_tmp = HW7_Nguyen_Minh_Hoang_P.m2_Value *
        HW7_Nguyen_Minh_Hoang_P.g_Value * HW7_Nguyen_Minh_Hoang_P.L2_Value * cos
        (HW7_Nguyen_Minh_Hoang_B.Integrator[0] +
         HW7_Nguyen_Minh_Hoang_B.Integrator[1]);
      HW7_Nguyen_Minh_Hoang_B.u[0] = ((((2.0 * HW7_Nguyen_Minh_Hoang_P.L1_Value *
        HW7_Nguyen_Minh_Hoang_P.L2_Value * r + (HW7_Nguyen_Minh_Hoang_P.L1_Value
        * HW7_Nguyen_Minh_Hoang_P.L1_Value + u_tmp)) *
        HW7_Nguyen_Minh_Hoang_P.m2_Value + HW7_Nguyen_Minh_Hoang_P.m1_Value *
        HW7_Nguyen_Minh_Hoang_P.L1_Value * HW7_Nguyen_Minh_Hoang_P.L1_Value) *
        rtb_Derivative1_idx_0 + tmp * rtb_Derivative1_idx_1) +
        ((HW7_Nguyen_Minh_Hoang_B.Integrator1[0] +
          HW7_Nguyen_Minh_Hoang_B.Integrator1[1]) * tb *
         HW7_Nguyen_Minh_Hoang_B.Integrator1[1] + tb *
         HW7_Nguyen_Minh_Hoang_B.Integrator1[1] *
         HW7_Nguyen_Minh_Hoang_B.Integrator1[0])) +
        ((HW7_Nguyen_Minh_Hoang_P.m1_Value + HW7_Nguyen_Minh_Hoang_P.m2_Value) *
         HW7_Nguyen_Minh_Hoang_P.g_Value * HW7_Nguyen_Minh_Hoang_P.L1_Value *
         cos(HW7_Nguyen_Minh_Hoang_B.Integrator[0]) + Sum2_tmp);
      HW7_Nguyen_Minh_Hoang_B.u[1] = ((HW7_Nguyen_Minh_Hoang_P.m2_Value *
        HW7_Nguyen_Minh_Hoang_P.L1_Value * HW7_Nguyen_Minh_Hoang_P.L2_Value *
        theta_2dot * HW7_Nguyen_Minh_Hoang_B.Integrator1[0] *
        HW7_Nguyen_Minh_Hoang_B.Integrator1[0] + 0.0 *
        HW7_Nguyen_Minh_Hoang_B.Integrator1[1]) +
        (HW7_Nguyen_Minh_Hoang_P.m2_Value * HW7_Nguyen_Minh_Hoang_P.L2_Value *
         HW7_Nguyen_Minh_Hoang_P.L2_Value * rtb_Derivative1_idx_1 + tmp *
         rtb_Derivative1_idx_0)) + Sum2_tmp;
      break;
    }

    if (rtmIsMajorTimeStep(HW7_Nguyen_Minh_Hoang_M)) {
      /* Scope: '<Root>/Observer' */
      if (rtmIsMajorTimeStep(HW7_Nguyen_Minh_Hoang_M)) {
        StructLogVar *svar = (StructLogVar *)
          HW7_Nguyen_Minh_Hoang_DW.Observer_PWORK.LoggedData[0];
        LogVar *var = svar->signals.values;

        /* time */
        {
          double locTime = (((HW7_Nguyen_Minh_Hoang_M->Timing.clockTick1+
                              HW7_Nguyen_Minh_Hoang_M->Timing.clockTickH1*
                              4294967296.0)) * 0.01)
            ;
          rt_UpdateLogVar((LogVar *)svar->time, &locTime, 0);
        }

        /* signals */
        {
          real_T up0[2];
          up0[0] = HW7_Nguyen_Minh_Hoang_B.Gain[0];
          up0[1] = HW7_Nguyen_Minh_Hoang_B.Gain[1];
          rt_UpdateLogVar((LogVar *)var, up0, 0);
          var = var->next;
        }

        {
          real_T up1[2];
          up1[0] = HW7_Nguyen_Minh_Hoang_B.Gain_b[0];
          up1[1] = HW7_Nguyen_Minh_Hoang_B.Gain_b[1];
          rt_UpdateLogVar((LogVar *)var, up1, 0);
          var = var->next;
        }

        {
          real_T up2[2];
          up2[0] = HW7_Nguyen_Minh_Hoang_B.Sum2;
          up2[1] = HW7_Nguyen_Minh_Hoang_B.Sum3;
          rt_UpdateLogVar((LogVar *)var, up2, 0);
          var = var->next;
        }

        {
          real_T up3[2];
          up3[0] = HW7_Nguyen_Minh_Hoang_B.u[0];
          up3[1] = HW7_Nguyen_Minh_Hoang_B.u[1];
          rt_UpdateLogVar((LogVar *)var, up3, 0);
        }
      }

      /* Delay: '<S2>/Delay' */
      HW7_Nguyen_Minh_Hoang_B.Delay[0] = HW7_Nguyen_Minh_Hoang_DW.Delay_DSTATE[0];

      /* Delay: '<S2>/Delay1' */
      HW7_Nguyen_Minh_Hoang_B.Delay1[0] =
        HW7_Nguyen_Minh_Hoang_DW.Delay1_DSTATE[0];

      /* Delay: '<S2>/Delay' */
      HW7_Nguyen_Minh_Hoang_B.Delay[1] = HW7_Nguyen_Minh_Hoang_DW.Delay_DSTATE[1];

      /* Delay: '<S2>/Delay1' */
      HW7_Nguyen_Minh_Hoang_B.Delay1[1] =
        HW7_Nguyen_Minh_Hoang_DW.Delay1_DSTATE[1];
    }

    /* MATLAB Function: '<S2>/Dynamic 2DOF' incorporates:
     *  Constant: '<Root>/L1'
     *  Constant: '<Root>/L2'
     *  Constant: '<Root>/g'
     *  Constant: '<Root>/m1'
     *  Constant: '<Root>/m2'
     */
    r = cos(HW7_Nguyen_Minh_Hoang_B.Delay[1]);
    theta_2dot = HW7_Nguyen_Minh_Hoang_P.L2_Value *
      HW7_Nguyen_Minh_Hoang_P.L2_Value;
    tb = (2.0 * HW7_Nguyen_Minh_Hoang_P.L1_Value *
          HW7_Nguyen_Minh_Hoang_P.L2_Value * r +
          (HW7_Nguyen_Minh_Hoang_P.L1_Value * HW7_Nguyen_Minh_Hoang_P.L1_Value +
           theta_2dot)) * HW7_Nguyen_Minh_Hoang_P.m2_Value +
      HW7_Nguyen_Minh_Hoang_P.m1_Value * HW7_Nguyen_Minh_Hoang_P.L1_Value *
      HW7_Nguyen_Minh_Hoang_P.L1_Value;
    tmp = (HW7_Nguyen_Minh_Hoang_P.L1_Value * HW7_Nguyen_Minh_Hoang_P.L2_Value *
           r + theta_2dot) * HW7_Nguyen_Minh_Hoang_P.m2_Value;
    rtb_Derivative1_idx_0 = theta_2dot * HW7_Nguyen_Minh_Hoang_P.m2_Value;
    if (fabs(tmp) > fabs(tb)) {
      r = tb / tmp;
      theta_2dot = 1.0 / (r * rtb_Derivative1_idx_0 - tmp);
      rtb_Derivative1_idx_0 = rtb_Derivative1_idx_0 / tmp * theta_2dot;
      rtb_Derivative1_idx_1 = -theta_2dot;
      u_tmp = -tmp / tmp * theta_2dot;
      theta_2dot *= r;
    } else {
      r = tmp / tb;
      theta_2dot = 1.0 / (rtb_Derivative1_idx_0 - r * tmp);
      rtb_Derivative1_idx_0 = rtb_Derivative1_idx_0 / tb * theta_2dot;
      rtb_Derivative1_idx_1 = -r * theta_2dot;
      u_tmp = -tmp / tb * theta_2dot;
    }

    r = sin(HW7_Nguyen_Minh_Hoang_B.Delay[1]);
    tb = -HW7_Nguyen_Minh_Hoang_P.m2_Value * HW7_Nguyen_Minh_Hoang_P.L1_Value *
      HW7_Nguyen_Minh_Hoang_P.L2_Value * r;
    tmp = HW7_Nguyen_Minh_Hoang_P.m2_Value * HW7_Nguyen_Minh_Hoang_P.g_Value *
      HW7_Nguyen_Minh_Hoang_P.L2_Value * cos(HW7_Nguyen_Minh_Hoang_B.Delay[0] +
      HW7_Nguyen_Minh_Hoang_B.Delay[1]);
    tb = (HW7_Nguyen_Minh_Hoang_B.u[0] - ((HW7_Nguyen_Minh_Hoang_P.m1_Value +
            HW7_Nguyen_Minh_Hoang_P.m2_Value) * HW7_Nguyen_Minh_Hoang_P.g_Value *
           HW7_Nguyen_Minh_Hoang_P.L1_Value * cos(HW7_Nguyen_Minh_Hoang_B.Delay
            [0]) + tmp)) - ((HW7_Nguyen_Minh_Hoang_B.Delay1[0] +
      HW7_Nguyen_Minh_Hoang_B.Delay1[1]) * tb * HW7_Nguyen_Minh_Hoang_B.Delay1[1]
      + tb * HW7_Nguyen_Minh_Hoang_B.Delay1[1] * HW7_Nguyen_Minh_Hoang_B.Delay1
      [0]);
    tmp = (HW7_Nguyen_Minh_Hoang_B.u[1] - tmp) -
      (HW7_Nguyen_Minh_Hoang_P.m2_Value * HW7_Nguyen_Minh_Hoang_P.L1_Value *
       HW7_Nguyen_Minh_Hoang_P.L2_Value * r * HW7_Nguyen_Minh_Hoang_B.Delay1[0] *
       HW7_Nguyen_Minh_Hoang_B.Delay1[0] + 0.0 * HW7_Nguyen_Minh_Hoang_B.Delay1
       [1]);
    HW7_Nguyen_Minh_Hoang_B.the_2dot[0] = rtb_Derivative1_idx_0 * tb + u_tmp *
      tmp;
    HW7_Nguyen_Minh_Hoang_B.the_2dot[1] = rtb_Derivative1_idx_1 * tb +
      theta_2dot * tmp;

    /* End of MATLAB Function: '<S2>/Dynamic 2DOF' */
  }

  if (rtmIsMajorTimeStep(HW7_Nguyen_Minh_Hoang_M)) {
    /* Matfile logging */
    rt_UpdateTXYLogVars(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo,
                        (HW7_Nguyen_Minh_Hoang_M->Timing.t));
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(HW7_Nguyen_Minh_Hoang_M)) {
    real_T (*lastU)[2];

    /* Update for Derivative: '<S5>/Derivative' */
    if (HW7_Nguyen_Minh_Hoang_DW.TimeStampA == (rtInf)) {
      HW7_Nguyen_Minh_Hoang_DW.TimeStampA = HW7_Nguyen_Minh_Hoang_M->Timing.t[0];
      lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeA;
    } else if (HW7_Nguyen_Minh_Hoang_DW.TimeStampB == (rtInf)) {
      HW7_Nguyen_Minh_Hoang_DW.TimeStampB = HW7_Nguyen_Minh_Hoang_M->Timing.t[0];
      lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeB;
    } else if (HW7_Nguyen_Minh_Hoang_DW.TimeStampA <
               HW7_Nguyen_Minh_Hoang_DW.TimeStampB) {
      HW7_Nguyen_Minh_Hoang_DW.TimeStampA = HW7_Nguyen_Minh_Hoang_M->Timing.t[0];
      lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeA;
    } else {
      HW7_Nguyen_Minh_Hoang_DW.TimeStampB = HW7_Nguyen_Minh_Hoang_M->Timing.t[0];
      lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeB;
    }

    (*lastU)[0] = HW7_Nguyen_Minh_Hoang_B.theta_d;
    (*lastU)[1] = HW7_Nguyen_Minh_Hoang_B.theta;

    /* End of Update for Derivative: '<S5>/Derivative' */

    /* Update for Derivative: '<S5>/Derivative1' */
    if (HW7_Nguyen_Minh_Hoang_DW.TimeStampA_l == (rtInf)) {
      HW7_Nguyen_Minh_Hoang_DW.TimeStampA_l = HW7_Nguyen_Minh_Hoang_M->Timing.t
        [0];
      lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeA_b;
    } else if (HW7_Nguyen_Minh_Hoang_DW.TimeStampB_b == (rtInf)) {
      HW7_Nguyen_Minh_Hoang_DW.TimeStampB_b = HW7_Nguyen_Minh_Hoang_M->Timing.t
        [0];
      lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeB_m;
    } else if (HW7_Nguyen_Minh_Hoang_DW.TimeStampA_l <
               HW7_Nguyen_Minh_Hoang_DW.TimeStampB_b) {
      HW7_Nguyen_Minh_Hoang_DW.TimeStampA_l = HW7_Nguyen_Minh_Hoang_M->Timing.t
        [0];
      lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeA_b;
    } else {
      HW7_Nguyen_Minh_Hoang_DW.TimeStampB_b = HW7_Nguyen_Minh_Hoang_M->Timing.t
        [0];
      lastU = &HW7_Nguyen_Minh_Hoang_DW.LastUAtTimeB_m;
    }

    (*lastU)[0] = HW7_Nguyen_Minh_Hoang_B.Derivative[0];
    (*lastU)[1] = HW7_Nguyen_Minh_Hoang_B.Derivative[1];

    /* End of Update for Derivative: '<S5>/Derivative1' */
    if (rtmIsMajorTimeStep(HW7_Nguyen_Minh_Hoang_M)) {
      /* Update for Delay: '<S2>/Delay' incorporates:
       *  Integrator: '<S2>/Integrator'
       */
      HW7_Nguyen_Minh_Hoang_DW.Delay_DSTATE[0] =
        HW7_Nguyen_Minh_Hoang_B.Integrator[0];

      /* Update for Delay: '<S2>/Delay1' incorporates:
       *  Integrator: '<S2>/Integrator1'
       */
      HW7_Nguyen_Minh_Hoang_DW.Delay1_DSTATE[0] =
        HW7_Nguyen_Minh_Hoang_B.Integrator1[0];

      /* Update for Delay: '<S2>/Delay' incorporates:
       *  Integrator: '<S2>/Integrator'
       */
      HW7_Nguyen_Minh_Hoang_DW.Delay_DSTATE[1] =
        HW7_Nguyen_Minh_Hoang_B.Integrator[1];

      /* Update for Delay: '<S2>/Delay1' incorporates:
       *  Integrator: '<S2>/Integrator1'
       */
      HW7_Nguyen_Minh_Hoang_DW.Delay1_DSTATE[1] =
        HW7_Nguyen_Minh_Hoang_B.Integrator1[1];
    }
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(HW7_Nguyen_Minh_Hoang_M)) {
    /* signal main to stop simulation */
    {                                  /* Sample time: [0.0s, 0.0s] */
      if ((rtmGetTFinal(HW7_Nguyen_Minh_Hoang_M)!=-1) &&
          !((rtmGetTFinal(HW7_Nguyen_Minh_Hoang_M)-
             (((HW7_Nguyen_Minh_Hoang_M->Timing.clockTick1+
                HW7_Nguyen_Minh_Hoang_M->Timing.clockTickH1* 4294967296.0)) *
              0.01)) > (((HW7_Nguyen_Minh_Hoang_M->Timing.clockTick1+
                          HW7_Nguyen_Minh_Hoang_M->Timing.clockTickH1*
                          4294967296.0)) * 0.01) * (DBL_EPSILON))) {
        rtmSetErrorStatus(HW7_Nguyen_Minh_Hoang_M, "Simulation finished");
      }
    }

    rt_ertODEUpdateContinuousStates(&HW7_Nguyen_Minh_Hoang_M->solverInfo);

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     * Timer of this task consists of two 32 bit unsigned integers.
     * The two integers represent the low bits Timing.clockTick0 and the high bits
     * Timing.clockTickH0. When the low bit overflows to 0, the high bits increment.
     */
    if (!(++HW7_Nguyen_Minh_Hoang_M->Timing.clockTick0)) {
      ++HW7_Nguyen_Minh_Hoang_M->Timing.clockTickH0;
    }

    HW7_Nguyen_Minh_Hoang_M->Timing.t[0] = rtsiGetSolverStopTime
      (&HW7_Nguyen_Minh_Hoang_M->solverInfo);

    {
      /* Update absolute timer for sample time: [0.01s, 0.0s] */
      /* The "clockTick1" counts the number of times the code of this task has
       * been executed. The resolution of this integer timer is 0.01, which is the step size
       * of the task. Size of "clockTick1" ensures timer will not overflow during the
       * application lifespan selected.
       * Timer of this task consists of two 32 bit unsigned integers.
       * The two integers represent the low bits Timing.clockTick1 and the high bits
       * Timing.clockTickH1. When the low bit overflows to 0, the high bits increment.
       */
      HW7_Nguyen_Minh_Hoang_M->Timing.clockTick1++;
      if (!HW7_Nguyen_Minh_Hoang_M->Timing.clockTick1) {
        HW7_Nguyen_Minh_Hoang_M->Timing.clockTickH1++;
      }
    }
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void HW7_Nguyen_Minh_Hoang_derivatives(void)
{
  XDot_HW7_Nguyen_Minh_Hoang_T *_rtXdot;
  _rtXdot = ((XDot_HW7_Nguyen_Minh_Hoang_T *) HW7_Nguyen_Minh_Hoang_M->derivs);

  /* Derivatives for Integrator: '<S2>/Integrator' incorporates:
   *  Integrator: '<S2>/Integrator1'
   */
  _rtXdot->Integrator_CSTATE[0] = HW7_Nguyen_Minh_Hoang_B.Integrator1[0];

  /* Derivatives for Integrator: '<S2>/Integrator1' */
  _rtXdot->Integrator1_CSTATE[0] = HW7_Nguyen_Minh_Hoang_B.the_2dot[0];

  /* Derivatives for Integrator: '<S2>/Integrator' incorporates:
   *  Integrator: '<S2>/Integrator1'
   */
  _rtXdot->Integrator_CSTATE[1] = HW7_Nguyen_Minh_Hoang_B.Integrator1[1];

  /* Derivatives for Integrator: '<S2>/Integrator1' */
  _rtXdot->Integrator1_CSTATE[1] = HW7_Nguyen_Minh_Hoang_B.the_2dot[1];
}

/* Model initialize function */
void HW7_Nguyen_Minh_Hoang_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* initialize real-time model */
  (void) memset((void *)HW7_Nguyen_Minh_Hoang_M, 0,
                sizeof(RT_MODEL_HW7_Nguyen_Minh_Hoan_T));

  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&HW7_Nguyen_Minh_Hoang_M->solverInfo,
                          &HW7_Nguyen_Minh_Hoang_M->Timing.simTimeStep);
    rtsiSetTPtr(&HW7_Nguyen_Minh_Hoang_M->solverInfo, &rtmGetTPtr
                (HW7_Nguyen_Minh_Hoang_M));
    rtsiSetStepSizePtr(&HW7_Nguyen_Minh_Hoang_M->solverInfo,
                       &HW7_Nguyen_Minh_Hoang_M->Timing.stepSize0);
    rtsiSetdXPtr(&HW7_Nguyen_Minh_Hoang_M->solverInfo,
                 &HW7_Nguyen_Minh_Hoang_M->derivs);
    rtsiSetContStatesPtr(&HW7_Nguyen_Minh_Hoang_M->solverInfo, (real_T **)
                         &HW7_Nguyen_Minh_Hoang_M->contStates);
    rtsiSetNumContStatesPtr(&HW7_Nguyen_Minh_Hoang_M->solverInfo,
      &HW7_Nguyen_Minh_Hoang_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&HW7_Nguyen_Minh_Hoang_M->solverInfo,
      &HW7_Nguyen_Minh_Hoang_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&HW7_Nguyen_Minh_Hoang_M->solverInfo,
      &HW7_Nguyen_Minh_Hoang_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&HW7_Nguyen_Minh_Hoang_M->solverInfo,
      &HW7_Nguyen_Minh_Hoang_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&HW7_Nguyen_Minh_Hoang_M->solverInfo, (boolean_T**)
      &HW7_Nguyen_Minh_Hoang_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&HW7_Nguyen_Minh_Hoang_M->solverInfo,
                          (&rtmGetErrorStatus(HW7_Nguyen_Minh_Hoang_M)));
    rtsiSetRTModelPtr(&HW7_Nguyen_Minh_Hoang_M->solverInfo,
                      HW7_Nguyen_Minh_Hoang_M);
  }

  rtsiSetSimTimeStep(&HW7_Nguyen_Minh_Hoang_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&HW7_Nguyen_Minh_Hoang_M->solverInfo,
    false);
  HW7_Nguyen_Minh_Hoang_M->intgData.y = HW7_Nguyen_Minh_Hoang_M->odeY;
  HW7_Nguyen_Minh_Hoang_M->intgData.f[0] = HW7_Nguyen_Minh_Hoang_M->odeF[0];
  HW7_Nguyen_Minh_Hoang_M->intgData.f[1] = HW7_Nguyen_Minh_Hoang_M->odeF[1];
  HW7_Nguyen_Minh_Hoang_M->intgData.f[2] = HW7_Nguyen_Minh_Hoang_M->odeF[2];
  HW7_Nguyen_Minh_Hoang_M->contStates = ((X_HW7_Nguyen_Minh_Hoang_T *)
    &HW7_Nguyen_Minh_Hoang_X);
  HW7_Nguyen_Minh_Hoang_M->contStateDisabled = ((XDis_HW7_Nguyen_Minh_Hoang_T *)
    &HW7_Nguyen_Minh_Hoang_XDis);
  HW7_Nguyen_Minh_Hoang_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&HW7_Nguyen_Minh_Hoang_M->solverInfo, (void *)
                    &HW7_Nguyen_Minh_Hoang_M->intgData);
  rtsiSetSolverName(&HW7_Nguyen_Minh_Hoang_M->solverInfo,"ode3");
  rtmSetTPtr(HW7_Nguyen_Minh_Hoang_M, &HW7_Nguyen_Minh_Hoang_M->Timing.tArray[0]);
  rtmSetTFinal(HW7_Nguyen_Minh_Hoang_M, 2.0);
  HW7_Nguyen_Minh_Hoang_M->Timing.stepSize0 = 0.01;

  /* Setup for data logging */
  {
    static RTWLogInfo rt_DataLoggingInfo;
    rt_DataLoggingInfo.loggingInterval = (NULL);
    HW7_Nguyen_Minh_Hoang_M->rtwLogInfo = &rt_DataLoggingInfo;
  }

  /* Setup for data logging */
  {
    rtliSetLogXSignalInfo(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, (NULL));
    rtliSetLogXSignalPtrs(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, (NULL));
    rtliSetLogT(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, "tout");
    rtliSetLogX(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, "");
    rtliSetLogXFinal(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, "");
    rtliSetLogVarNameModifier(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, "rt_");
    rtliSetLogFormat(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, 4);
    rtliSetLogMaxRows(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, 0);
    rtliSetLogDecimation(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, 1);
    rtliSetLogY(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, "");
    rtliSetLogYSignalInfo(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, (NULL));
    rtliSetLogYSignalPtrs(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, (NULL));
  }

  /* block I/O */
  (void) memset(((void *) &HW7_Nguyen_Minh_Hoang_B), 0,
                sizeof(B_HW7_Nguyen_Minh_Hoang_T));

  /* states (continuous) */
  {
    (void) memset((void *)&HW7_Nguyen_Minh_Hoang_X, 0,
                  sizeof(X_HW7_Nguyen_Minh_Hoang_T));
  }

  /* disabled states */
  {
    (void) memset((void *)&HW7_Nguyen_Minh_Hoang_XDis, 0,
                  sizeof(XDis_HW7_Nguyen_Minh_Hoang_T));
  }

  /* states (dwork) */
  (void) memset((void *)&HW7_Nguyen_Minh_Hoang_DW, 0,
                sizeof(DW_HW7_Nguyen_Minh_Hoang_T));

  /* Matfile logging */
  rt_StartDataLoggingWithStartTime(HW7_Nguyen_Minh_Hoang_M->rtwLogInfo, 0.0,
    rtmGetTFinal(HW7_Nguyen_Minh_Hoang_M),
    HW7_Nguyen_Minh_Hoang_M->Timing.stepSize0, (&rtmGetErrorStatus
    (HW7_Nguyen_Minh_Hoang_M)));

  /* SetupRuntimeResources for Scope: '<Root>/Observer' */
  {
    RTWLogSignalInfo rt_ScopeSignalInfo;
    static int_T rt_ScopeSignalWidths[] = { 2, 2, 2, 2 };

    static int_T rt_ScopeSignalNumDimensions[] = { 1, 1, 1, 2 };

    static int_T rt_ScopeSignalDimensions[] = { 2, 2, 2, 2, 1 };

    static void *rt_ScopeCurrSigDims[] = { (NULL), (NULL), (NULL), (NULL), (NULL)
    };

    static int_T rt_ScopeCurrSigDimsSize[] = { 4, 4, 4, 4, 4 };

    static const char_T *rt_ScopeSignalLabels[] = { "",
      "",
      "",
      "" };

    static char_T rt_ScopeSignalTitles[] = "";
    static int_T rt_ScopeSignalTitleLengths[] = { 0, 0, 0, 0 };

    static boolean_T rt_ScopeSignalIsVarDims[] = { 0, 0, 0, 0 };

    static int_T rt_ScopeSignalPlotStyles[] = { 0, 0, 0, 0, 0, 0, 0, 0 };

    BuiltInDTypeId dTypes[4] = { SS_DOUBLE, SS_DOUBLE, SS_DOUBLE, SS_DOUBLE };

    static char_T rt_ScopeBlockName[] = "HW7_Nguyen_Minh_Hoang/Observer";
    static int_T rt_ScopeFrameData[] = { 0, 0, 0, 0 };

    static RTWPreprocessingFcnPtr rt_ScopeSignalLoggingPreprocessingFcnPtrs[] =
      {
      (NULL), (NULL), (NULL), (NULL), (NULL)
    };

    rt_ScopeSignalInfo.numSignals = 4;
    rt_ScopeSignalInfo.numCols = rt_ScopeSignalWidths;
    rt_ScopeSignalInfo.numDims = rt_ScopeSignalNumDimensions;
    rt_ScopeSignalInfo.dims = rt_ScopeSignalDimensions;
    rt_ScopeSignalInfo.isVarDims = rt_ScopeSignalIsVarDims;
    rt_ScopeSignalInfo.currSigDims = rt_ScopeCurrSigDims;
    rt_ScopeSignalInfo.currSigDimsSize = rt_ScopeCurrSigDimsSize;
    rt_ScopeSignalInfo.dataTypes = dTypes;
    rt_ScopeSignalInfo.complexSignals = (NULL);
    rt_ScopeSignalInfo.frameData = rt_ScopeFrameData;
    rt_ScopeSignalInfo.preprocessingPtrs =
      rt_ScopeSignalLoggingPreprocessingFcnPtrs;
    rt_ScopeSignalInfo.labels.cptr = rt_ScopeSignalLabels;
    rt_ScopeSignalInfo.titles = rt_ScopeSignalTitles;
    rt_ScopeSignalInfo.titleLengths = rt_ScopeSignalTitleLengths;
    rt_ScopeSignalInfo.plotStyles = rt_ScopeSignalPlotStyles;
    rt_ScopeSignalInfo.blockNames.cptr = (NULL);
    rt_ScopeSignalInfo.stateNames.cptr = (NULL);
    rt_ScopeSignalInfo.crossMdlRef = (NULL);
    rt_ScopeSignalInfo.dataTypeConvert = (NULL);
    HW7_Nguyen_Minh_Hoang_DW.Observer_PWORK.LoggedData[0] =
      rt_CreateStructLogVar(
      HW7_Nguyen_Minh_Hoang_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(HW7_Nguyen_Minh_Hoang_M),
      HW7_Nguyen_Minh_Hoang_M->Timing.stepSize0,
      (&rtmGetErrorStatus(HW7_Nguyen_Minh_Hoang_M)),
      "ScopeData",
      1,
      0,
      1,
      0.01,
      &rt_ScopeSignalInfo,
      rt_ScopeBlockName);
    if (HW7_Nguyen_Minh_Hoang_DW.Observer_PWORK.LoggedData[0] == (NULL))
      return;
  }

  /* InitializeConditions for Derivative: '<S5>/Derivative' */
  HW7_Nguyen_Minh_Hoang_DW.TimeStampA = (rtInf);
  HW7_Nguyen_Minh_Hoang_DW.TimeStampB = (rtInf);

  /* InitializeConditions for Derivative: '<S5>/Derivative1' */
  HW7_Nguyen_Minh_Hoang_DW.TimeStampA_l = (rtInf);
  HW7_Nguyen_Minh_Hoang_DW.TimeStampB_b = (rtInf);

  /* InitializeConditions for Integrator: '<S2>/Integrator' */
  HW7_Nguyen_Minh_Hoang_X.Integrator_CSTATE[0] =
    HW7_Nguyen_Minh_Hoang_P.Integrator_IC[0];

  /* InitializeConditions for Integrator: '<S2>/Integrator1' */
  HW7_Nguyen_Minh_Hoang_X.Integrator1_CSTATE[0] =
    HW7_Nguyen_Minh_Hoang_P.Integrator1_IC[0];

  /* InitializeConditions for Delay: '<S2>/Delay' */
  HW7_Nguyen_Minh_Hoang_DW.Delay_DSTATE[0] =
    HW7_Nguyen_Minh_Hoang_P.Delay_InitialCondition;

  /* InitializeConditions for Delay: '<S2>/Delay1' */
  HW7_Nguyen_Minh_Hoang_DW.Delay1_DSTATE[0] =
    HW7_Nguyen_Minh_Hoang_P.Delay1_InitialCondition;

  /* InitializeConditions for Integrator: '<S2>/Integrator' */
  HW7_Nguyen_Minh_Hoang_X.Integrator_CSTATE[1] =
    HW7_Nguyen_Minh_Hoang_P.Integrator_IC[1];

  /* InitializeConditions for Integrator: '<S2>/Integrator1' */
  HW7_Nguyen_Minh_Hoang_X.Integrator1_CSTATE[1] =
    HW7_Nguyen_Minh_Hoang_P.Integrator1_IC[1];

  /* InitializeConditions for Delay: '<S2>/Delay' */
  HW7_Nguyen_Minh_Hoang_DW.Delay_DSTATE[1] =
    HW7_Nguyen_Minh_Hoang_P.Delay_InitialCondition;

  /* InitializeConditions for Delay: '<S2>/Delay1' */
  HW7_Nguyen_Minh_Hoang_DW.Delay1_DSTATE[1] =
    HW7_Nguyen_Minh_Hoang_P.Delay1_InitialCondition;
}

/* Model terminate function */
void HW7_Nguyen_Minh_Hoang_terminate(void)
{
  /* (no terminate code required) */
}
