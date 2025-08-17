/*
 * simulation.c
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
#include "rtwtypes.h"
#include <math.h>
#include "simulation_private.h"
#include <string.h>
#include "rt_nonfinite.h"
#include "rt_defines.h"

const real_T simulation_RGND = 0.0;    /* real_T ground */

/* Block signals (default storage) */
B_simulation_T simulation_B;

/* Continuous states */
X_simulation_T simulation_X;

/* Disabled State Vector */
XDis_simulation_T simulation_XDis;

/* Block states (default storage) */
DW_simulation_T simulation_DW;

/* Real-time model */
static RT_MODEL_simulation_T simulation_M_;
RT_MODEL_simulation_T *const simulation_M = &simulation_M_;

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
  simulation_derivatives();

  /* f(:,2) = feval(odefile, t + hA(1), y + f*hB(:,1), args(:)(*)); */
  hB[0] = h * rt_ODE3_B[0][0];
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[0]);
  rtsiSetdX(si, f1);
  simulation_step();
  simulation_derivatives();

  /* f(:,3) = feval(odefile, t + hA(2), y + f*hB(:,2), args(:)(*)); */
  for (i = 0; i <= 1; i++) {
    hB[i] = h * rt_ODE3_B[1][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[1]);
  rtsiSetdX(si, f2);
  simulation_step();
  simulation_derivatives();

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

real_T rt_atan2d_snf(real_T u0, real_T u1)
{
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else if (rtIsInf(u0) && rtIsInf(u1)) {
    int32_T tmp;
    int32_T tmp_0;
    if (u0 > 0.0) {
      tmp = 1;
    } else {
      tmp = -1;
    }

    if (u1 > 0.0) {
      tmp_0 = 1;
    } else {
      tmp_0 = -1;
    }

    y = atan2(tmp, tmp_0);
  } else if (u1 == 0.0) {
    if (u0 > 0.0) {
      y = RT_PI / 2.0;
    } else if (u0 < 0.0) {
      y = -(RT_PI / 2.0);
    } else {
      y = 0.0;
    }
  } else {
    y = atan2(u0, u1);
  }

  return y;
}

/* Model step function */
void simulation_step(void)
{
  if (rtmIsMajorTimeStep(simulation_M)) {
    /* set solver stop time */
    if (!(simulation_M->Timing.clockTick0+1)) {
      rtsiSetSolverStopTime(&simulation_M->solverInfo,
                            ((simulation_M->Timing.clockTickH0 + 1) *
        simulation_M->Timing.stepSize0 * 4294967296.0));
    } else {
      rtsiSetSolverStopTime(&simulation_M->solverInfo,
                            ((simulation_M->Timing.clockTick0 + 1) *
        simulation_M->Timing.stepSize0 + simulation_M->Timing.clockTickH0 *
        simulation_M->Timing.stepSize0 * 4294967296.0));
    }
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(simulation_M)) {
    simulation_M->Timing.t[0] = rtsiGetT(&simulation_M->solverInfo);
  }

  {
    real_T (*lastU)[2];
    real_T a;
    real_T b;
    real_T d;
    real_T rtb_Clock_tmp;
    real_T rtb_out_idx_0;
    real_T rtb_out_idx_1;
    real_T tmp;
    real_T tmp_0;

    /* Clock: '<S3>/Clock' incorporates:
     *  Derivative: '<S3>/Derivative'
     */
    rtb_Clock_tmp = simulation_M->Timing.t[0];

    /* MATLAB Function: '<S3>/MATLAB Function2' incorporates:
     *  Clock: '<S3>/Clock'
     *  Constant: '<S3>/Constant1'
     *  Constant: '<S3>/Constant2'
     *  Constant: '<S3>/Constant3'
     */
    rtb_out_idx_0 = simulation_P.Constant3_Value * cos(rtb_Clock_tmp) +
      simulation_P.Constant1_Value;
    rtb_out_idx_1 = simulation_P.Constant3_Value * sin(rtb_Clock_tmp) +
      simulation_P.Constant2_Value;

    /* MATLAB Function: '<S3>/MATLAB Function1' */
    a = 2.0 * rtb_out_idx_0;
    b = 2.0 * rtb_out_idx_1;
    d = ((rtb_out_idx_0 * rtb_out_idx_0 + rtb_out_idx_1 * rtb_out_idx_1) + 1.0)
      - 1.0;
    a = rt_atan2d_snf(-sqrt((a * a + b * b) - d * d), d) + rt_atan2d_snf(b, a);

    /* ManualSwitch: '<S3>/Manual Switch' */
    if (simulation_P.ManualSwitch_CurrentSetting == 1) {
      /* ManualSwitch: '<S3>/Manual Switch' incorporates:
       *  MATLAB Function: '<S3>/MATLAB Function1'
       */
      simulation_B.ManualSwitch[0] = a;
      simulation_B.ManualSwitch[1] = rt_atan2d_snf(rtb_out_idx_1 - sin(a),
        rtb_out_idx_0 - cos(a)) - a;
    } else {
      /* ManualSwitch: '<S3>/Manual Switch' incorporates:
       *  TransferFcn: '<S3>/Transfer Fcn'
       *  TransferFcn: '<S3>/Transfer Fcn1'
       */
      simulation_B.ManualSwitch[0] = simulation_P.TransferFcn_C[0] *
        simulation_X.TransferFcn_CSTATE[0] + simulation_P.TransferFcn_C[1] *
        simulation_X.TransferFcn_CSTATE[1];
      simulation_B.ManualSwitch[1] = simulation_P.TransferFcn1_C[0] *
        simulation_X.TransferFcn1_CSTATE[0] + simulation_P.TransferFcn1_C[1] *
        simulation_X.TransferFcn1_CSTATE[1];
    }

    /* End of ManualSwitch: '<S3>/Manual Switch' */
    if (rtmIsMajorTimeStep(simulation_M)) {
      /* DiscreteIntegrator: '<Root>/Discrete-Time Integrator1' */
      simulation_B.DiscreteTimeIntegrator1[0] =
        simulation_DW.DiscreteTimeIntegrator1_DSTATE[0];
      simulation_B.DiscreteTimeIntegrator1[1] =
        simulation_DW.DiscreteTimeIntegrator1_DSTATE[1];

      /* DiscreteIntegrator: '<Root>/Discrete-Time Integrator' */
      simulation_B.DiscreteTimeIntegrator[0] =
        simulation_DW.DiscreteTimeIntegrator_DSTATE[0];
      simulation_B.DiscreteTimeIntegrator[1] =
        simulation_DW.DiscreteTimeIntegrator_DSTATE[1];
    }

    /* Sum: '<Root>/Sum' */
    simulation_B.Sum = simulation_B.ManualSwitch[0] -
      simulation_B.DiscreteTimeIntegrator1[0];

    /* Sum: '<Root>/Sum1' */
    simulation_B.Sum1 = simulation_B.ManualSwitch[1] -
      simulation_B.DiscreteTimeIntegrator1[1];

    /* Derivative: '<S3>/Derivative' */
    if ((simulation_DW.TimeStampA >= rtb_Clock_tmp) && (simulation_DW.TimeStampB
         >= rtb_Clock_tmp)) {
      /* Derivative: '<S3>/Derivative' */
      simulation_B.Derivative[0] = 0.0;
      simulation_B.Derivative[1] = 0.0;
    } else {
      rtb_out_idx_0 = simulation_DW.TimeStampA;
      lastU = &simulation_DW.LastUAtTimeA;
      if (simulation_DW.TimeStampA < simulation_DW.TimeStampB) {
        if (simulation_DW.TimeStampB < rtb_Clock_tmp) {
          rtb_out_idx_0 = simulation_DW.TimeStampB;
          lastU = &simulation_DW.LastUAtTimeB;
        }
      } else if (simulation_DW.TimeStampA >= rtb_Clock_tmp) {
        rtb_out_idx_0 = simulation_DW.TimeStampB;
        lastU = &simulation_DW.LastUAtTimeB;
      }

      rtb_Clock_tmp -= rtb_out_idx_0;

      /* Derivative: '<S3>/Derivative' incorporates:
       *  ManualSwitch: '<S3>/Manual Switch'
       */
      simulation_B.Derivative[0] = (simulation_B.ManualSwitch[0] - (*lastU)[0]) /
        rtb_Clock_tmp;
      simulation_B.Derivative[1] = (simulation_B.ManualSwitch[1] - (*lastU)[1]) /
        rtb_Clock_tmp;
    }

    /* MATLAB Function: '<Root>/SMC Controller' */
    tmp = simulation_B.DiscreteTimeIntegrator1[0] - simulation_B.ManualSwitch[0];
    rtb_out_idx_0 = simulation_B.DiscreteTimeIntegrator1[1] -
      simulation_B.ManualSwitch[1];
    simulation_B.s[0] = (6.0 * tmp + 0.0 * rtb_out_idx_0) +
      (simulation_B.DiscreteTimeIntegrator[0] - simulation_B.Derivative[0]);
    simulation_B.s[1] = (0.0 * tmp + 3.0 * rtb_out_idx_0) +
      (simulation_B.DiscreteTimeIntegrator[1] - simulation_B.Derivative[1]);

    /* Sin: '<Root>/Sine Wave' incorporates:
     *  Sin: '<Root>/Sine Wave1'
     *  Sin: '<S3>/Sine Wave'
     *  Sin: '<S3>/Sine Wave1'
     */
    rtb_Clock_tmp = simulation_M->Timing.t[0];

    /* Gain: '<Root>/Gain' incorporates:
     *  Sin: '<Root>/Sine Wave'
     *  Sin: '<Root>/Sine Wave1'
     */
    simulation_B.Gain[0] = (sin(simulation_P.SineWave_Freq * rtb_Clock_tmp +
      simulation_P.SineWave_Phase) * simulation_P.SineWave_Amp +
      simulation_P.SineWave_Bias) * simulation_P.Gain_Gain;
    simulation_B.Gain[1] = (sin(simulation_P.SineWave1_Freq * rtb_Clock_tmp +
      simulation_P.SineWave1_Phase) * simulation_P.SineWave1_Amp +
      simulation_P.SineWave1_Bias) * simulation_P.Gain_Gain;
    if (rtmIsMajorTimeStep(simulation_M)) {
      /* Scope: '<Root>/Observe' */
      if (rtmIsMajorTimeStep(simulation_M)) {
        StructLogVar *svar = (StructLogVar *)
          simulation_DW.Observe_PWORK.LoggedData[0];
        LogVar *var = svar->signals.values;

        /* time */
        {
          double locTime = (((simulation_M->Timing.clockTick1+
                              simulation_M->Timing.clockTickH1* 4294967296.0)) *
                            0.01)
            ;
          rt_UpdateLogVar((LogVar *)svar->time, &locTime, 0);
        }

        /* signals */
        {
          real_T up0[2];
          up0[0] = simulation_B.ManualSwitch[0];
          up0[1] = simulation_B.DiscreteTimeIntegrator1[0];
          rt_UpdateLogVar((LogVar *)var, up0, 0);
          var = var->next;
        }

        {
          real_T up1[2];
          up1[0] = simulation_B.ManualSwitch[1];
          up1[1] = simulation_B.DiscreteTimeIntegrator1[1];
          rt_UpdateLogVar((LogVar *)var, up1, 0);
          var = var->next;
        }

        {
          real_T up2[1];
          up2[0] = simulation_B.Sum;
          rt_UpdateLogVar((LogVar *)var, up2, 0);
          var = var->next;
        }

        {
          real_T up3[1];
          up3[0] = simulation_B.Sum1;
          rt_UpdateLogVar((LogVar *)var, up3, 0);
          var = var->next;
        }

        {
          real_T up4[1];
          up4[0] = 0.0;
          rt_UpdateLogVar((LogVar *)var, up4, 0);
          var = var->next;
        }

        {
          real_T up5[2];
          up5[0] = simulation_B.s[0];
          up5[1] = simulation_B.s[1];
          rt_UpdateLogVar((LogVar *)var, up5, 0);
          var = var->next;
        }

        {
          real_T up6[2];
          up6[0] = simulation_B.Gain[0];
          up6[1] = simulation_B.Gain[1];
          rt_UpdateLogVar((LogVar *)var, up6, 0);
        }
      }

      /* Delay: '<Root>/Delay' */
      simulation_B.Delay[0] = simulation_DW.Delay_DSTATE[0];

      /* Delay: '<Root>/Delay1' */
      simulation_B.Delay1[0] = simulation_DW.Delay1_DSTATE[0];

      /* Delay: '<Root>/Delay' */
      simulation_B.Delay[1] = simulation_DW.Delay_DSTATE[1];

      /* Delay: '<Root>/Delay1' */
      simulation_B.Delay1[1] = simulation_DW.Delay1_DSTATE[1];

      /* Saturate: '<Root>/Saturation1' */
      if (simulation_P.Saturation1_UpperSat < 0.0) {
        /* Saturate: '<Root>/Saturation1' */
        simulation_B.Saturation1 = simulation_P.Saturation1_UpperSat;
      } else if (simulation_P.Saturation1_LowerSat > 0.0) {
        /* Saturate: '<Root>/Saturation1' */
        simulation_B.Saturation1 = simulation_P.Saturation1_LowerSat;
      } else {
        /* Saturate: '<Root>/Saturation1' */
        simulation_B.Saturation1 = 0.0;
      }

      /* End of Saturate: '<Root>/Saturation1' */
    }

    /* MATLAB Function: '<Root>/Dynamic 2DOF' incorporates:
     *  Constant: '<Root>/g1'
     *  Constant: '<Root>/l3'
     *  Constant: '<Root>/l4'
     *  Constant: '<Root>/m3'
     *  Constant: '<Root>/m4'
     */
    rtb_out_idx_0 = cos(simulation_B.Delay1[1]);
    rtb_out_idx_1 = simulation_P.m4_Value * simulation_P.m4_Value;
    d = (2.0 * simulation_P.m3_Value * simulation_P.m4_Value * rtb_out_idx_0 +
         (simulation_P.m3_Value * simulation_P.m3_Value + rtb_out_idx_1)) *
      simulation_P.l4_Value + simulation_P.l3_Value * simulation_P.m3_Value *
      simulation_P.m3_Value;
    tmp = (simulation_P.m3_Value * simulation_P.m4_Value * rtb_out_idx_0 +
           rtb_out_idx_1) * simulation_P.l4_Value;
    a = rtb_out_idx_1 * simulation_P.l4_Value;
    if (fabs(tmp) > fabs(d)) {
      rtb_out_idx_0 = d / tmp;
      rtb_out_idx_1 = 1.0 / (rtb_out_idx_0 * a - tmp);
      a = a / tmp * rtb_out_idx_1;
      b = -rtb_out_idx_1;
      d = -tmp / tmp * rtb_out_idx_1;
      rtb_out_idx_1 *= rtb_out_idx_0;
    } else {
      rtb_out_idx_0 = tmp / d;
      rtb_out_idx_1 = 1.0 / (a - rtb_out_idx_0 * tmp);
      a = a / d * rtb_out_idx_1;
      b = -rtb_out_idx_0 * rtb_out_idx_1;
      d = -tmp / d * rtb_out_idx_1;
    }

    rtb_out_idx_0 = sin(simulation_B.Delay1[1]);
    tmp = -simulation_P.l4_Value * simulation_P.m3_Value * simulation_P.m4_Value
      * rtb_out_idx_0;
    tmp_0 = simulation_P.l4_Value * simulation_P.g1_Value *
      simulation_P.m4_Value * cos(simulation_B.Delay1[0] + simulation_B.Delay1[1]);
    tmp = ((simulation_B.Saturation1 - ((simulation_P.l3_Value +
              simulation_P.l4_Value) * simulation_P.g1_Value *
             simulation_P.m3_Value * cos(simulation_B.Delay1[0]) + tmp_0)) -
           ((simulation_B.Delay[0] + simulation_B.Delay[1]) * tmp *
            simulation_B.Delay[1] + tmp * simulation_B.Delay[1] *
            simulation_B.Delay[0])) - simulation_B.Gain[0];
    rtb_out_idx_0 = ((simulation_B.Saturation1 - tmp_0) - (simulation_P.l4_Value
      * simulation_P.m3_Value * simulation_P.m4_Value * rtb_out_idx_0 *
      simulation_B.Delay[0] * simulation_B.Delay[0] + 0.0 * simulation_B.Delay[1]))
      - simulation_B.Gain[1];
    simulation_B.the_2dot[0] = a * tmp + d * rtb_out_idx_0;
    simulation_B.the_2dot[1] = b * tmp + rtb_out_idx_1 * rtb_out_idx_0;

    /* End of MATLAB Function: '<Root>/Dynamic 2DOF' */

    /* Sin: '<S3>/Sine Wave' */
    simulation_B.SineWave = sin(simulation_P.SineWave_Freq_h * rtb_Clock_tmp +
      simulation_P.SineWave_Phase_c) * simulation_P.SineWave_Amp_h +
      simulation_P.SineWave_Bias_h;

    /* Sin: '<S3>/Sine Wave1' */
    simulation_B.SineWave1 = sin(simulation_P.SineWave1_Freq_e * rtb_Clock_tmp +
      simulation_P.SineWave1_Phase_n) * simulation_P.SineWave1_Amp_g +
      simulation_P.SineWave1_Bias_f;
  }

  if (rtmIsMajorTimeStep(simulation_M)) {
    /* Matfile logging */
    rt_UpdateTXYLogVars(simulation_M->rtwLogInfo, (simulation_M->Timing.t));
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(simulation_M)) {
    real_T (*lastU)[2];
    if (rtmIsMajorTimeStep(simulation_M)) {
      /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator1' */
      simulation_DW.DiscreteTimeIntegrator1_DSTATE[0] +=
        simulation_P.DiscreteTimeIntegrator1_gainval *
        simulation_B.DiscreteTimeIntegrator[0];

      /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator' */
      simulation_DW.DiscreteTimeIntegrator_DSTATE[0] +=
        simulation_P.DiscreteTimeIntegrator_gainval * simulation_B.the_2dot[0];

      /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator1' */
      simulation_DW.DiscreteTimeIntegrator1_DSTATE[1] +=
        simulation_P.DiscreteTimeIntegrator1_gainval *
        simulation_B.DiscreteTimeIntegrator[1];

      /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator' */
      simulation_DW.DiscreteTimeIntegrator_DSTATE[1] +=
        simulation_P.DiscreteTimeIntegrator_gainval * simulation_B.the_2dot[1];
    }

    /* Update for Derivative: '<S3>/Derivative' incorporates:
     *  ManualSwitch: '<S3>/Manual Switch'
     */
    if (simulation_DW.TimeStampA == (rtInf)) {
      simulation_DW.TimeStampA = simulation_M->Timing.t[0];
      lastU = &simulation_DW.LastUAtTimeA;
    } else if (simulation_DW.TimeStampB == (rtInf)) {
      simulation_DW.TimeStampB = simulation_M->Timing.t[0];
      lastU = &simulation_DW.LastUAtTimeB;
    } else if (simulation_DW.TimeStampA < simulation_DW.TimeStampB) {
      simulation_DW.TimeStampA = simulation_M->Timing.t[0];
      lastU = &simulation_DW.LastUAtTimeA;
    } else {
      simulation_DW.TimeStampB = simulation_M->Timing.t[0];
      lastU = &simulation_DW.LastUAtTimeB;
    }

    (*lastU)[0] = simulation_B.ManualSwitch[0];
    (*lastU)[1] = simulation_B.ManualSwitch[1];

    /* End of Update for Derivative: '<S3>/Derivative' */

    /* Update for Derivative: '<S3>/Derivative1' incorporates:
     *  Derivative: '<S3>/Derivative'
     */
    if (simulation_DW.TimeStampA_l == (rtInf)) {
      simulation_DW.TimeStampA_l = simulation_M->Timing.t[0];
      lastU = &simulation_DW.LastUAtTimeA_b;
    } else if (simulation_DW.TimeStampB_b == (rtInf)) {
      simulation_DW.TimeStampB_b = simulation_M->Timing.t[0];
      lastU = &simulation_DW.LastUAtTimeB_m;
    } else if (simulation_DW.TimeStampA_l < simulation_DW.TimeStampB_b) {
      simulation_DW.TimeStampA_l = simulation_M->Timing.t[0];
      lastU = &simulation_DW.LastUAtTimeA_b;
    } else {
      simulation_DW.TimeStampB_b = simulation_M->Timing.t[0];
      lastU = &simulation_DW.LastUAtTimeB_m;
    }

    (*lastU)[0] = simulation_B.Derivative[0];
    (*lastU)[1] = simulation_B.Derivative[1];

    /* End of Update for Derivative: '<S3>/Derivative1' */
    if (rtmIsMajorTimeStep(simulation_M)) {
      /* Update for Delay: '<Root>/Delay' */
      simulation_DW.Delay_DSTATE[0] = simulation_B.DiscreteTimeIntegrator[0];

      /* Update for Delay: '<Root>/Delay1' */
      simulation_DW.Delay1_DSTATE[0] = simulation_B.DiscreteTimeIntegrator1[0];

      /* Update for Delay: '<Root>/Delay' */
      simulation_DW.Delay_DSTATE[1] = simulation_B.DiscreteTimeIntegrator[1];

      /* Update for Delay: '<Root>/Delay1' */
      simulation_DW.Delay1_DSTATE[1] = simulation_B.DiscreteTimeIntegrator1[1];
    }
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(simulation_M)) {
    /* signal main to stop simulation */
    {                                  /* Sample time: [0.0s, 0.0s] */
      if ((rtmGetTFinal(simulation_M)!=-1) &&
          !((rtmGetTFinal(simulation_M)-(((simulation_M->Timing.clockTick1+
               simulation_M->Timing.clockTickH1* 4294967296.0)) * 0.01)) >
            (((simulation_M->Timing.clockTick1+simulation_M->Timing.clockTickH1*
               4294967296.0)) * 0.01) * (DBL_EPSILON))) {
        rtmSetErrorStatus(simulation_M, "Simulation finished");
      }
    }

    rt_ertODEUpdateContinuousStates(&simulation_M->solverInfo);

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     * Timer of this task consists of two 32 bit unsigned integers.
     * The two integers represent the low bits Timing.clockTick0 and the high bits
     * Timing.clockTickH0. When the low bit overflows to 0, the high bits increment.
     */
    if (!(++simulation_M->Timing.clockTick0)) {
      ++simulation_M->Timing.clockTickH0;
    }

    simulation_M->Timing.t[0] = rtsiGetSolverStopTime(&simulation_M->solverInfo);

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
      simulation_M->Timing.clockTick1++;
      if (!simulation_M->Timing.clockTick1) {
        simulation_M->Timing.clockTickH1++;
      }
    }
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void simulation_derivatives(void)
{
  XDot_simulation_T *_rtXdot;
  _rtXdot = ((XDot_simulation_T *) simulation_M->derivs);

  /* Derivatives for TransferFcn: '<S3>/Transfer Fcn' */
  _rtXdot->TransferFcn_CSTATE[0] = simulation_P.TransferFcn_A[0] *
    simulation_X.TransferFcn_CSTATE[0];
  _rtXdot->TransferFcn_CSTATE[0] += simulation_P.TransferFcn_A[1] *
    simulation_X.TransferFcn_CSTATE[1];
  _rtXdot->TransferFcn_CSTATE[1] = simulation_X.TransferFcn_CSTATE[0];
  _rtXdot->TransferFcn_CSTATE[0] += simulation_B.SineWave;

  /* Derivatives for TransferFcn: '<S3>/Transfer Fcn1' */
  _rtXdot->TransferFcn1_CSTATE[0] = simulation_P.TransferFcn1_A[0] *
    simulation_X.TransferFcn1_CSTATE[0];
  _rtXdot->TransferFcn1_CSTATE[0] += simulation_P.TransferFcn1_A[1] *
    simulation_X.TransferFcn1_CSTATE[1];
  _rtXdot->TransferFcn1_CSTATE[1] = simulation_X.TransferFcn1_CSTATE[0];
  _rtXdot->TransferFcn1_CSTATE[0] += simulation_B.SineWave1;
}

/* Model initialize function */
void simulation_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* initialize real-time model */
  (void) memset((void *)simulation_M, 0,
                sizeof(RT_MODEL_simulation_T));

  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&simulation_M->solverInfo,
                          &simulation_M->Timing.simTimeStep);
    rtsiSetTPtr(&simulation_M->solverInfo, &rtmGetTPtr(simulation_M));
    rtsiSetStepSizePtr(&simulation_M->solverInfo,
                       &simulation_M->Timing.stepSize0);
    rtsiSetdXPtr(&simulation_M->solverInfo, &simulation_M->derivs);
    rtsiSetContStatesPtr(&simulation_M->solverInfo, (real_T **)
                         &simulation_M->contStates);
    rtsiSetNumContStatesPtr(&simulation_M->solverInfo,
      &simulation_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&simulation_M->solverInfo,
      &simulation_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&simulation_M->solverInfo,
      &simulation_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&simulation_M->solverInfo,
      &simulation_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&simulation_M->solverInfo, (boolean_T**)
      &simulation_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&simulation_M->solverInfo, (&rtmGetErrorStatus
      (simulation_M)));
    rtsiSetRTModelPtr(&simulation_M->solverInfo, simulation_M);
  }

  rtsiSetSimTimeStep(&simulation_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&simulation_M->solverInfo, false);
  simulation_M->intgData.y = simulation_M->odeY;
  simulation_M->intgData.f[0] = simulation_M->odeF[0];
  simulation_M->intgData.f[1] = simulation_M->odeF[1];
  simulation_M->intgData.f[2] = simulation_M->odeF[2];
  simulation_M->contStates = ((X_simulation_T *) &simulation_X);
  simulation_M->contStateDisabled = ((XDis_simulation_T *) &simulation_XDis);
  simulation_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&simulation_M->solverInfo, (void *)&simulation_M->intgData);
  rtsiSetSolverName(&simulation_M->solverInfo,"ode3");
  rtmSetTPtr(simulation_M, &simulation_M->Timing.tArray[0]);
  rtmSetTFinal(simulation_M, 20.0);
  simulation_M->Timing.stepSize0 = 0.01;

  /* Setup for data logging */
  {
    static RTWLogInfo rt_DataLoggingInfo;
    rt_DataLoggingInfo.loggingInterval = (NULL);
    simulation_M->rtwLogInfo = &rt_DataLoggingInfo;
  }

  /* Setup for data logging */
  {
    rtliSetLogXSignalInfo(simulation_M->rtwLogInfo, (NULL));
    rtliSetLogXSignalPtrs(simulation_M->rtwLogInfo, (NULL));
    rtliSetLogT(simulation_M->rtwLogInfo, "tout");
    rtliSetLogX(simulation_M->rtwLogInfo, "");
    rtliSetLogXFinal(simulation_M->rtwLogInfo, "");
    rtliSetLogVarNameModifier(simulation_M->rtwLogInfo, "rt_");
    rtliSetLogFormat(simulation_M->rtwLogInfo, 4);
    rtliSetLogMaxRows(simulation_M->rtwLogInfo, 0);
    rtliSetLogDecimation(simulation_M->rtwLogInfo, 1);
    rtliSetLogY(simulation_M->rtwLogInfo, "");
    rtliSetLogYSignalInfo(simulation_M->rtwLogInfo, (NULL));
    rtliSetLogYSignalPtrs(simulation_M->rtwLogInfo, (NULL));
  }

  /* block I/O */
  (void) memset(((void *) &simulation_B), 0,
                sizeof(B_simulation_T));

  /* states (continuous) */
  {
    (void) memset((void *)&simulation_X, 0,
                  sizeof(X_simulation_T));
  }

  /* disabled states */
  {
    (void) memset((void *)&simulation_XDis, 0,
                  sizeof(XDis_simulation_T));
  }

  /* states (dwork) */
  (void) memset((void *)&simulation_DW, 0,
                sizeof(DW_simulation_T));

  /* Matfile logging */
  rt_StartDataLoggingWithStartTime(simulation_M->rtwLogInfo, 0.0, rtmGetTFinal
    (simulation_M), simulation_M->Timing.stepSize0, (&rtmGetErrorStatus
    (simulation_M)));

  /* SetupRuntimeResources for Scope: '<Root>/Observe' */
  {
    RTWLogSignalInfo rt_ScopeSignalInfo;
    static int_T rt_ScopeSignalWidths[] = { 2, 2, 1, 1, 1, 2, 2 };

    static int_T rt_ScopeSignalNumDimensions[] = { 1, 1, 2, 2, 1, 2, 1 };

    static int_T rt_ScopeSignalDimensions[] = { 2, 2, 1, 1, 1, 1, 1, 2, 1, 2 };

    static void *rt_ScopeCurrSigDims[] = { (NULL), (NULL), (NULL), (NULL), (NULL),
      (NULL), (NULL), (NULL), (NULL), (NULL) };

    static int_T rt_ScopeCurrSigDimsSize[] = { 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 };

    static const char_T *rt_ScopeSignalLabels[] = { "",
      "",
      "",
      "",
      "",
      "",
      "" };

    static char_T rt_ScopeSignalTitles[] = "Disturbance";
    static int_T rt_ScopeSignalTitleLengths[] = { 0, 0, 0, 0, 0, 0, 11 };

    static boolean_T rt_ScopeSignalIsVarDims[] = { 0, 0, 0, 0, 0, 0, 0 };

    static int_T rt_ScopeSignalPlotStyles[] = { 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0
    };

    BuiltInDTypeId dTypes[7] = { SS_DOUBLE, SS_DOUBLE, SS_DOUBLE, SS_DOUBLE,
      SS_DOUBLE, SS_DOUBLE, SS_DOUBLE };

    static char_T rt_ScopeBlockName[] = "simulation/Observe";
    static int_T rt_ScopeFrameData[] = { 0, 0, 0, 0, 0, 0, 0 };

    static RTWPreprocessingFcnPtr rt_ScopeSignalLoggingPreprocessingFcnPtrs[] =
      {
      (NULL), (NULL), (NULL), (NULL), (NULL), (NULL), (NULL), (NULL), (NULL),
      (NULL)
    };

    rt_ScopeSignalInfo.numSignals = 7;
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
    simulation_DW.Observe_PWORK.LoggedData[0] = rt_CreateStructLogVar(
      simulation_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(simulation_M),
      simulation_M->Timing.stepSize0,
      (&rtmGetErrorStatus(simulation_M)),
      "ScopeData5",
      1,
      0,
      1,
      0.01,
      &rt_ScopeSignalInfo,
      rt_ScopeBlockName);
    if (simulation_DW.Observe_PWORK.LoggedData[0] == (NULL))
      return;
  }

  /* InitializeConditions for Derivative: '<S3>/Derivative' */
  simulation_DW.TimeStampA = (rtInf);
  simulation_DW.TimeStampB = (rtInf);

  /* InitializeConditions for Derivative: '<S3>/Derivative1' */
  simulation_DW.TimeStampA_l = (rtInf);
  simulation_DW.TimeStampB_b = (rtInf);

  /* InitializeConditions for TransferFcn: '<S3>/Transfer Fcn' */
  simulation_X.TransferFcn_CSTATE[0] = 0.0;

  /* InitializeConditions for TransferFcn: '<S3>/Transfer Fcn1' */
  simulation_X.TransferFcn1_CSTATE[0] = 0.0;

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator1' */
  simulation_DW.DiscreteTimeIntegrator1_DSTATE[0] =
    simulation_P.DiscreteTimeIntegrator1_IC[0];

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator' */
  simulation_DW.DiscreteTimeIntegrator_DSTATE[0] =
    simulation_P.DiscreteTimeIntegrator_IC[0];

  /* InitializeConditions for Delay: '<Root>/Delay' */
  simulation_DW.Delay_DSTATE[0] = simulation_P.Delay_InitialCondition;

  /* InitializeConditions for Delay: '<Root>/Delay1' */
  simulation_DW.Delay1_DSTATE[0] = simulation_P.Delay1_InitialCondition;

  /* InitializeConditions for TransferFcn: '<S3>/Transfer Fcn' */
  simulation_X.TransferFcn_CSTATE[1] = 0.0;

  /* InitializeConditions for TransferFcn: '<S3>/Transfer Fcn1' */
  simulation_X.TransferFcn1_CSTATE[1] = 0.0;

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator1' */
  simulation_DW.DiscreteTimeIntegrator1_DSTATE[1] =
    simulation_P.DiscreteTimeIntegrator1_IC[1];

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator' */
  simulation_DW.DiscreteTimeIntegrator_DSTATE[1] =
    simulation_P.DiscreteTimeIntegrator_IC[1];

  /* InitializeConditions for Delay: '<Root>/Delay' */
  simulation_DW.Delay_DSTATE[1] = simulation_P.Delay_InitialCondition;

  /* InitializeConditions for Delay: '<Root>/Delay1' */
  simulation_DW.Delay1_DSTATE[1] = simulation_P.Delay1_InitialCondition;
}

/* Model terminate function */
void simulation_terminate(void)
{
  /* (no terminate code required) */
}
