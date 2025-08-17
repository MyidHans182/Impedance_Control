/*
 * Open_loop_EHPS_v2020.c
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
#include "rtwtypes.h"
#include "Open_loop_EHPS_v2020_private.h"
#include <math.h>
#include <string.h>
#include "rt_nonfinite.h"

const real_T Open_loop_EHPS_v2020_RGND = 0.0;/* real_T ground */

/* Block signals (default storage) */
B_Open_loop_EHPS_v2020_T Open_loop_EHPS_v2020_B;

/* Continuous states */
X_Open_loop_EHPS_v2020_T Open_loop_EHPS_v2020_X;

/* Disabled State Vector */
XDis_Open_loop_EHPS_v2020_T Open_loop_EHPS_v2020_XDis;

/* Block states (default storage) */
DW_Open_loop_EHPS_v2020_T Open_loop_EHPS_v2020_DW;

/* Real-time model */
static RT_MODEL_Open_loop_EHPS_v2020_T Open_loop_EHPS_v2020_M_;
RT_MODEL_Open_loop_EHPS_v2020_T *const Open_loop_EHPS_v2020_M =
  &Open_loop_EHPS_v2020_M_;

/*
 * This function updates continuous states using the ODE4 fixed-step
 * solver algorithm
 */
static void rt_ertODEUpdateContinuousStates(RTWSolverInfo *si )
{
  time_T t = rtsiGetT(si);
  time_T tnew = rtsiGetSolverStopTime(si);
  time_T h = rtsiGetStepSize(si);
  real_T *x = rtsiGetContStates(si);
  ODE4_IntgData *id = (ODE4_IntgData *)rtsiGetSolverData(si);
  real_T *y = id->y;
  real_T *f0 = id->f[0];
  real_T *f1 = id->f[1];
  real_T *f2 = id->f[2];
  real_T *f3 = id->f[3];
  real_T temp;
  int_T i;
  int_T nXc = 14;
  rtsiSetSimTimeStep(si,MINOR_TIME_STEP);

  /* Save the state values at time t in y, we'll use x as ynew. */
  (void) memcpy(y, x,
                (uint_T)nXc*sizeof(real_T));

  /* Assumes that rtsiSetT and ModelOutputs are up-to-date */
  /* f0 = f(t,y) */
  rtsiSetdX(si, f0);
  Open_loop_EHPS_v2020_derivatives();

  /* f1 = f(t + (h/2), y + (h/2)*f0) */
  temp = 0.5 * h;
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (temp*f0[i]);
  }

  rtsiSetT(si, t + temp);
  rtsiSetdX(si, f1);
  Open_loop_EHPS_v2020_step();
  Open_loop_EHPS_v2020_derivatives();

  /* f2 = f(t + (h/2), y + (h/2)*f1) */
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (temp*f1[i]);
  }

  rtsiSetdX(si, f2);
  Open_loop_EHPS_v2020_step();
  Open_loop_EHPS_v2020_derivatives();

  /* f3 = f(t + h, y + h*f2) */
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (h*f2[i]);
  }

  rtsiSetT(si, tnew);
  rtsiSetdX(si, f3);
  Open_loop_EHPS_v2020_step();
  Open_loop_EHPS_v2020_derivatives();

  /* tnew = t + h
     ynew = y + (h/6)*(f0 + 2*f1 + 2*f2 + 2*f3) */
  temp = h / 6.0;
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + temp*(f0[i] + 2.0*f1[i] + 2.0*f2[i] + f3[i]);
  }

  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);
}

real_T rt_powd_snf(real_T u0, real_T u1)
{
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else {
    real_T tmp;
    real_T tmp_0;
    tmp = fabs(u0);
    tmp_0 = fabs(u1);
    if (rtIsInf(u1)) {
      if (tmp == 1.0) {
        y = 1.0;
      } else if (tmp > 1.0) {
        if (u1 > 0.0) {
          y = (rtInf);
        } else {
          y = 0.0;
        }
      } else if (u1 > 0.0) {
        y = 0.0;
      } else {
        y = (rtInf);
      }
    } else if (tmp_0 == 0.0) {
      y = 1.0;
    } else if (tmp_0 == 1.0) {
      if (u1 > 0.0) {
        y = u0;
      } else {
        y = 1.0 / u0;
      }
    } else if (u1 == 2.0) {
      y = u0 * u0;
    } else if ((u1 == 0.5) && (u0 >= 0.0)) {
      y = sqrt(u0);
    } else if ((u0 < 0.0) && (u1 > floor(u1))) {
      y = (rtNaN);
    } else {
      y = pow(u0, u1);
    }
  }

  return y;
}

/*
 * Output and update for atomic system:
 *    '<S3>/SOED'
 *    '<S4>/SOED'
 *    '<S8>/SOED'
 */
void Open_loop_EHPS_v2020_SOED(real_T rtu_ka1, real_T rtu_ka2, real_T rtu_x1,
  real_T rtu_z1, real_T rtu_z2, real_T rtu_z3, B_SOED_Open_loop_EHPS_v2020_T
  *localB)
{
  real_T dz1_tmp;
  dz1_tmp = rtu_z1 - rtu_x1;
  dz1_tmp = rt_powd_snf(fabs(dz1_tmp), 0.66666666666666663) * -rtu_ka1 * tanh
    (dz1_tmp * 10000.0) + rtu_z2;
  localB->dz1 = dz1_tmp;
  dz1_tmp = rtu_z2 - dz1_tmp;
  localB->dz2 = sqrt(fabs(dz1_tmp)) * -rtu_ka2 * tanh(dz1_tmp * 10000.0) +
    rtu_z3;
}

/*
 * Output and update for atomic system:
 *    '<S3>/valve-controlled'
 *    '<S4>/valve-controlled'
 */
void Open_loop_EHPS__valvecontrolled(real_T rtu_para, real_T rtu_para_e, real_T
  rtu_para_n, real_T rtu_para_l, real_T rtu_para_f, real_T rtu_para_c, real_T
  rtu_para_nz, real_T rtu_para_o, real_T rtu_para_p, real_T rtu_para_m, real_T
  rtu_para_i, real_T rtu_para_f0, real_T rtu_para_fx, real_T rtu_para_br, real_T
  rtu_para_j, real_T rtu_para_cb, real_T rtu_u, real_T rtu_x1, real_T rtu_x2,
  real_T rtu_P1, real_T rtu_P2, B_valvecontrolled_Open_loop_E_T *localB)
{
  real_T A;
  real_T PL;
  real_T dP1_tmp;

  /* SignalConversion generated from: '<S11>/ SFunction ' */
  A = (rtu_para + rtu_para_e) / 2.0;
  PL = rtu_P1 - rtu_P2;

  /* SignalConversion generated from: '<S11>/ SFunction ' */
  PL = (0.0 * rtu_para_i * (PL * PL) + rtu_para_f0 * PL) + 0.0 * rtu_para_fx;
  dP1_tmp = rtu_para_nz * rtu_para_br * rtu_u;
  localB->dP1 = ((dP1_tmp - rtu_para * rtu_x2) - PL) * (rtu_para_o / (rtu_para *
    rtu_x1 + rtu_para_p));
  localB->dP2 = ((rtu_para_e * rtu_x2 + -dP1_tmp) + PL) * (rtu_para_o /
    (rtu_para_m - rtu_para_e * rtu_x1));
  localB->dx1 = rtu_x2;

  /* SignalConversion generated from: '<S11>/ SFunction ' */
  localB->dx2 = (0.5 * rtu_para_j * 9.81 * rtu_para_n * sin(rtu_x1) +
                 rtu_para_cb) * -(1.0 / rtu_para_l) + ((tanh(10000.0 * rtu_x2) *
    rtu_para_c + rtu_para_f * rtu_x2) * -(1.0 / rtu_para_l) + (A * rtu_P1 - A *
    rtu_P2) * (1.0 / rtu_para_l));
}

/* Model step function */
void Open_loop_EHPS_v2020_step(void)
{
  /* local block i/o variables */
  real_T rtb_Integrator1;
  real_T rtb_u3;
  real_T rtb_u7;
  real_T rtb_Integrator1_a;
  real_T rtb_Integrator_f;
  real_T rtb_FilterCoefficient;
  real_T rtb_DiscreteTimeIntegrator8;
  real_T rtb_DiscreteTimeIntegrator9;
  real_T rtb_DiscreteTimeIntegrator8_e;
  real_T rtb_DiscreteTimeIntegrator9_k;
  real_T rtb_IntegralGain;
  real_T rtb_DiscreteTimeIntegrator8_g;
  real_T rtb_DiscreteTimeIntegrator9_o;
  if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
    /* set solver stop time */
    if (!(Open_loop_EHPS_v2020_M->Timing.clockTick0+1)) {
      rtsiSetSolverStopTime(&Open_loop_EHPS_v2020_M->solverInfo,
                            ((Open_loop_EHPS_v2020_M->Timing.clockTickH0 + 1) *
        Open_loop_EHPS_v2020_M->Timing.stepSize0 * 4294967296.0));
    } else {
      rtsiSetSolverStopTime(&Open_loop_EHPS_v2020_M->solverInfo,
                            ((Open_loop_EHPS_v2020_M->Timing.clockTick0 + 1) *
        Open_loop_EHPS_v2020_M->Timing.stepSize0 +
        Open_loop_EHPS_v2020_M->Timing.clockTickH0 *
        Open_loop_EHPS_v2020_M->Timing.stepSize0 * 4294967296.0));
    }
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(Open_loop_EHPS_v2020_M)) {
    Open_loop_EHPS_v2020_M->Timing.t[0] = rtsiGetT
      (&Open_loop_EHPS_v2020_M->solverInfo);
  }

  {
    real_T e1;
    real_T e2;
    real_T rtb_Derivative1;
    real_T rtb_Derivative2;
    real_T rtb_Derivative3;
    real_T *lastU;

    /* Clock: '<Root>/Clock' incorporates:
     *  Derivative: '<Root>/Derivative1'
     *  Derivative: '<Root>/Derivative2'
     *  Derivative: '<Root>/Derivative3'
     */
    rtb_Derivative3 = Open_loop_EHPS_v2020_M->Timing.t[0];

    /* MATLAB Function: '<Root>/MATLAB Function1' incorporates:
     *  Clock: '<Root>/Clock'
     */
    Open_loop_EHPS_v2020_B.xd = sin(3.1415926535897931 * rtb_Derivative3) *
      0.3490658503988659;

    /* Integrator: '<S4>/Integrator' */
    /* Limited  Integrator  */
    if (Open_loop_EHPS_v2020_X.Integrator_CSTATE >=
        Open_loop_EHPS_v2020_P.Integrator_UpperSat) {
      Open_loop_EHPS_v2020_X.Integrator_CSTATE =
        Open_loop_EHPS_v2020_P.Integrator_UpperSat;
    } else if (Open_loop_EHPS_v2020_X.Integrator_CSTATE <=
               Open_loop_EHPS_v2020_P.Integrator_LowerSat) {
      Open_loop_EHPS_v2020_X.Integrator_CSTATE =
        Open_loop_EHPS_v2020_P.Integrator_LowerSat;
    }

    /* Integrator: '<S4>/Integrator' */
    Open_loop_EHPS_v2020_B.Integrator = Open_loop_EHPS_v2020_X.Integrator_CSTATE;

    /* Integrator: '<S3>/Integrator' */
    Open_loop_EHPS_v2020_B.Integrator_c =
      Open_loop_EHPS_v2020_X.Integrator_CSTATE_a;

    /* Sum: '<Root>/Sum' incorporates:
     *  Sum: '<Root>/ePID'
     */
    rtb_Derivative1 = Open_loop_EHPS_v2020_B.xd -
      Open_loop_EHPS_v2020_B.Integrator;

    /* Sum: '<Root>/Sum' */
    Open_loop_EHPS_v2020_B.Sum = rtb_Derivative1;

    /* Sum: '<Root>/Sum1' */
    Open_loop_EHPS_v2020_B.Sum1 = Open_loop_EHPS_v2020_B.xd -
      Open_loop_EHPS_v2020_B.Integrator_c;

    /* Sum: '<Root>/ePID' */
    Open_loop_EHPS_v2020_B.ePID = rtb_Derivative1;
    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* Gain: '<S48>/Filter Coefficient' incorporates:
       *  DiscreteIntegrator: '<S40>/Filter'
       *  Gain: '<S39>/Derivative Gain'
       *  Sum: '<S40>/SumD'
       */
      rtb_FilterCoefficient = (Open_loop_EHPS_v2020_P.PIDController_D *
        Open_loop_EHPS_v2020_B.ePID - Open_loop_EHPS_v2020_DW.Filter_DSTATE) *
        Open_loop_EHPS_v2020_P.PIDController_N;

      /* Sum: '<S54>/Sum' incorporates:
       *  DiscreteIntegrator: '<S45>/Integrator'
       *  Gain: '<S50>/Proportional Gain'
       */
      rtb_Derivative1 = (Open_loop_EHPS_v2020_P.PIDController_P *
                         Open_loop_EHPS_v2020_B.ePID +
                         Open_loop_EHPS_v2020_DW.Integrator_DSTATE) +
        rtb_FilterCoefficient;

      /* Saturate: '<Root>/Saturation3' */
      if (rtb_Derivative1 > Open_loop_EHPS_v2020_P.Saturation3_UpperSat) {
        rtb_Derivative1 = Open_loop_EHPS_v2020_P.Saturation3_UpperSat;
      } else if (rtb_Derivative1 < Open_loop_EHPS_v2020_P.Saturation3_LowerSat)
      {
        rtb_Derivative1 = Open_loop_EHPS_v2020_P.Saturation3_LowerSat;
      }

      /* Gain: '<Root>/Gain' incorporates:
       *  Saturate: '<Root>/Saturation3'
       */
      Open_loop_EHPS_v2020_B.Gain = Open_loop_EHPS_v2020_P.Gain_Gain *
        rtb_Derivative1;
    }

    /* Integrator: '<S3>/Integrator1' */
    rtb_Integrator1 = Open_loop_EHPS_v2020_X.Integrator1_CSTATE;

    /* Derivative: '<Root>/Derivative1' */
    if ((Open_loop_EHPS_v2020_DW.TimeStampA >= rtb_Derivative3) &&
        (Open_loop_EHPS_v2020_DW.TimeStampB >= rtb_Derivative3)) {
      rtb_Derivative1 = 0.0;
    } else {
      e2 = Open_loop_EHPS_v2020_DW.TimeStampA;
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeA;
      if (Open_loop_EHPS_v2020_DW.TimeStampA <
          Open_loop_EHPS_v2020_DW.TimeStampB) {
        if (Open_loop_EHPS_v2020_DW.TimeStampB < rtb_Derivative3) {
          e2 = Open_loop_EHPS_v2020_DW.TimeStampB;
          lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeB;
        }
      } else if (Open_loop_EHPS_v2020_DW.TimeStampA >= rtb_Derivative3) {
        e2 = Open_loop_EHPS_v2020_DW.TimeStampB;
        lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeB;
      }

      rtb_Derivative1 = (Open_loop_EHPS_v2020_B.xd - *lastU) / (rtb_Derivative3
        - e2);
    }

    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* UnitDelay: '<Root>/Unit Delay2' */
      Open_loop_EHPS_v2020_B.UnitDelay2 =
        Open_loop_EHPS_v2020_DW.UnitDelay2_DSTATE;
    }

    /* Derivative: '<Root>/Derivative2' */
    if ((Open_loop_EHPS_v2020_DW.TimeStampA_k >= rtb_Derivative3) &&
        (Open_loop_EHPS_v2020_DW.TimeStampB_o >= rtb_Derivative3)) {
      rtb_Derivative2 = 0.0;
    } else {
      e2 = Open_loop_EHPS_v2020_DW.TimeStampA_k;
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeA_b;
      if (Open_loop_EHPS_v2020_DW.TimeStampA_k <
          Open_loop_EHPS_v2020_DW.TimeStampB_o) {
        if (Open_loop_EHPS_v2020_DW.TimeStampB_o < rtb_Derivative3) {
          e2 = Open_loop_EHPS_v2020_DW.TimeStampB_o;
          lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeB_h;
        }
      } else if (Open_loop_EHPS_v2020_DW.TimeStampA_k >= rtb_Derivative3) {
        e2 = Open_loop_EHPS_v2020_DW.TimeStampB_o;
        lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeB_h;
      }

      rtb_Derivative2 = (Open_loop_EHPS_v2020_B.UnitDelay2 - *lastU) /
        (rtb_Derivative3 - e2);
    }

    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* UnitDelay: '<Root>/Unit Delay1' */
      Open_loop_EHPS_v2020_B.UnitDelay1 =
        Open_loop_EHPS_v2020_DW.UnitDelay1_DSTATE;
    }

    /* Derivative: '<Root>/Derivative3' */
    if ((Open_loop_EHPS_v2020_DW.TimeStampA_n >= rtb_Derivative3) &&
        (Open_loop_EHPS_v2020_DW.TimeStampB_h >= rtb_Derivative3)) {
      rtb_Derivative3 = 0.0;
    } else {
      e2 = Open_loop_EHPS_v2020_DW.TimeStampA_n;
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeA_n;
      if (Open_loop_EHPS_v2020_DW.TimeStampA_n <
          Open_loop_EHPS_v2020_DW.TimeStampB_h) {
        if (Open_loop_EHPS_v2020_DW.TimeStampB_h < rtb_Derivative3) {
          e2 = Open_loop_EHPS_v2020_DW.TimeStampB_h;
          lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeB_c;
        }
      } else if (Open_loop_EHPS_v2020_DW.TimeStampA_n >= rtb_Derivative3) {
        e2 = Open_loop_EHPS_v2020_DW.TimeStampB_h;
        lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeB_c;
      }

      rtb_Derivative3 = (Open_loop_EHPS_v2020_B.UnitDelay1 - *lastU) /
        (rtb_Derivative3 - e2);
    }

    /* Integrator: '<S3>/Integrator2' */
    /* Limited  Integrator  */
    if (Open_loop_EHPS_v2020_X.Integrator2_CSTATE >= Open_loop_EHPS_v2020_P.Ps)
    {
      Open_loop_EHPS_v2020_X.Integrator2_CSTATE = Open_loop_EHPS_v2020_P.Ps;
    } else if (Open_loop_EHPS_v2020_X.Integrator2_CSTATE <=
               Open_loop_EHPS_v2020_P.Pt) {
      Open_loop_EHPS_v2020_X.Integrator2_CSTATE = Open_loop_EHPS_v2020_P.Pt;
    }

    /* Integrator: '<S3>/Integrator2' */
    Open_loop_EHPS_v2020_B.Integrator2 =
      Open_loop_EHPS_v2020_X.Integrator2_CSTATE;

    /* Integrator: '<S3>/Integrator3' */
    /* Limited  Integrator  */
    if (Open_loop_EHPS_v2020_X.Integrator3_CSTATE >= Open_loop_EHPS_v2020_P.Ps)
    {
      Open_loop_EHPS_v2020_X.Integrator3_CSTATE = Open_loop_EHPS_v2020_P.Ps;
    } else if (Open_loop_EHPS_v2020_X.Integrator3_CSTATE <=
               Open_loop_EHPS_v2020_P.Pt) {
      Open_loop_EHPS_v2020_X.Integrator3_CSTATE = Open_loop_EHPS_v2020_P.Pt;
    }

    /* Integrator: '<S3>/Integrator3' */
    Open_loop_EHPS_v2020_B.Integrator3 =
      Open_loop_EHPS_v2020_X.Integrator3_CSTATE;
    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* Gain: '<S9>/Gain6' incorporates:
       *  Constant: '<S9>/A1'
       */
      Open_loop_EHPS_v2020_B.u = Open_loop_EHPS_v2020_P.Gain6_Gain *
        Open_loop_EHPS_v2020_P.A1_Value;

      /* Gain: '<S9>/Gain7' incorporates:
       *  Constant: '<S9>/A2'
       */
      Open_loop_EHPS_v2020_B.u_o = Open_loop_EHPS_v2020_P.Gain7_Gain *
        Open_loop_EHPS_v2020_P.A2_Value;

      /* Gain: '<S9>/Gain4' incorporates:
       *  Constant: '<S9>/b1*x2'
       */
      Open_loop_EHPS_v2020_B.u_e = Open_loop_EHPS_v2020_P.Gain4_Gain *
        Open_loop_EHPS_v2020_P.b1x2_Value;

      /* Gain: '<S9>/Gain5' incorporates:
       *  Constant: '<S9>/b2*sign(x2)'
       */
      Open_loop_EHPS_v2020_B.u_g = Open_loop_EHPS_v2020_P.Gain5_Gain *
        Open_loop_EHPS_v2020_P.b2signx2_Value;

      /* Gain: '<S9>/Gain3' incorporates:
       *  Constant: '<S9>/lambda'
       */
      Open_loop_EHPS_v2020_B.u3 = Open_loop_EHPS_v2020_P.Gain3_Gain *
        Open_loop_EHPS_v2020_P.lambda_Value;

      /* MATLAB Function: '<S9>/MATLAB Function' */
      Open_loop_EHPS_v2020_B.V01 = Open_loop_EHPS_v2020_B.u * 60.0 *
        3.1415926535897931 / 180.0 + 1.2499999999999999E-6;
      Open_loop_EHPS_v2020_B.V02 = Open_loop_EHPS_v2020_B.u_o * 60.0 *
        3.1415926535897931 / 180.0 + 1.2499999999999999E-6;

      /* Gain: '<S9>/Gain' incorporates:
       *  Constant: '<S9>/Ct2'
       */
      Open_loop_EHPS_v2020_B.u2 = Open_loop_EHPS_v2020_P.Gain_Gain_p *
        Open_loop_EHPS_v2020_P.Ct2_Value;
    }

    /* Step: '<S9>/Step1' incorporates:
     *  Step: '<S9>/Step2'
     */
    e2 = Open_loop_EHPS_v2020_M->Timing.t[0];
    if (e2 < Open_loop_EHPS_v2020_P.Step1_Time) {
      e1 = Open_loop_EHPS_v2020_P.Step1_Y0;
    } else {
      e1 = Open_loop_EHPS_v2020_P.Step1_YFinal;
    }

    /* Gain: '<S9>/Gain1' incorporates:
     *  Step: '<S9>/Step1'
     */
    rtb_u3 = Open_loop_EHPS_v2020_P.Gain1_Gain * e1;
    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* Gain: '<S9>/Gain2' incorporates:
       *  Constant: '<S9>/Ct0'
       */
      Open_loop_EHPS_v2020_B.u4 = Open_loop_EHPS_v2020_P.Gain2_Gain *
        Open_loop_EHPS_v2020_P.Ct0_Value;

      /* Sin: '<S9>/ref' */
      if (Open_loop_EHPS_v2020_DW.systemEnable != 0) {
        e1 = Open_loop_EHPS_v2020_P.ref_Freq *
          (((Open_loop_EHPS_v2020_M->Timing.clockTick1+
             Open_loop_EHPS_v2020_M->Timing.clockTickH1* 4294967296.0)) * 0.0001);
        Open_loop_EHPS_v2020_DW.lastSin = sin(e1);
        Open_loop_EHPS_v2020_DW.lastCos = cos(e1);
        Open_loop_EHPS_v2020_DW.systemEnable = 0;
      }

      /* Sin: '<S9>/ref1' */
      if (Open_loop_EHPS_v2020_DW.systemEnable_b != 0) {
        e1 = Open_loop_EHPS_v2020_P.ref1_Freq *
          (((Open_loop_EHPS_v2020_M->Timing.clockTick1+
             Open_loop_EHPS_v2020_M->Timing.clockTickH1* 4294967296.0)) * 0.0001);
        Open_loop_EHPS_v2020_DW.lastSin_j = sin(e1);
        Open_loop_EHPS_v2020_DW.lastCos_m = cos(e1);
        Open_loop_EHPS_v2020_DW.systemEnable_b = 0;
      }

      /* Gain: '<S9>/Gain9' incorporates:
       *  Product: '<S9>/Divide'
       *  Sin: '<S9>/ref'
       *  Sin: '<S9>/ref1'
       */
      Open_loop_EHPS_v2020_B.u6 = (((Open_loop_EHPS_v2020_DW.lastSin *
        Open_loop_EHPS_v2020_P.ref_PCos + Open_loop_EHPS_v2020_DW.lastCos *
        Open_loop_EHPS_v2020_P.ref_PSin) * Open_loop_EHPS_v2020_P.ref_HCos +
        (Open_loop_EHPS_v2020_DW.lastCos * Open_loop_EHPS_v2020_P.ref_PCos -
         Open_loop_EHPS_v2020_DW.lastSin * Open_loop_EHPS_v2020_P.ref_PSin) *
        Open_loop_EHPS_v2020_P.ref_Hsin) * Open_loop_EHPS_v2020_P.ref_Amp +
        Open_loop_EHPS_v2020_P.ref_Bias) * (((Open_loop_EHPS_v2020_DW.lastSin_j *
        Open_loop_EHPS_v2020_P.ref1_PCos + Open_loop_EHPS_v2020_DW.lastCos_m *
        Open_loop_EHPS_v2020_P.ref1_PSin) * Open_loop_EHPS_v2020_P.ref1_HCos +
        (Open_loop_EHPS_v2020_DW.lastCos_m * Open_loop_EHPS_v2020_P.ref1_PCos -
         Open_loop_EHPS_v2020_DW.lastSin_j * Open_loop_EHPS_v2020_P.ref1_PSin) *
        Open_loop_EHPS_v2020_P.ref1_Hsin) * Open_loop_EHPS_v2020_P.ref1_Amp +
        Open_loop_EHPS_v2020_P.ref1_Bias) * Open_loop_EHPS_v2020_P.Gain9_Gain;
    }

    /* Step: '<S9>/Step2' */
    if (e2 < Open_loop_EHPS_v2020_P.Step2_Time) {
      e2 = Open_loop_EHPS_v2020_P.Step2_Y0;
    } else {
      e2 = Open_loop_EHPS_v2020_P.Step2_YFinal;
    }

    /* Gain: '<S9>/Gain8' incorporates:
     *  Step: '<S9>/Step2'
     */
    rtb_u7 = Open_loop_EHPS_v2020_P.Gain8_Gain * e2;

    /* MATLAB Function: '<Root>/BSC' incorporates:
     *  SignalConversion generated from: '<S1>/ SFunction '
     */
    e1 = Open_loop_EHPS_v2020_B.Integrator_c - Open_loop_EHPS_v2020_B.xd;
    rtb_Derivative1 -= 300.0 * e1;
    e2 = rtb_Integrator1 - rtb_Derivative1;
    rtb_Derivative2 = ((rtb_Derivative2 - -100.0) - e1) - 1500.0 * e2;
    e1 = 1.0 / (Open_loop_EHPS_v2020_B.u * Open_loop_EHPS_v2020_B.Integrator_c +
                Open_loop_EHPS_v2020_B.V01) + 1.0 / (Open_loop_EHPS_v2020_B.V02
      - Open_loop_EHPS_v2020_B.u_o * Open_loop_EHPS_v2020_B.Integrator_c);
    Open_loop_EHPS_v2020_B.u_b = (((-(-e1 * 0.051232010460000005 / 0.2 *
      rtb_Integrator1 - e1 * 43831.499999999993 * 4.267E-12) + rtb_Derivative3)
      - ((Open_loop_EHPS_v2020_B.Integrator2 -
          Open_loop_EHPS_v2020_B.Integrator3) * 5.8442E-6 - rtb_Derivative2)) -
      e2) * (1.0 / (e1 * 0.000135351672 / 0.2));
    Open_loop_EHPS_v2020_B.x2d = rtb_Derivative1;
    Open_loop_EHPS_v2020_B.x3d = rtb_Derivative2;
    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* Scope: '<Root>/Observer' */
      if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
        StructLogVar *svar = (StructLogVar *)
          Open_loop_EHPS_v2020_DW.Observer_PWORK.LoggedData[0];
        LogVar *var = svar->signals.values;

        /* time */
        {
          double locTime = (((Open_loop_EHPS_v2020_M->Timing.clockTick1+
                              Open_loop_EHPS_v2020_M->Timing.clockTickH1*
                              4294967296.0)) * 0.0001)
            ;
          rt_UpdateLogVar((LogVar *)svar->time, &locTime, 0);
        }

        /* signals */
        {
          real_T up0[3];
          up0[0] = Open_loop_EHPS_v2020_B.xd;
          up0[1] = Open_loop_EHPS_v2020_B.Integrator;
          up0[2] = Open_loop_EHPS_v2020_B.Integrator_c;
          rt_UpdateLogVar((LogVar *)var, up0, 0);
          var = var->next;
        }

        {
          real_T up1[2];
          up1[0] = Open_loop_EHPS_v2020_B.Sum;
          up1[1] = Open_loop_EHPS_v2020_B.Sum1;
          rt_UpdateLogVar((LogVar *)var, up1, 0);
          var = var->next;
        }

        {
          real_T up2[2];
          up2[0] = Open_loop_EHPS_v2020_B.Gain;
          up2[1] = Open_loop_EHPS_v2020_B.u_b;
          rt_UpdateLogVar((LogVar *)var, up2, 0);
          var = var->next;
        }

        {
          real_T up3[1];
          up3[0] = 0.0;
          rt_UpdateLogVar((LogVar *)var, up3, 0);
        }
      }

      /* Delay: '<S3>/Delay27' */
      Open_loop_EHPS_v2020_B.Delay27 = Open_loop_EHPS_v2020_DW.Delay27_DSTATE;

      /* Delay: '<S3>/Delay28' */
      Open_loop_EHPS_v2020_B.Delay28 = Open_loop_EHPS_v2020_DW.Delay28_DSTATE;

      /* Delay: '<S3>/Delay29' */
      Open_loop_EHPS_v2020_B.Delay29 = Open_loop_EHPS_v2020_DW.Delay29_DSTATE;

      /* DiscreteIntegrator: '<S3>/Discrete-Time Integrator8' */
      rtb_DiscreteTimeIntegrator8 =
        Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator8_DSTATE;

      /* DiscreteIntegrator: '<S3>/Discrete-Time Integrator9' */
      rtb_DiscreteTimeIntegrator9 =
        Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator9_DSTATE;
    }

    /* MATLAB Function: '<S3>/SOED' incorporates:
     *  Constant: '<S3>/choice1'
     *  Constant: '<S3>/choice3'
     *  Constant: '<S3>/choice4'
     */
    Open_loop_EHPS_v2020_SOED(Open_loop_EHPS_v2020_P.choice1_Value,
      Open_loop_EHPS_v2020_P.choice3_Value, Open_loop_EHPS_v2020_B.Integrator_c,
      Open_loop_EHPS_v2020_B.Delay27, Open_loop_EHPS_v2020_B.Delay28,
      Open_loop_EHPS_v2020_B.Delay29, &Open_loop_EHPS_v2020_B.sf_SOED);

    /* MATLAB Function: '<S3>/valve-controlled' incorporates:
     *  Constant: '<S9>/Dp=D*eta'
     *  Constant: '<S9>/Kpump'
     *  Constant: '<S9>/L'
     *  Constant: '<S9>/beta'
     *  Constant: '<S9>/inertia J'
     */
    Open_loop_EHPS__valvecontrolled(Open_loop_EHPS_v2020_B.u,
      Open_loop_EHPS_v2020_B.u_o, Open_loop_EHPS_v2020_P.L_Value,
      Open_loop_EHPS_v2020_P.inertiaJ_Value, Open_loop_EHPS_v2020_B.u_e,
      Open_loop_EHPS_v2020_B.u_g, Open_loop_EHPS_v2020_P.DpDeta_Value,
      Open_loop_EHPS_v2020_P.beta_Value, Open_loop_EHPS_v2020_B.V01,
      Open_loop_EHPS_v2020_B.V02, Open_loop_EHPS_v2020_B.u2, rtb_u3,
      Open_loop_EHPS_v2020_B.u4, Open_loop_EHPS_v2020_P.Kpump_Value,
      Open_loop_EHPS_v2020_B.u6, rtb_u7, Open_loop_EHPS_v2020_B.u_b,
      Open_loop_EHPS_v2020_B.Integrator_c, rtb_Integrator1,
      Open_loop_EHPS_v2020_B.Integrator2, Open_loop_EHPS_v2020_B.Integrator3,
      &Open_loop_EHPS_v2020_B.sf_valvecontrolled);

    /* Integrator: '<S4>/Integrator2' */
    /* Limited  Integrator  */
    if (Open_loop_EHPS_v2020_X.Integrator2_CSTATE_i >= Open_loop_EHPS_v2020_P.Ps)
    {
      Open_loop_EHPS_v2020_X.Integrator2_CSTATE_i = Open_loop_EHPS_v2020_P.Ps;
    } else if (Open_loop_EHPS_v2020_X.Integrator2_CSTATE_i <=
               Open_loop_EHPS_v2020_P.Pt) {
      Open_loop_EHPS_v2020_X.Integrator2_CSTATE_i = Open_loop_EHPS_v2020_P.Pt;
    }

    /* Integrator: '<S4>/Integrator2' */
    Open_loop_EHPS_v2020_B.Integrator2_j =
      Open_loop_EHPS_v2020_X.Integrator2_CSTATE_i;

    /* Integrator: '<S4>/Integrator3' */
    /* Limited  Integrator  */
    if (Open_loop_EHPS_v2020_X.Integrator3_CSTATE_c >= Open_loop_EHPS_v2020_P.Ps)
    {
      Open_loop_EHPS_v2020_X.Integrator3_CSTATE_c = Open_loop_EHPS_v2020_P.Ps;
    } else if (Open_loop_EHPS_v2020_X.Integrator3_CSTATE_c <=
               Open_loop_EHPS_v2020_P.Pt) {
      Open_loop_EHPS_v2020_X.Integrator3_CSTATE_c = Open_loop_EHPS_v2020_P.Pt;
    }

    /* Integrator: '<S4>/Integrator3' */
    Open_loop_EHPS_v2020_B.Integrator3_i =
      Open_loop_EHPS_v2020_X.Integrator3_CSTATE_c;
    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* Delay: '<S4>/Delay27' */
      Open_loop_EHPS_v2020_B.Delay27_i =
        Open_loop_EHPS_v2020_DW.Delay27_DSTATE_c;

      /* Delay: '<S4>/Delay28' */
      Open_loop_EHPS_v2020_B.Delay28_a =
        Open_loop_EHPS_v2020_DW.Delay28_DSTATE_e;

      /* Delay: '<S4>/Delay29' */
      Open_loop_EHPS_v2020_B.Delay29_p =
        Open_loop_EHPS_v2020_DW.Delay29_DSTATE_a;

      /* DiscreteIntegrator: '<S4>/Discrete-Time Integrator8' */
      rtb_DiscreteTimeIntegrator8_e =
        Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator8_DSTAT_g;

      /* DiscreteIntegrator: '<S4>/Discrete-Time Integrator9' */
      rtb_DiscreteTimeIntegrator9_k =
        Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator9_DSTAT_d;
    }

    /* Integrator: '<S4>/Integrator1' */
    rtb_Integrator1_a = Open_loop_EHPS_v2020_X.Integrator1_CSTATE_a;

    /* MATLAB Function: '<S4>/SOED' incorporates:
     *  Constant: '<S4>/choice1'
     *  Constant: '<S4>/choice3'
     *  Constant: '<S4>/choice4'
     */
    Open_loop_EHPS_v2020_SOED(Open_loop_EHPS_v2020_P.choice1_Value_i,
      Open_loop_EHPS_v2020_P.choice3_Value_k, Open_loop_EHPS_v2020_B.Integrator,
      Open_loop_EHPS_v2020_B.Delay27_i, Open_loop_EHPS_v2020_B.Delay28_a,
      Open_loop_EHPS_v2020_B.Delay29_p, &Open_loop_EHPS_v2020_B.sf_SOED_k);

    /* MATLAB Function: '<S4>/valve-controlled' incorporates:
     *  Constant: '<S9>/Dp=D*eta'
     *  Constant: '<S9>/Kpump'
     *  Constant: '<S9>/L'
     *  Constant: '<S9>/beta'
     *  Constant: '<S9>/inertia J'
     */
    Open_loop_EHPS__valvecontrolled(Open_loop_EHPS_v2020_B.u,
      Open_loop_EHPS_v2020_B.u_o, Open_loop_EHPS_v2020_P.L_Value,
      Open_loop_EHPS_v2020_P.inertiaJ_Value, Open_loop_EHPS_v2020_B.u_e,
      Open_loop_EHPS_v2020_B.u_g, Open_loop_EHPS_v2020_P.DpDeta_Value,
      Open_loop_EHPS_v2020_P.beta_Value, Open_loop_EHPS_v2020_B.V01,
      Open_loop_EHPS_v2020_B.V02, Open_loop_EHPS_v2020_B.u2, rtb_u3,
      Open_loop_EHPS_v2020_B.u4, Open_loop_EHPS_v2020_P.Kpump_Value,
      Open_loop_EHPS_v2020_B.u6, rtb_u7, Open_loop_EHPS_v2020_B.Gain,
      Open_loop_EHPS_v2020_B.Integrator, rtb_Integrator1_a,
      Open_loop_EHPS_v2020_B.Integrator2_j, Open_loop_EHPS_v2020_B.Integrator3_i,
      &Open_loop_EHPS_v2020_B.sf_valvecontrolled_g);
    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* Gain: '<S42>/Integral Gain' */
      rtb_IntegralGain = Open_loop_EHPS_v2020_P.PIDController_I *
        Open_loop_EHPS_v2020_B.ePID;

      /* Sin: '<Root>/Sine Wave' */
      if (Open_loop_EHPS_v2020_DW.systemEnable_k != 0) {
        rtb_Derivative3 = Open_loop_EHPS_v2020_P.SineWave_Freq *
          (((Open_loop_EHPS_v2020_M->Timing.clockTick1+
             Open_loop_EHPS_v2020_M->Timing.clockTickH1* 4294967296.0)) * 0.0001);
        Open_loop_EHPS_v2020_DW.lastSin_h = sin(rtb_Derivative3);
        Open_loop_EHPS_v2020_DW.lastCos_l = cos(rtb_Derivative3);
        Open_loop_EHPS_v2020_DW.systemEnable_k = 0;
      }

      /* Sin: '<Root>/Sine Wave' */
      Open_loop_EHPS_v2020_B.u_l = ((Open_loop_EHPS_v2020_DW.lastSin_h *
        Open_loop_EHPS_v2020_P.SineWave_PCos + Open_loop_EHPS_v2020_DW.lastCos_l
        * Open_loop_EHPS_v2020_P.SineWave_PSin) *
        Open_loop_EHPS_v2020_P.SineWave_HCos +
        (Open_loop_EHPS_v2020_DW.lastCos_l *
         Open_loop_EHPS_v2020_P.SineWave_PCos -
         Open_loop_EHPS_v2020_DW.lastSin_h *
         Open_loop_EHPS_v2020_P.SineWave_PSin) *
        Open_loop_EHPS_v2020_P.SineWave_Hsin) *
        Open_loop_EHPS_v2020_P.SineWave_Amp +
        Open_loop_EHPS_v2020_P.SineWave_Bias;
    }

    /* Gain: '<S92>/Integral Gain' incorporates:
     *  Sum: '<S7>/Sum2'
     */
    Open_loop_EHPS_v2020_B.IntegralGain =
      Open_loop_EHPS_v2020_P.PIDController2DOF_I * Open_loop_EHPS_v2020_B.xd;

    /* Gain: '<S98>/Filter Coefficient' incorporates:
     *  Gain: '<S111>/Setpoint Weighting (Derivative)'
     *  Gain: '<S89>/Derivative Gain'
     *  Integrator: '<S90>/Filter'
     *  Sum: '<S90>/SumD'
     */
    Open_loop_EHPS_v2020_B.FilterCoefficient =
      (Open_loop_EHPS_v2020_P.PIDController2DOF_c * Open_loop_EHPS_v2020_B.xd *
       Open_loop_EHPS_v2020_P.PIDController2DOF_D -
       Open_loop_EHPS_v2020_X.Filter_CSTATE) *
      Open_loop_EHPS_v2020_P.PIDController2DOF_N;

    /* Integrator: '<S8>/Integrator' */
    /* Limited  Integrator  */
    if (Open_loop_EHPS_v2020_X.Integrator_CSTATE_f >=
        Open_loop_EHPS_v2020_P.Integrator_UpperSat_g) {
      Open_loop_EHPS_v2020_X.Integrator_CSTATE_f =
        Open_loop_EHPS_v2020_P.Integrator_UpperSat_g;
    } else if (Open_loop_EHPS_v2020_X.Integrator_CSTATE_f <=
               Open_loop_EHPS_v2020_P.Integrator_LowerSat_o) {
      Open_loop_EHPS_v2020_X.Integrator_CSTATE_f =
        Open_loop_EHPS_v2020_P.Integrator_LowerSat_o;
    }

    /* Integrator: '<S8>/Integrator' */
    rtb_Integrator_f = Open_loop_EHPS_v2020_X.Integrator_CSTATE_f;

    /* Gain: '<S8>/Gain' */
    Open_loop_EHPS_v2020_B.Gain_o = Open_loop_EHPS_v2020_P.Gain_Gain_c *
      rtb_Integrator_f;

    /* Integrator: '<S8>/Integrator1' */
    Open_loop_EHPS_v2020_B.Integrator1 =
      Open_loop_EHPS_v2020_X.Integrator1_CSTATE_n;

    /* Integrator: '<S8>/Integrator2' */
    /* Limited  Integrator  */
    if (Open_loop_EHPS_v2020_X.Integrator2_CSTATE_h >= Open_loop_EHPS_v2020_P.Ps)
    {
      Open_loop_EHPS_v2020_X.Integrator2_CSTATE_h = Open_loop_EHPS_v2020_P.Ps;
    } else if (Open_loop_EHPS_v2020_X.Integrator2_CSTATE_h <=
               Open_loop_EHPS_v2020_P.Pt) {
      Open_loop_EHPS_v2020_X.Integrator2_CSTATE_h = Open_loop_EHPS_v2020_P.Pt;
    }

    /* Integrator: '<S8>/Integrator2' */
    Open_loop_EHPS_v2020_B.Integrator2_i =
      Open_loop_EHPS_v2020_X.Integrator2_CSTATE_h;

    /* Integrator: '<S8>/Integrator3' */
    /* Limited  Integrator  */
    if (Open_loop_EHPS_v2020_X.Integrator3_CSTATE_l >= Open_loop_EHPS_v2020_P.Ps)
    {
      Open_loop_EHPS_v2020_X.Integrator3_CSTATE_l = Open_loop_EHPS_v2020_P.Ps;
    } else if (Open_loop_EHPS_v2020_X.Integrator3_CSTATE_l <=
               Open_loop_EHPS_v2020_P.Pt) {
      Open_loop_EHPS_v2020_X.Integrator3_CSTATE_l = Open_loop_EHPS_v2020_P.Pt;
    }

    /* Integrator: '<S8>/Integrator3' */
    Open_loop_EHPS_v2020_B.Integrator3_h =
      Open_loop_EHPS_v2020_X.Integrator3_CSTATE_l;
    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* Delay: '<S8>/Delay27' */
      Open_loop_EHPS_v2020_B.Delay27_n =
        Open_loop_EHPS_v2020_DW.Delay27_DSTATE_i;

      /* Delay: '<S8>/Delay28' */
      Open_loop_EHPS_v2020_B.Delay28_e =
        Open_loop_EHPS_v2020_DW.Delay28_DSTATE_k;

      /* Delay: '<S8>/Delay29' */
      Open_loop_EHPS_v2020_B.Delay29_m =
        Open_loop_EHPS_v2020_DW.Delay29_DSTATE_i;

      /* DiscreteIntegrator: '<S8>/Discrete-Time Integrator8' */
      rtb_DiscreteTimeIntegrator8_g =
        Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator8_DSTAT_h;

      /* DiscreteIntegrator: '<S8>/Discrete-Time Integrator9' */
      rtb_DiscreteTimeIntegrator9_o =
        Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator9_DSTA_dx;
    }

    /* MATLAB Function: '<S8>/SOED' incorporates:
     *  Constant: '<S8>/choice1'
     *  Constant: '<S8>/choice3'
     *  Constant: '<S8>/choice4'
     */
    Open_loop_EHPS_v2020_SOED(Open_loop_EHPS_v2020_P.choice1_Value_b,
      Open_loop_EHPS_v2020_P.choice3_Value_h, rtb_Integrator_f,
      Open_loop_EHPS_v2020_B.Delay27_n, Open_loop_EHPS_v2020_B.Delay28_e,
      Open_loop_EHPS_v2020_B.Delay29_m, &Open_loop_EHPS_v2020_B.sf_SOED_l);

    /* MATLAB Function: '<S8>/valve-controlled' incorporates:
     *  Constant: '<S9>/Dp=D*eta'
     *  Constant: '<S9>/beta'
     *  Constant: '<S9>/inertia J'
     *  SignalConversion generated from: '<S115>/ SFunction '
     */
    rtb_Derivative3 = Open_loop_EHPS_v2020_B.Integrator2_i -
      Open_loop_EHPS_v2020_B.Integrator3_h;
    rtb_Derivative3 = (rtb_Derivative3 * rtb_Derivative3 *
                       Open_loop_EHPS_v2020_B.u2 + rtb_u3 * rtb_Derivative3) +
      Open_loop_EHPS_v2020_B.u4;
    rtb_Derivative1 = Open_loop_EHPS_v2020_P.DpDeta_Value *
      Open_loop_EHPS_v2020_B.u_l;
    Open_loop_EHPS_v2020_B.dP1 = Open_loop_EHPS_v2020_P.beta_Value /
      (Open_loop_EHPS_v2020_B.u * rtb_Integrator_f + Open_loop_EHPS_v2020_B.V01)
      * ((rtb_Derivative1 - Open_loop_EHPS_v2020_B.u *
          Open_loop_EHPS_v2020_B.Integrator1) - rtb_Derivative3);
    Open_loop_EHPS_v2020_B.dP2 = Open_loop_EHPS_v2020_P.beta_Value /
      (Open_loop_EHPS_v2020_B.V02 - Open_loop_EHPS_v2020_B.u_o *
       rtb_Integrator_f) * ((Open_loop_EHPS_v2020_B.u_o *
      Open_loop_EHPS_v2020_B.Integrator1 + -rtb_Derivative1) + rtb_Derivative3);
    Open_loop_EHPS_v2020_B.dx1 = Open_loop_EHPS_v2020_B.Integrator1;
    Open_loop_EHPS_v2020_B.dx2 = ((tanh(10000.0 *
      Open_loop_EHPS_v2020_B.Integrator1) * Open_loop_EHPS_v2020_B.u_g +
      Open_loop_EHPS_v2020_B.u_e * Open_loop_EHPS_v2020_B.Integrator1) * -(1.0 /
      Open_loop_EHPS_v2020_P.inertiaJ_Value) + (Open_loop_EHPS_v2020_B.u *
      Open_loop_EHPS_v2020_B.Integrator2_i - Open_loop_EHPS_v2020_B.u_o *
      Open_loop_EHPS_v2020_B.Integrator3_h) * (1.0 /
      Open_loop_EHPS_v2020_P.inertiaJ_Value)) + -(1.0 /
      Open_loop_EHPS_v2020_P.inertiaJ_Value) * Open_loop_EHPS_v2020_B.u3;
  }

  if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
    /* Matfile logging */
    rt_UpdateTXYLogVars(Open_loop_EHPS_v2020_M->rtwLogInfo,
                        (Open_loop_EHPS_v2020_M->Timing.t));
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
    real_T HoldSine;
    real_T *lastU;
    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* Update for DiscreteIntegrator: '<S45>/Integrator' */
      Open_loop_EHPS_v2020_DW.Integrator_DSTATE +=
        Open_loop_EHPS_v2020_P.Integrator_gainval * rtb_IntegralGain;

      /* Update for DiscreteIntegrator: '<S40>/Filter' */
      Open_loop_EHPS_v2020_DW.Filter_DSTATE +=
        Open_loop_EHPS_v2020_P.Filter_gainval * rtb_FilterCoefficient;
    }

    /* Update for Derivative: '<Root>/Derivative1' */
    if (Open_loop_EHPS_v2020_DW.TimeStampA == (rtInf)) {
      Open_loop_EHPS_v2020_DW.TimeStampA = Open_loop_EHPS_v2020_M->Timing.t[0];
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeA;
    } else if (Open_loop_EHPS_v2020_DW.TimeStampB == (rtInf)) {
      Open_loop_EHPS_v2020_DW.TimeStampB = Open_loop_EHPS_v2020_M->Timing.t[0];
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeB;
    } else if (Open_loop_EHPS_v2020_DW.TimeStampA <
               Open_loop_EHPS_v2020_DW.TimeStampB) {
      Open_loop_EHPS_v2020_DW.TimeStampA = Open_loop_EHPS_v2020_M->Timing.t[0];
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeA;
    } else {
      Open_loop_EHPS_v2020_DW.TimeStampB = Open_loop_EHPS_v2020_M->Timing.t[0];
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeB;
    }

    *lastU = Open_loop_EHPS_v2020_B.xd;

    /* End of Update for Derivative: '<Root>/Derivative1' */
    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* Update for UnitDelay: '<Root>/Unit Delay2' */
      Open_loop_EHPS_v2020_DW.UnitDelay2_DSTATE = Open_loop_EHPS_v2020_B.x2d;
    }

    /* Update for Derivative: '<Root>/Derivative2' */
    if (Open_loop_EHPS_v2020_DW.TimeStampA_k == (rtInf)) {
      Open_loop_EHPS_v2020_DW.TimeStampA_k = Open_loop_EHPS_v2020_M->Timing.t[0];
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeA_b;
    } else if (Open_loop_EHPS_v2020_DW.TimeStampB_o == (rtInf)) {
      Open_loop_EHPS_v2020_DW.TimeStampB_o = Open_loop_EHPS_v2020_M->Timing.t[0];
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeB_h;
    } else if (Open_loop_EHPS_v2020_DW.TimeStampA_k <
               Open_loop_EHPS_v2020_DW.TimeStampB_o) {
      Open_loop_EHPS_v2020_DW.TimeStampA_k = Open_loop_EHPS_v2020_M->Timing.t[0];
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeA_b;
    } else {
      Open_loop_EHPS_v2020_DW.TimeStampB_o = Open_loop_EHPS_v2020_M->Timing.t[0];
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeB_h;
    }

    *lastU = Open_loop_EHPS_v2020_B.UnitDelay2;

    /* End of Update for Derivative: '<Root>/Derivative2' */
    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* Update for UnitDelay: '<Root>/Unit Delay1' */
      Open_loop_EHPS_v2020_DW.UnitDelay1_DSTATE = Open_loop_EHPS_v2020_B.x3d;
    }

    /* Update for Derivative: '<Root>/Derivative3' */
    if (Open_loop_EHPS_v2020_DW.TimeStampA_n == (rtInf)) {
      Open_loop_EHPS_v2020_DW.TimeStampA_n = Open_loop_EHPS_v2020_M->Timing.t[0];
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeA_n;
    } else if (Open_loop_EHPS_v2020_DW.TimeStampB_h == (rtInf)) {
      Open_loop_EHPS_v2020_DW.TimeStampB_h = Open_loop_EHPS_v2020_M->Timing.t[0];
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeB_c;
    } else if (Open_loop_EHPS_v2020_DW.TimeStampA_n <
               Open_loop_EHPS_v2020_DW.TimeStampB_h) {
      Open_loop_EHPS_v2020_DW.TimeStampA_n = Open_loop_EHPS_v2020_M->Timing.t[0];
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeA_n;
    } else {
      Open_loop_EHPS_v2020_DW.TimeStampB_h = Open_loop_EHPS_v2020_M->Timing.t[0];
      lastU = &Open_loop_EHPS_v2020_DW.LastUAtTimeB_c;
    }

    *lastU = Open_loop_EHPS_v2020_B.UnitDelay1;

    /* End of Update for Derivative: '<Root>/Derivative3' */
    if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
      /* Update for Sin: '<S9>/ref' */
      HoldSine = Open_loop_EHPS_v2020_DW.lastSin;
      Open_loop_EHPS_v2020_DW.lastSin = Open_loop_EHPS_v2020_DW.lastSin *
        Open_loop_EHPS_v2020_P.ref_HCos + Open_loop_EHPS_v2020_DW.lastCos *
        Open_loop_EHPS_v2020_P.ref_Hsin;
      Open_loop_EHPS_v2020_DW.lastCos = Open_loop_EHPS_v2020_DW.lastCos *
        Open_loop_EHPS_v2020_P.ref_HCos - HoldSine *
        Open_loop_EHPS_v2020_P.ref_Hsin;

      /* Update for Sin: '<S9>/ref1' */
      HoldSine = Open_loop_EHPS_v2020_DW.lastSin_j;
      Open_loop_EHPS_v2020_DW.lastSin_j = Open_loop_EHPS_v2020_DW.lastSin_j *
        Open_loop_EHPS_v2020_P.ref1_HCos + Open_loop_EHPS_v2020_DW.lastCos_m *
        Open_loop_EHPS_v2020_P.ref1_Hsin;
      Open_loop_EHPS_v2020_DW.lastCos_m = Open_loop_EHPS_v2020_DW.lastCos_m *
        Open_loop_EHPS_v2020_P.ref1_HCos - HoldSine *
        Open_loop_EHPS_v2020_P.ref1_Hsin;

      /* Update for Delay: '<S3>/Delay27' */
      Open_loop_EHPS_v2020_DW.Delay27_DSTATE = rtb_DiscreteTimeIntegrator9;

      /* Update for Delay: '<S3>/Delay28' */
      Open_loop_EHPS_v2020_DW.Delay28_DSTATE = rtb_DiscreteTimeIntegrator8;

      /* Update for Delay: '<S3>/Delay29' */
      Open_loop_EHPS_v2020_DW.Delay29_DSTATE = rtb_DiscreteTimeIntegrator8;

      /* Update for DiscreteIntegrator: '<S3>/Discrete-Time Integrator8' */
      Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator8_DSTATE +=
        Open_loop_EHPS_v2020_P.DiscreteTimeIntegrator8_gainval *
        Open_loop_EHPS_v2020_B.sf_SOED.dz2;

      /* Update for DiscreteIntegrator: '<S3>/Discrete-Time Integrator9' */
      Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator9_DSTATE +=
        Open_loop_EHPS_v2020_P.DiscreteTimeIntegrator9_gainval *
        Open_loop_EHPS_v2020_B.sf_SOED.dz1;

      /* Update for Delay: '<S4>/Delay27' */
      Open_loop_EHPS_v2020_DW.Delay27_DSTATE_c = rtb_DiscreteTimeIntegrator9_k;

      /* Update for Delay: '<S4>/Delay28' */
      Open_loop_EHPS_v2020_DW.Delay28_DSTATE_e = rtb_DiscreteTimeIntegrator8_e;

      /* Update for Delay: '<S4>/Delay29' */
      Open_loop_EHPS_v2020_DW.Delay29_DSTATE_a = rtb_DiscreteTimeIntegrator8_e;

      /* Update for DiscreteIntegrator: '<S4>/Discrete-Time Integrator8' */
      Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator8_DSTAT_g +=
        Open_loop_EHPS_v2020_P.DiscreteTimeIntegrator8_gainv_b *
        Open_loop_EHPS_v2020_B.sf_SOED_k.dz2;

      /* Update for DiscreteIntegrator: '<S4>/Discrete-Time Integrator9' */
      Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator9_DSTAT_d +=
        Open_loop_EHPS_v2020_P.DiscreteTimeIntegrator9_gainv_p *
        Open_loop_EHPS_v2020_B.sf_SOED_k.dz1;

      /* Update for Sin: '<Root>/Sine Wave' */
      HoldSine = Open_loop_EHPS_v2020_DW.lastSin_h;
      Open_loop_EHPS_v2020_DW.lastSin_h = Open_loop_EHPS_v2020_DW.lastSin_h *
        Open_loop_EHPS_v2020_P.SineWave_HCos + Open_loop_EHPS_v2020_DW.lastCos_l
        * Open_loop_EHPS_v2020_P.SineWave_Hsin;
      Open_loop_EHPS_v2020_DW.lastCos_l = Open_loop_EHPS_v2020_DW.lastCos_l *
        Open_loop_EHPS_v2020_P.SineWave_HCos - HoldSine *
        Open_loop_EHPS_v2020_P.SineWave_Hsin;

      /* Update for Delay: '<S8>/Delay27' */
      Open_loop_EHPS_v2020_DW.Delay27_DSTATE_i = rtb_DiscreteTimeIntegrator9_o;

      /* Update for Delay: '<S8>/Delay28' */
      Open_loop_EHPS_v2020_DW.Delay28_DSTATE_k = rtb_DiscreteTimeIntegrator8_g;

      /* Update for Delay: '<S8>/Delay29' */
      Open_loop_EHPS_v2020_DW.Delay29_DSTATE_i = rtb_DiscreteTimeIntegrator8_g;

      /* Update for DiscreteIntegrator: '<S8>/Discrete-Time Integrator8' */
      Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator8_DSTAT_h +=
        Open_loop_EHPS_v2020_P.DiscreteTimeIntegrator8_gainv_c *
        Open_loop_EHPS_v2020_B.sf_SOED_l.dz2;

      /* Update for DiscreteIntegrator: '<S8>/Discrete-Time Integrator9' */
      Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator9_DSTA_dx +=
        Open_loop_EHPS_v2020_P.DiscreteTimeIntegrator9_gainv_l *
        Open_loop_EHPS_v2020_B.sf_SOED_l.dz1;
    }
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(Open_loop_EHPS_v2020_M)) {
    /* signal main to stop simulation */
    {                                  /* Sample time: [0.0s, 0.0s] */
      if ((rtmGetTFinal(Open_loop_EHPS_v2020_M)!=-1) &&
          !((rtmGetTFinal(Open_loop_EHPS_v2020_M)-
             (((Open_loop_EHPS_v2020_M->Timing.clockTick1+
                Open_loop_EHPS_v2020_M->Timing.clockTickH1* 4294967296.0)) *
              0.0001)) > (((Open_loop_EHPS_v2020_M->Timing.clockTick1+
                            Open_loop_EHPS_v2020_M->Timing.clockTickH1*
                            4294967296.0)) * 0.0001) * (DBL_EPSILON))) {
        rtmSetErrorStatus(Open_loop_EHPS_v2020_M, "Simulation finished");
      }
    }

    rt_ertODEUpdateContinuousStates(&Open_loop_EHPS_v2020_M->solverInfo);

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     * Timer of this task consists of two 32 bit unsigned integers.
     * The two integers represent the low bits Timing.clockTick0 and the high bits
     * Timing.clockTickH0. When the low bit overflows to 0, the high bits increment.
     */
    if (!(++Open_loop_EHPS_v2020_M->Timing.clockTick0)) {
      ++Open_loop_EHPS_v2020_M->Timing.clockTickH0;
    }

    Open_loop_EHPS_v2020_M->Timing.t[0] = rtsiGetSolverStopTime
      (&Open_loop_EHPS_v2020_M->solverInfo);

    {
      /* Update absolute timer for sample time: [0.0001s, 0.0s] */
      /* The "clockTick1" counts the number of times the code of this task has
       * been executed. The resolution of this integer timer is 0.0001, which is the step size
       * of the task. Size of "clockTick1" ensures timer will not overflow during the
       * application lifespan selected.
       * Timer of this task consists of two 32 bit unsigned integers.
       * The two integers represent the low bits Timing.clockTick1 and the high bits
       * Timing.clockTickH1. When the low bit overflows to 0, the high bits increment.
       */
      Open_loop_EHPS_v2020_M->Timing.clockTick1++;
      if (!Open_loop_EHPS_v2020_M->Timing.clockTick1) {
        Open_loop_EHPS_v2020_M->Timing.clockTickH1++;
      }
    }
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void Open_loop_EHPS_v2020_derivatives(void)
{
  XDot_Open_loop_EHPS_v2020_T *_rtXdot;
  boolean_T lsat;
  boolean_T usat;
  _rtXdot = ((XDot_Open_loop_EHPS_v2020_T *) Open_loop_EHPS_v2020_M->derivs);

  /* Derivatives for Integrator: '<S4>/Integrator' */
  lsat = (Open_loop_EHPS_v2020_X.Integrator_CSTATE <=
          Open_loop_EHPS_v2020_P.Integrator_LowerSat);
  usat = (Open_loop_EHPS_v2020_X.Integrator_CSTATE >=
          Open_loop_EHPS_v2020_P.Integrator_UpperSat);
  if (((!lsat) && (!usat)) || (lsat &&
       (Open_loop_EHPS_v2020_B.sf_valvecontrolled_g.dx1 > 0.0)) || (usat &&
       (Open_loop_EHPS_v2020_B.sf_valvecontrolled_g.dx1 < 0.0))) {
    _rtXdot->Integrator_CSTATE = Open_loop_EHPS_v2020_B.sf_valvecontrolled_g.dx1;
  } else {
    /* in saturation */
    _rtXdot->Integrator_CSTATE = 0.0;
  }

  /* End of Derivatives for Integrator: '<S4>/Integrator' */

  /* Derivatives for Integrator: '<S3>/Integrator' */
  _rtXdot->Integrator_CSTATE_a = Open_loop_EHPS_v2020_B.sf_valvecontrolled.dx1;

  /* Derivatives for Integrator: '<S3>/Integrator1' */
  _rtXdot->Integrator1_CSTATE = Open_loop_EHPS_v2020_B.sf_valvecontrolled.dx2;

  /* Derivatives for Integrator: '<S3>/Integrator2' */
  lsat = (Open_loop_EHPS_v2020_X.Integrator2_CSTATE <= Open_loop_EHPS_v2020_P.Pt);
  usat = (Open_loop_EHPS_v2020_X.Integrator2_CSTATE >= Open_loop_EHPS_v2020_P.Ps);
  if (((!lsat) && (!usat)) || (lsat &&
       (Open_loop_EHPS_v2020_B.sf_valvecontrolled.dP1 > 0.0)) || (usat &&
       (Open_loop_EHPS_v2020_B.sf_valvecontrolled.dP1 < 0.0))) {
    _rtXdot->Integrator2_CSTATE = Open_loop_EHPS_v2020_B.sf_valvecontrolled.dP1;
  } else {
    /* in saturation */
    _rtXdot->Integrator2_CSTATE = 0.0;
  }

  /* End of Derivatives for Integrator: '<S3>/Integrator2' */

  /* Derivatives for Integrator: '<S3>/Integrator3' */
  lsat = (Open_loop_EHPS_v2020_X.Integrator3_CSTATE <= Open_loop_EHPS_v2020_P.Pt);
  usat = (Open_loop_EHPS_v2020_X.Integrator3_CSTATE >= Open_loop_EHPS_v2020_P.Ps);
  if (((!lsat) && (!usat)) || (lsat &&
       (Open_loop_EHPS_v2020_B.sf_valvecontrolled.dP2 > 0.0)) || (usat &&
       (Open_loop_EHPS_v2020_B.sf_valvecontrolled.dP2 < 0.0))) {
    _rtXdot->Integrator3_CSTATE = Open_loop_EHPS_v2020_B.sf_valvecontrolled.dP2;
  } else {
    /* in saturation */
    _rtXdot->Integrator3_CSTATE = 0.0;
  }

  /* End of Derivatives for Integrator: '<S3>/Integrator3' */

  /* Derivatives for Integrator: '<S4>/Integrator2' */
  lsat = (Open_loop_EHPS_v2020_X.Integrator2_CSTATE_i <=
          Open_loop_EHPS_v2020_P.Pt);
  usat = (Open_loop_EHPS_v2020_X.Integrator2_CSTATE_i >=
          Open_loop_EHPS_v2020_P.Ps);
  if (((!lsat) && (!usat)) || (lsat &&
       (Open_loop_EHPS_v2020_B.sf_valvecontrolled_g.dP1 > 0.0)) || (usat &&
       (Open_loop_EHPS_v2020_B.sf_valvecontrolled_g.dP1 < 0.0))) {
    _rtXdot->Integrator2_CSTATE_i =
      Open_loop_EHPS_v2020_B.sf_valvecontrolled_g.dP1;
  } else {
    /* in saturation */
    _rtXdot->Integrator2_CSTATE_i = 0.0;
  }

  /* End of Derivatives for Integrator: '<S4>/Integrator2' */

  /* Derivatives for Integrator: '<S4>/Integrator3' */
  lsat = (Open_loop_EHPS_v2020_X.Integrator3_CSTATE_c <=
          Open_loop_EHPS_v2020_P.Pt);
  usat = (Open_loop_EHPS_v2020_X.Integrator3_CSTATE_c >=
          Open_loop_EHPS_v2020_P.Ps);
  if (((!lsat) && (!usat)) || (lsat &&
       (Open_loop_EHPS_v2020_B.sf_valvecontrolled_g.dP2 > 0.0)) || (usat &&
       (Open_loop_EHPS_v2020_B.sf_valvecontrolled_g.dP2 < 0.0))) {
    _rtXdot->Integrator3_CSTATE_c =
      Open_loop_EHPS_v2020_B.sf_valvecontrolled_g.dP2;
  } else {
    /* in saturation */
    _rtXdot->Integrator3_CSTATE_c = 0.0;
  }

  /* End of Derivatives for Integrator: '<S4>/Integrator3' */

  /* Derivatives for Integrator: '<S4>/Integrator1' */
  _rtXdot->Integrator1_CSTATE_a =
    Open_loop_EHPS_v2020_B.sf_valvecontrolled_g.dx2;

  /* Derivatives for Integrator: '<S90>/Filter' */
  _rtXdot->Filter_CSTATE = Open_loop_EHPS_v2020_B.FilterCoefficient;

  /* Derivatives for Integrator: '<S95>/Integrator' */
  _rtXdot->Integrator_CSTATE_h = Open_loop_EHPS_v2020_B.IntegralGain;

  /* Derivatives for Integrator: '<S8>/Integrator' */
  lsat = (Open_loop_EHPS_v2020_X.Integrator_CSTATE_f <=
          Open_loop_EHPS_v2020_P.Integrator_LowerSat_o);
  usat = (Open_loop_EHPS_v2020_X.Integrator_CSTATE_f >=
          Open_loop_EHPS_v2020_P.Integrator_UpperSat_g);
  if (((!lsat) && (!usat)) || (lsat && (Open_loop_EHPS_v2020_B.dx1 > 0.0)) ||
      (usat && (Open_loop_EHPS_v2020_B.dx1 < 0.0))) {
    _rtXdot->Integrator_CSTATE_f = Open_loop_EHPS_v2020_B.dx1;
  } else {
    /* in saturation */
    _rtXdot->Integrator_CSTATE_f = 0.0;
  }

  /* End of Derivatives for Integrator: '<S8>/Integrator' */

  /* Derivatives for Integrator: '<S8>/Integrator1' */
  _rtXdot->Integrator1_CSTATE_n = Open_loop_EHPS_v2020_B.dx2;

  /* Derivatives for Integrator: '<S8>/Integrator2' */
  lsat = (Open_loop_EHPS_v2020_X.Integrator2_CSTATE_h <=
          Open_loop_EHPS_v2020_P.Pt);
  usat = (Open_loop_EHPS_v2020_X.Integrator2_CSTATE_h >=
          Open_loop_EHPS_v2020_P.Ps);
  if (((!lsat) && (!usat)) || (lsat && (Open_loop_EHPS_v2020_B.dP1 > 0.0)) ||
      (usat && (Open_loop_EHPS_v2020_B.dP1 < 0.0))) {
    _rtXdot->Integrator2_CSTATE_h = Open_loop_EHPS_v2020_B.dP1;
  } else {
    /* in saturation */
    _rtXdot->Integrator2_CSTATE_h = 0.0;
  }

  /* End of Derivatives for Integrator: '<S8>/Integrator2' */

  /* Derivatives for Integrator: '<S8>/Integrator3' */
  lsat = (Open_loop_EHPS_v2020_X.Integrator3_CSTATE_l <=
          Open_loop_EHPS_v2020_P.Pt);
  usat = (Open_loop_EHPS_v2020_X.Integrator3_CSTATE_l >=
          Open_loop_EHPS_v2020_P.Ps);
  if (((!lsat) && (!usat)) || (lsat && (Open_loop_EHPS_v2020_B.dP2 > 0.0)) ||
      (usat && (Open_loop_EHPS_v2020_B.dP2 < 0.0))) {
    _rtXdot->Integrator3_CSTATE_l = Open_loop_EHPS_v2020_B.dP2;
  } else {
    /* in saturation */
    _rtXdot->Integrator3_CSTATE_l = 0.0;
  }

  /* End of Derivatives for Integrator: '<S8>/Integrator3' */
}

/* Model initialize function */
void Open_loop_EHPS_v2020_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* initialize real-time model */
  (void) memset((void *)Open_loop_EHPS_v2020_M, 0,
                sizeof(RT_MODEL_Open_loop_EHPS_v2020_T));

  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&Open_loop_EHPS_v2020_M->solverInfo,
                          &Open_loop_EHPS_v2020_M->Timing.simTimeStep);
    rtsiSetTPtr(&Open_loop_EHPS_v2020_M->solverInfo, &rtmGetTPtr
                (Open_loop_EHPS_v2020_M));
    rtsiSetStepSizePtr(&Open_loop_EHPS_v2020_M->solverInfo,
                       &Open_loop_EHPS_v2020_M->Timing.stepSize0);
    rtsiSetdXPtr(&Open_loop_EHPS_v2020_M->solverInfo,
                 &Open_loop_EHPS_v2020_M->derivs);
    rtsiSetContStatesPtr(&Open_loop_EHPS_v2020_M->solverInfo, (real_T **)
                         &Open_loop_EHPS_v2020_M->contStates);
    rtsiSetNumContStatesPtr(&Open_loop_EHPS_v2020_M->solverInfo,
      &Open_loop_EHPS_v2020_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&Open_loop_EHPS_v2020_M->solverInfo,
      &Open_loop_EHPS_v2020_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&Open_loop_EHPS_v2020_M->solverInfo,
      &Open_loop_EHPS_v2020_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&Open_loop_EHPS_v2020_M->solverInfo,
      &Open_loop_EHPS_v2020_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&Open_loop_EHPS_v2020_M->solverInfo, (boolean_T**)
      &Open_loop_EHPS_v2020_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&Open_loop_EHPS_v2020_M->solverInfo,
                          (&rtmGetErrorStatus(Open_loop_EHPS_v2020_M)));
    rtsiSetRTModelPtr(&Open_loop_EHPS_v2020_M->solverInfo,
                      Open_loop_EHPS_v2020_M);
  }

  rtsiSetSimTimeStep(&Open_loop_EHPS_v2020_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&Open_loop_EHPS_v2020_M->solverInfo,
    false);
  Open_loop_EHPS_v2020_M->intgData.y = Open_loop_EHPS_v2020_M->odeY;
  Open_loop_EHPS_v2020_M->intgData.f[0] = Open_loop_EHPS_v2020_M->odeF[0];
  Open_loop_EHPS_v2020_M->intgData.f[1] = Open_loop_EHPS_v2020_M->odeF[1];
  Open_loop_EHPS_v2020_M->intgData.f[2] = Open_loop_EHPS_v2020_M->odeF[2];
  Open_loop_EHPS_v2020_M->intgData.f[3] = Open_loop_EHPS_v2020_M->odeF[3];
  Open_loop_EHPS_v2020_M->contStates = ((X_Open_loop_EHPS_v2020_T *)
    &Open_loop_EHPS_v2020_X);
  Open_loop_EHPS_v2020_M->contStateDisabled = ((XDis_Open_loop_EHPS_v2020_T *)
    &Open_loop_EHPS_v2020_XDis);
  Open_loop_EHPS_v2020_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&Open_loop_EHPS_v2020_M->solverInfo, (void *)
                    &Open_loop_EHPS_v2020_M->intgData);
  rtsiSetSolverName(&Open_loop_EHPS_v2020_M->solverInfo,"ode4");
  rtmSetTPtr(Open_loop_EHPS_v2020_M, &Open_loop_EHPS_v2020_M->Timing.tArray[0]);
  rtmSetTFinal(Open_loop_EHPS_v2020_M, 20.0);
  Open_loop_EHPS_v2020_M->Timing.stepSize0 = 0.0001;

  /* Setup for data logging */
  {
    static RTWLogInfo rt_DataLoggingInfo;
    rt_DataLoggingInfo.loggingInterval = (NULL);
    Open_loop_EHPS_v2020_M->rtwLogInfo = &rt_DataLoggingInfo;
  }

  /* Setup for data logging */
  {
    rtliSetLogXSignalInfo(Open_loop_EHPS_v2020_M->rtwLogInfo, (NULL));
    rtliSetLogXSignalPtrs(Open_loop_EHPS_v2020_M->rtwLogInfo, (NULL));
    rtliSetLogT(Open_loop_EHPS_v2020_M->rtwLogInfo, "tout");
    rtliSetLogX(Open_loop_EHPS_v2020_M->rtwLogInfo, "");
    rtliSetLogXFinal(Open_loop_EHPS_v2020_M->rtwLogInfo, "");
    rtliSetLogVarNameModifier(Open_loop_EHPS_v2020_M->rtwLogInfo, "rt_");
    rtliSetLogFormat(Open_loop_EHPS_v2020_M->rtwLogInfo, 4);
    rtliSetLogMaxRows(Open_loop_EHPS_v2020_M->rtwLogInfo, 0);
    rtliSetLogDecimation(Open_loop_EHPS_v2020_M->rtwLogInfo, 1);
    rtliSetLogY(Open_loop_EHPS_v2020_M->rtwLogInfo, "");
    rtliSetLogYSignalInfo(Open_loop_EHPS_v2020_M->rtwLogInfo, (NULL));
    rtliSetLogYSignalPtrs(Open_loop_EHPS_v2020_M->rtwLogInfo, (NULL));
  }

  /* block I/O */
  (void) memset(((void *) &Open_loop_EHPS_v2020_B), 0,
                sizeof(B_Open_loop_EHPS_v2020_T));

  /* states (continuous) */
  {
    (void) memset((void *)&Open_loop_EHPS_v2020_X, 0,
                  sizeof(X_Open_loop_EHPS_v2020_T));
  }

  /* disabled states */
  {
    (void) memset((void *)&Open_loop_EHPS_v2020_XDis, 0,
                  sizeof(XDis_Open_loop_EHPS_v2020_T));
  }

  /* states (dwork) */
  (void) memset((void *)&Open_loop_EHPS_v2020_DW, 0,
                sizeof(DW_Open_loop_EHPS_v2020_T));

  /* Matfile logging */
  rt_StartDataLoggingWithStartTime(Open_loop_EHPS_v2020_M->rtwLogInfo, 0.0,
    rtmGetTFinal(Open_loop_EHPS_v2020_M),
    Open_loop_EHPS_v2020_M->Timing.stepSize0, (&rtmGetErrorStatus
    (Open_loop_EHPS_v2020_M)));

  /* SetupRuntimeResources for Scope: '<Root>/Observer' */
  {
    RTWLogSignalInfo rt_ScopeSignalInfo;
    static int_T rt_ScopeSignalWidths[] = { 3, 2, 2, 1 };

    static int_T rt_ScopeSignalNumDimensions[] = { 1, 1, 1, 1 };

    static int_T rt_ScopeSignalDimensions[] = { 3, 2, 2, 1 };

    static void *rt_ScopeCurrSigDims[] = { (NULL), (NULL), (NULL), (NULL) };

    static int_T rt_ScopeCurrSigDimsSize[] = { 4, 4, 4, 4 };

    static const char_T *rt_ScopeSignalLabels[] = { "",
      "",
      "",
      "" };

    static char_T rt_ScopeSignalTitles[] = "";
    static int_T rt_ScopeSignalTitleLengths[] = { 0, 0, 0, 0 };

    static boolean_T rt_ScopeSignalIsVarDims[] = { 0, 0, 0, 0 };

    static int_T rt_ScopeSignalPlotStyles[] = { 0, 0, 0, 0, 0, 0, 0, 1 };

    BuiltInDTypeId dTypes[4] = { SS_DOUBLE, SS_DOUBLE, SS_DOUBLE, SS_DOUBLE };

    static char_T rt_ScopeBlockName[] = "Open_loop_EHPS_v2020/Observer";
    static int_T rt_ScopeFrameData[] = { 0, 0, 0, 0 };

    static RTWPreprocessingFcnPtr rt_ScopeSignalLoggingPreprocessingFcnPtrs[] =
      {
      (NULL), (NULL), (NULL), (NULL)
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
    Open_loop_EHPS_v2020_DW.Observer_PWORK.LoggedData[0] = rt_CreateStructLogVar
      (
       Open_loop_EHPS_v2020_M->rtwLogInfo,
       0.0,
       rtmGetTFinal(Open_loop_EHPS_v2020_M),
       Open_loop_EHPS_v2020_M->Timing.stepSize0,
       (&rtmGetErrorStatus(Open_loop_EHPS_v2020_M)),
       "ScopeData1",
       1,
       0,
       1,
       0.0001,
       &rt_ScopeSignalInfo,
       rt_ScopeBlockName);
    if (Open_loop_EHPS_v2020_DW.Observer_PWORK.LoggedData[0] == (NULL))
      return;
  }

  /* InitializeConditions for Integrator: '<S4>/Integrator' */
  Open_loop_EHPS_v2020_X.Integrator_CSTATE =
    Open_loop_EHPS_v2020_P.Integrator_IC;

  /* InitializeConditions for Integrator: '<S3>/Integrator' */
  Open_loop_EHPS_v2020_X.Integrator_CSTATE_a =
    Open_loop_EHPS_v2020_P.Integrator_IC_k;

  /* InitializeConditions for DiscreteIntegrator: '<S45>/Integrator' */
  Open_loop_EHPS_v2020_DW.Integrator_DSTATE =
    Open_loop_EHPS_v2020_P.PIDController_InitialConditio_j;

  /* InitializeConditions for DiscreteIntegrator: '<S40>/Filter' */
  Open_loop_EHPS_v2020_DW.Filter_DSTATE =
    Open_loop_EHPS_v2020_P.PIDController_InitialConditionF;

  /* InitializeConditions for Integrator: '<S3>/Integrator1' */
  Open_loop_EHPS_v2020_X.Integrator1_CSTATE =
    Open_loop_EHPS_v2020_P.Integrator1_IC;

  /* InitializeConditions for Derivative: '<Root>/Derivative1' */
  Open_loop_EHPS_v2020_DW.TimeStampA = (rtInf);
  Open_loop_EHPS_v2020_DW.TimeStampB = (rtInf);

  /* InitializeConditions for UnitDelay: '<Root>/Unit Delay2' */
  Open_loop_EHPS_v2020_DW.UnitDelay2_DSTATE =
    Open_loop_EHPS_v2020_P.UnitDelay2_InitialCondition;

  /* InitializeConditions for Derivative: '<Root>/Derivative2' */
  Open_loop_EHPS_v2020_DW.TimeStampA_k = (rtInf);
  Open_loop_EHPS_v2020_DW.TimeStampB_o = (rtInf);

  /* InitializeConditions for UnitDelay: '<Root>/Unit Delay1' */
  Open_loop_EHPS_v2020_DW.UnitDelay1_DSTATE =
    Open_loop_EHPS_v2020_P.UnitDelay1_InitialCondition;

  /* InitializeConditions for Derivative: '<Root>/Derivative3' */
  Open_loop_EHPS_v2020_DW.TimeStampA_n = (rtInf);
  Open_loop_EHPS_v2020_DW.TimeStampB_h = (rtInf);

  /* InitializeConditions for Integrator: '<S3>/Integrator2' */
  Open_loop_EHPS_v2020_X.Integrator2_CSTATE = Open_loop_EHPS_v2020_P.Pt;

  /* InitializeConditions for Integrator: '<S3>/Integrator3' */
  Open_loop_EHPS_v2020_X.Integrator3_CSTATE = Open_loop_EHPS_v2020_P.Pt;

  /* InitializeConditions for Delay: '<S3>/Delay27' */
  Open_loop_EHPS_v2020_DW.Delay27_DSTATE =
    Open_loop_EHPS_v2020_P.Delay27_InitialCondition;

  /* InitializeConditions for Delay: '<S3>/Delay28' */
  Open_loop_EHPS_v2020_DW.Delay28_DSTATE =
    Open_loop_EHPS_v2020_P.Delay28_InitialCondition;

  /* InitializeConditions for Delay: '<S3>/Delay29' */
  Open_loop_EHPS_v2020_DW.Delay29_DSTATE =
    Open_loop_EHPS_v2020_P.Delay29_InitialCondition;

  /* InitializeConditions for DiscreteIntegrator: '<S3>/Discrete-Time Integrator8' */
  Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator8_DSTATE =
    Open_loop_EHPS_v2020_P.DiscreteTimeIntegrator8_IC;

  /* InitializeConditions for DiscreteIntegrator: '<S3>/Discrete-Time Integrator9' */
  Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator9_DSTATE =
    Open_loop_EHPS_v2020_P.DiscreteTimeIntegrator9_IC;

  /* InitializeConditions for Integrator: '<S4>/Integrator2' */
  Open_loop_EHPS_v2020_X.Integrator2_CSTATE_i = Open_loop_EHPS_v2020_P.Pt;

  /* InitializeConditions for Integrator: '<S4>/Integrator3' */
  Open_loop_EHPS_v2020_X.Integrator3_CSTATE_c = Open_loop_EHPS_v2020_P.Pt;

  /* InitializeConditions for Delay: '<S4>/Delay27' */
  Open_loop_EHPS_v2020_DW.Delay27_DSTATE_c =
    Open_loop_EHPS_v2020_P.Delay27_InitialCondition_g;

  /* InitializeConditions for Delay: '<S4>/Delay28' */
  Open_loop_EHPS_v2020_DW.Delay28_DSTATE_e =
    Open_loop_EHPS_v2020_P.Delay28_InitialCondition_m;

  /* InitializeConditions for Delay: '<S4>/Delay29' */
  Open_loop_EHPS_v2020_DW.Delay29_DSTATE_a =
    Open_loop_EHPS_v2020_P.Delay29_InitialCondition_l;

  /* InitializeConditions for DiscreteIntegrator: '<S4>/Discrete-Time Integrator8' */
  Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator8_DSTAT_g =
    Open_loop_EHPS_v2020_P.DiscreteTimeIntegrator8_IC_l;

  /* InitializeConditions for DiscreteIntegrator: '<S4>/Discrete-Time Integrator9' */
  Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator9_DSTAT_d =
    Open_loop_EHPS_v2020_P.DiscreteTimeIntegrator9_IC_e;

  /* InitializeConditions for Integrator: '<S4>/Integrator1' */
  Open_loop_EHPS_v2020_X.Integrator1_CSTATE_a =
    Open_loop_EHPS_v2020_P.Integrator1_IC_g;

  /* InitializeConditions for Integrator: '<S90>/Filter' */
  Open_loop_EHPS_v2020_X.Filter_CSTATE =
    Open_loop_EHPS_v2020_P.PIDController2DOF_InitialCondit;

  /* InitializeConditions for Integrator: '<S95>/Integrator' */
  Open_loop_EHPS_v2020_X.Integrator_CSTATE_h =
    Open_loop_EHPS_v2020_P.PIDController2DOF_InitialCond_d;

  /* InitializeConditions for Integrator: '<S8>/Integrator' */
  Open_loop_EHPS_v2020_X.Integrator_CSTATE_f =
    Open_loop_EHPS_v2020_P.Integrator_IC_i;

  /* InitializeConditions for Integrator: '<S8>/Integrator1' */
  Open_loop_EHPS_v2020_X.Integrator1_CSTATE_n =
    Open_loop_EHPS_v2020_P.Integrator1_IC_k;

  /* InitializeConditions for Integrator: '<S8>/Integrator2' */
  Open_loop_EHPS_v2020_X.Integrator2_CSTATE_h = Open_loop_EHPS_v2020_P.Pt;

  /* InitializeConditions for Integrator: '<S8>/Integrator3' */
  Open_loop_EHPS_v2020_X.Integrator3_CSTATE_l = Open_loop_EHPS_v2020_P.Pt;

  /* InitializeConditions for Delay: '<S8>/Delay27' */
  Open_loop_EHPS_v2020_DW.Delay27_DSTATE_i =
    Open_loop_EHPS_v2020_P.Delay27_InitialCondition_m;

  /* InitializeConditions for Delay: '<S8>/Delay28' */
  Open_loop_EHPS_v2020_DW.Delay28_DSTATE_k =
    Open_loop_EHPS_v2020_P.Delay28_InitialCondition_k;

  /* InitializeConditions for Delay: '<S8>/Delay29' */
  Open_loop_EHPS_v2020_DW.Delay29_DSTATE_i =
    Open_loop_EHPS_v2020_P.Delay29_InitialCondition_f;

  /* InitializeConditions for DiscreteIntegrator: '<S8>/Discrete-Time Integrator8' */
  Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator8_DSTAT_h =
    Open_loop_EHPS_v2020_P.DiscreteTimeIntegrator8_IC_e;

  /* InitializeConditions for DiscreteIntegrator: '<S8>/Discrete-Time Integrator9' */
  Open_loop_EHPS_v2020_DW.DiscreteTimeIntegrator9_DSTA_dx =
    Open_loop_EHPS_v2020_P.DiscreteTimeIntegrator9_IC_n;

  /* Enable for Sin: '<S9>/ref' */
  Open_loop_EHPS_v2020_DW.systemEnable = 1;

  /* Enable for Sin: '<S9>/ref1' */
  Open_loop_EHPS_v2020_DW.systemEnable_b = 1;

  /* Enable for Sin: '<Root>/Sine Wave' */
  Open_loop_EHPS_v2020_DW.systemEnable_k = 1;
}

/* Model terminate function */
void Open_loop_EHPS_v2020_terminate(void)
{
  /* (no terminate code required) */
}
