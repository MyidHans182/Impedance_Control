/*
 * Robot_2DOF_25_03.c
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
#include "rtwtypes.h"
#include <math.h>
#include "Robot_2DOF_25_03_private.h"
#include "rt_nonfinite.h"
#include <emmintrin.h>
#include <string.h>
#include "rt_defines.h"

/* Block signals (default storage) */
B_Robot_2DOF_25_03_T Robot_2DOF_25_03_B;

/* Block states (default storage) */
DW_Robot_2DOF_25_03_T Robot_2DOF_25_03_DW;

/* Real-time model */
static RT_MODEL_Robot_2DOF_25_03_T Robot_2DOF_25_03_M_;
RT_MODEL_Robot_2DOF_25_03_T *const Robot_2DOF_25_03_M = &Robot_2DOF_25_03_M_;

/* Forward declaration for local functions */
static void Robot_2DOF_25_03_inv(const real_T x[16], real_T y[16]);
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

/* Function for MATLAB Function: '<Root>/Trajectory Planning' */
static void Robot_2DOF_25_03_inv(const real_T x[16], real_T y[16])
{
  real_T A[16];
  real_T smax;
  int32_T b_ix;
  int32_T c_j;
  int32_T d_k;
  int32_T ijA;
  int32_T iy;
  int32_T jj;
  int32_T vectorUB;
  int8_T ipiv[4];
  int8_T p[4];
  for (vectorUB = 0; vectorUB < 16; vectorUB++) {
    A[vectorUB] = x[vectorUB];
    y[vectorUB] = 0.0;
  }

  ipiv[0] = 1;
  ipiv[1] = 2;
  ipiv[2] = 3;
  for (c_j = 0; c_j < 3; c_j++) {
    jj = c_j * 5;
    iy = 4 - c_j;
    b_ix = 0;
    smax = fabs(A[jj]);
    for (d_k = 2; d_k <= iy; d_k++) {
      real_T s;
      s = fabs(A[(jj + d_k) - 1]);
      if (s > smax) {
        b_ix = d_k - 1;
        smax = s;
      }
    }

    if (A[jj + b_ix] != 0.0) {
      if (b_ix != 0) {
        iy = c_j + b_ix;
        ipiv[c_j] = (int8_T)(iy + 1);
        smax = A[c_j];
        A[c_j] = A[iy];
        A[iy] = smax;
        smax = A[c_j + 4];
        A[c_j + 4] = A[iy + 4];
        A[iy + 4] = smax;
        smax = A[c_j + 8];
        A[c_j + 8] = A[iy + 8];
        A[iy + 8] = smax;
        smax = A[c_j + 12];
        A[c_j + 12] = A[iy + 12];
        A[iy + 12] = smax;
      }

      iy = (jj - c_j) + 4;
      d_k = (((((iy - jj) - 1) / 2) << 1) + jj) + 2;
      vectorUB = d_k - 2;
      for (b_ix = jj + 2; b_ix <= vectorUB; b_ix += 2) {
        __m128d tmp;
        tmp = _mm_loadu_pd(&A[b_ix - 1]);
        tmp = _mm_div_pd(tmp, _mm_set1_pd(A[jj]));
        _mm_storeu_pd(&A[b_ix - 1], tmp);
      }

      for (b_ix = d_k; b_ix <= iy; b_ix++) {
        A[b_ix - 1] /= A[jj];
      }
    }

    iy = 2 - c_j;
    b_ix = jj + 6;
    for (d_k = 0; d_k <= iy; d_k++) {
      smax = A[((d_k << 2) + jj) + 4];
      if (smax != 0.0) {
        vectorUB = (b_ix - c_j) + 2;
        for (ijA = b_ix; ijA <= vectorUB; ijA++) {
          A[ijA - 1] += A[((jj + ijA) - b_ix) + 1] * -smax;
        }
      }

      b_ix += 4;
    }
  }

  p[0] = 1;
  p[1] = 2;
  p[2] = 3;
  p[3] = 4;
  if (ipiv[0] > 1) {
    jj = p[ipiv[0] - 1];
    p[ipiv[0] - 1] = 1;
    p[0] = (int8_T)jj;
  }

  if (ipiv[1] > 2) {
    jj = p[ipiv[1] - 1];
    p[ipiv[1] - 1] = p[1];
    p[1] = (int8_T)jj;
  }

  if (ipiv[2] > 3) {
    jj = p[ipiv[2] - 1];
    p[ipiv[2] - 1] = p[2];
    p[2] = (int8_T)jj;
  }

  for (c_j = 0; c_j < 4; c_j++) {
    ijA = (p[c_j] - 1) << 2;
    y[c_j + ijA] = 1.0;
    for (iy = c_j + 1; iy < 5; iy++) {
      vectorUB = (ijA + iy) - 1;
      if (y[vectorUB] != 0.0) {
        for (b_ix = iy + 1; b_ix < 5; b_ix++) {
          jj = (ijA + b_ix) - 1;
          y[jj] -= A[(((iy - 1) << 2) + b_ix) - 1] * y[vectorUB];
        }
      }
    }
  }

  for (c_j = 0; c_j < 4; c_j++) {
    jj = c_j << 2;
    for (iy = 3; iy >= 0; iy--) {
      b_ix = iy << 2;
      vectorUB = iy + jj;
      smax = y[vectorUB];
      if (smax != 0.0) {
        y[vectorUB] = smax / A[iy + b_ix];
        for (d_k = 0; d_k < iy; d_k++) {
          ijA = d_k + jj;
          y[ijA] -= A[d_k + b_ix] * y[vectorUB];
        }
      }
    }
  }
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
void Robot_2DOF_25_03_step(void)
{
  /* local block i/o variables */
  real_T rtb_FromWs[2];
  real_T rtb_TSamp[2];
  real_T rtb_TSamp_e[2];
  real_T tmp[16];
  real_T tmp_0[16];
  real_T a[8];
  real_T s_tmp[4];
  real_T A[2];
  real_T B[2];
  real_T A_0;
  real_T B_0;
  real_T B_1;
  real_T R;
  real_T rtb_Clock;
  real_T rtb_PEE_idx_0;
  real_T rtb_PEE_idx_1;
  real_T s;
  real_T scale_tmp;
  real_T t;
  real_T tmp_1;
  real_T tmp_2;
  real_T tmp_3;
  real_T u0;
  real_T u0_tmp;
  real_T u0_tmp_0;
  real_T u0_tmp_1;
  real_T u0_tmp_2;
  int32_T r1;
  int32_T r2;

  /* Clock: '<Root>/Clock' */
  rtb_Clock = Robot_2DOF_25_03_M->Timing.t[0];

  /* MATLAB Function: '<Root>/Trajectory Planning' incorporates:
   *  Constant: '<Root>/Constant'
   *  Constant: '<Root>/t0'
   *  Constant: '<Root>/tf'
   *  Constant: '<Root>/xA'
   *  Constant: '<Root>/xB'
   *  Constant: '<Root>/yA'
   *  Constant: '<Root>/yB'
   */
  A[0] = Robot_2DOF_25_03_P.xA_Value;
  A[1] = Robot_2DOF_25_03_P.yA_Value;
  B[0] = Robot_2DOF_25_03_P.xB_Value;
  B[1] = Robot_2DOF_25_03_P.yB_Value;
  switch ((int32_T)Robot_2DOF_25_03_P.Constant_Value) {
   case 1:
    if (rtb_Clock <= Robot_2DOF_25_03_P.t0_Value) {
      rtb_PEE_idx_0 = Robot_2DOF_25_03_P.xA_Value;
      rtb_PEE_idx_1 = Robot_2DOF_25_03_P.yA_Value;
    } else if (rtb_Clock < Robot_2DOF_25_03_P.tf_Value) {
      tmp[0] = 1.0;
      tmp[4] = Robot_2DOF_25_03_P.t0_Value;
      B_1 = Robot_2DOF_25_03_P.t0_Value * Robot_2DOF_25_03_P.t0_Value;
      tmp[8] = B_1;
      tmp[12] = rt_powd_snf(Robot_2DOF_25_03_P.t0_Value, 3.0);
      tmp[1] = 0.0;
      tmp[5] = 1.0;
      tmp[9] = 2.0 * Robot_2DOF_25_03_P.t0_Value;
      tmp[13] = B_1 * 3.0;
      tmp[2] = 1.0;
      tmp[6] = Robot_2DOF_25_03_P.tf_Value;
      B_1 = Robot_2DOF_25_03_P.tf_Value * Robot_2DOF_25_03_P.tf_Value;
      tmp[10] = B_1;
      tmp[14] = rt_powd_snf(Robot_2DOF_25_03_P.tf_Value, 3.0);
      tmp[3] = 0.0;
      tmp[7] = 1.0;
      tmp[11] = 2.0 * Robot_2DOF_25_03_P.tf_Value;
      tmp[15] = B_1 * 3.0;
      Robot_2DOF_25_03_inv(tmp, tmp_0);
      for (r1 = 0; r1 < 2; r1++) {
        A_0 = A[r1];
        rtb_PEE_idx_0 = B[r1];
        for (r2 = 0; r2 < 4; r2++) {
          a[r1 + (r2 << 1)] = ((tmp_0[r2 + 4] * 0.0 + A_0 * tmp_0[r2]) +
                               tmp_0[r2 + 8] * rtb_PEE_idx_0) + tmp_0[r2 + 12] *
            0.0;
        }
      }

      R = rt_powd_snf(rtb_Clock, 3.0);
      rtb_PEE_idx_1 = rtb_Clock * rtb_Clock;
      rtb_PEE_idx_0 = ((a[2] * rtb_Clock + a[0]) + rtb_PEE_idx_1 * a[4]) + a[6] *
        R;
      rtb_PEE_idx_1 = ((a[3] * rtb_Clock + a[1]) + rtb_PEE_idx_1 * a[5]) + a[7] *
        R;
    } else {
      rtb_PEE_idx_0 = Robot_2DOF_25_03_P.xB_Value;
      rtb_PEE_idx_1 = Robot_2DOF_25_03_P.yB_Value;
    }
    break;

   case 2:
    rtb_PEE_idx_1 = 3.3121686421112381E-170;
    rtb_PEE_idx_0 = fabs(Robot_2DOF_25_03_P.xB_Value -
                         Robot_2DOF_25_03_P.xA_Value);
    if (rtb_PEE_idx_0 > 3.3121686421112381E-170) {
      R = 1.0;
      rtb_PEE_idx_1 = rtb_PEE_idx_0;
    } else {
      t = rtb_PEE_idx_0 / 3.3121686421112381E-170;
      R = t * t;
    }

    rtb_PEE_idx_0 = fabs(Robot_2DOF_25_03_P.yB_Value -
                         Robot_2DOF_25_03_P.yA_Value);
    if (rtb_PEE_idx_0 > rtb_PEE_idx_1) {
      t = rtb_PEE_idx_1 / rtb_PEE_idx_0;
      R = R * t * t + 1.0;
      rtb_PEE_idx_1 = rtb_PEE_idx_0;
    } else {
      t = rtb_PEE_idx_0 / rtb_PEE_idx_1;
      R += t * t;
    }

    R = rtb_PEE_idx_1 * sqrt(R) / 2.0;
    rtb_PEE_idx_0 = (Robot_2DOF_25_03_P.xA_Value + Robot_2DOF_25_03_P.xB_Value) /
      2.0 + R * cos(rtb_Clock);
    rtb_PEE_idx_1 = (Robot_2DOF_25_03_P.yA_Value + Robot_2DOF_25_03_P.yB_Value) /
      2.0 + R * sin(rtb_Clock);
    break;

   case 3:
    R = Robot_2DOF_25_03_P.tf_Value / 3.0;
    rtb_PEE_idx_1 = 2.0 * Robot_2DOF_25_03_P.tf_Value / 3.0;
    if (rtb_Clock <= R) {
      tmp[0] = 1.0;
      tmp[4] = Robot_2DOF_25_03_P.t0_Value;
      B_1 = Robot_2DOF_25_03_P.t0_Value * Robot_2DOF_25_03_P.t0_Value;
      tmp[8] = B_1;
      tmp[12] = rt_powd_snf(Robot_2DOF_25_03_P.t0_Value, 3.0);
      tmp[1] = 0.0;
      tmp[5] = 1.0;
      tmp[9] = 2.0 * Robot_2DOF_25_03_P.t0_Value;
      tmp[13] = B_1 * 3.0;
      tmp[2] = 1.0;
      tmp[6] = R;
      B_1 = R * R;
      tmp[10] = B_1;
      tmp[14] = rt_powd_snf(R, 3.0);
      tmp[3] = 0.0;
      tmp[7] = 1.0;
      tmp[11] = 2.0 * R;
      tmp[15] = B_1 * 3.0;
      Robot_2DOF_25_03_inv(tmp, tmp_0);
      for (r1 = 0; r1 < 2; r1++) {
        A_0 = A[r1];
        rtb_PEE_idx_0 = B[r1];
        for (r2 = 0; r2 < 4; r2++) {
          a[r1 + (r2 << 1)] = ((tmp_0[r2 + 4] * 0.0 + A_0 * tmp_0[r2]) +
                               tmp_0[r2 + 8] * rtb_PEE_idx_0) + tmp_0[r2 + 12] *
            0.0;
        }
      }

      R = rt_powd_snf(rtb_Clock, 3.0);
      rtb_PEE_idx_1 = rtb_Clock * rtb_Clock;
      rtb_PEE_idx_0 = ((a[2] * rtb_Clock + a[0]) + rtb_PEE_idx_1 * a[4]) + a[6] *
        R;
      rtb_PEE_idx_1 = ((a[3] * rtb_Clock + a[1]) + rtb_PEE_idx_1 * a[5]) + a[7] *
        R;
    } else if ((rtb_Clock > R) && (rtb_Clock <= rtb_PEE_idx_1)) {
      rtb_PEE_idx_0 = Robot_2DOF_25_03_P.xB_Value;
      rtb_PEE_idx_1 = Robot_2DOF_25_03_P.yB_Value;
    } else if ((rtb_Clock > rtb_PEE_idx_1) && (rtb_Clock <=
                Robot_2DOF_25_03_P.tf_Value)) {
      tmp[0] = 1.0;
      tmp[4] = rtb_PEE_idx_1;
      B_1 = rtb_PEE_idx_1 * rtb_PEE_idx_1;
      tmp[8] = B_1;
      tmp[12] = rt_powd_snf(rtb_PEE_idx_1, 3.0);
      tmp[1] = 0.0;
      tmp[5] = 1.0;
      tmp[9] = 2.0 * rtb_PEE_idx_1;
      tmp[13] = B_1 * 3.0;
      tmp[2] = 1.0;
      tmp[6] = Robot_2DOF_25_03_P.tf_Value;
      B_1 = Robot_2DOF_25_03_P.tf_Value * Robot_2DOF_25_03_P.tf_Value;
      tmp[10] = B_1;
      tmp[14] = rt_powd_snf(Robot_2DOF_25_03_P.tf_Value, 3.0);
      tmp[3] = 0.0;
      tmp[7] = 1.0;
      tmp[11] = 2.0 * Robot_2DOF_25_03_P.tf_Value;
      tmp[15] = B_1 * 3.0;
      Robot_2DOF_25_03_inv(tmp, tmp_0);
      for (r1 = 0; r1 < 2; r1++) {
        B_0 = B[r1];
        B_1 = (A[r1] + B_0) / 2.0 + 0.01 * (real_T)r1;
        for (r2 = 0; r2 < 4; r2++) {
          a[r1 + (r2 << 1)] = ((tmp_0[r2 + 4] * 0.0 + B_0 * tmp_0[r2]) +
                               tmp_0[r2 + 8] * B_1) + tmp_0[r2 + 12] * 0.0;
        }
      }

      R = rt_powd_snf(rtb_Clock, 3.0);
      rtb_PEE_idx_1 = rtb_Clock * rtb_Clock;
      rtb_PEE_idx_0 = ((a[2] * rtb_Clock + a[0]) + rtb_PEE_idx_1 * a[4]) + a[6] *
        R;
      rtb_PEE_idx_1 = ((a[3] * rtb_Clock + a[1]) + rtb_PEE_idx_1 * a[5]) + a[7] *
        R;
    } else {
      rtb_PEE_idx_0 = Robot_2DOF_25_03_P.xA_Value;
      rtb_PEE_idx_1 = Robot_2DOF_25_03_P.yA_Value;
    }
    break;

   case 4:
    R = 0.05 * rtb_Clock / Robot_2DOF_25_03_P.tf_Value;
    rtb_Clock *= 6.2831853071795862 / Robot_2DOF_25_03_P.tf_Value;
    rtb_PEE_idx_0 = R * cos(rtb_Clock) + Robot_2DOF_25_03_P.xA_Value;
    rtb_PEE_idx_1 = R * sin(rtb_Clock) + Robot_2DOF_25_03_P.yA_Value;
    break;
  }

  /* End of MATLAB Function: '<Root>/Trajectory Planning' */

  /* DiscreteIntegrator: '<Root>/Discrete-Time Integrator4' */
  Robot_2DOF_25_03_B.DiscreteTimeIntegrator4[0] =
    Robot_2DOF_25_03_DW.DiscreteTimeIntegrator4_DSTATE[0];

  /* DiscreteIntegrator: '<Root>/Discrete-Time Integrator1' */
  Robot_2DOF_25_03_B.DiscreteTimeIntegrator1[0] =
    Robot_2DOF_25_03_DW.DiscreteTimeIntegrator1_DSTATE[0];

  /* DiscreteIntegrator: '<Root>/Discrete-Time Integrator4' */
  Robot_2DOF_25_03_B.DiscreteTimeIntegrator4[1] =
    Robot_2DOF_25_03_DW.DiscreteTimeIntegrator4_DSTATE[1];

  /* DiscreteIntegrator: '<Root>/Discrete-Time Integrator1' */
  Robot_2DOF_25_03_B.DiscreteTimeIntegrator1[1] =
    Robot_2DOF_25_03_DW.DiscreteTimeIntegrator1_DSTATE[1];

  /* SignalConversion generated from: '<S7>/ SFunction ' incorporates:
   *  MATLAB Function: '<Root>/Inverse Kinematic'
   *  Sum: '<Root>/Sum2'
   *  Sum: '<Root>/Sum3'
   */
  B[0] = rtb_PEE_idx_0 - Robot_2DOF_25_03_B.DiscreteTimeIntegrator4[0];
  B[1] = rtb_PEE_idx_1 - Robot_2DOF_25_03_B.DiscreteTimeIntegrator4[1];

  /* MATLAB Function: '<Root>/Inverse Kinematic' */
  rtb_Clock = 2.0 * B[0] * 0.5;
  R = 2.0 * B[1] * 0.5;
  rtb_PEE_idx_1 = ((B[0] * B[0] + B[1] * B[1]) + 0.25) - 0.16000000000000003;
  rtb_PEE_idx_0 = rt_atan2d_snf(R, rtb_Clock);
  if ((rtb_PEE_idx_0 > -1.5707963267948966) && (rtb_PEE_idx_0 <
       1.5707963267948966)) {
    rtb_Clock = rt_atan2d_snf(-sqrt((rtb_Clock * rtb_Clock + R * R) -
      rtb_PEE_idx_1 * rtb_PEE_idx_1), rtb_PEE_idx_1) + rtb_PEE_idx_0;
  } else {
    rtb_Clock = rt_atan2d_snf(sqrt((rtb_Clock * rtb_Clock + R * R) -
      rtb_PEE_idx_1 * rtb_PEE_idx_1), rtb_PEE_idx_1) + rtb_PEE_idx_0;
  }

  Robot_2DOF_25_03_B.the[0] = rtb_Clock;
  Robot_2DOF_25_03_B.the[1] = rt_atan2d_snf((B[1] - 0.5 * sin(rtb_Clock)) / 0.4,
    (B[0] - 0.5 * cos(rtb_Clock)) / 0.4) - rtb_Clock;

  /* Scope: '<Root>/ theta1' */
  {
    StructLogVar *svar = (StructLogVar *)
      Robot_2DOF_25_03_DW.theta1_PWORK.LoggedData[0];
    LogVar *var = svar->signals.values;

    /* time */
    {
      double locTime = (((Robot_2DOF_25_03_M->Timing.clockTick1+
                          Robot_2DOF_25_03_M->Timing.clockTickH1* 4294967296.0))
                        * 0.001)
        ;
      rt_UpdateLogVar((LogVar *)svar->time, &locTime, 0);
    }

    /* signals */
    {
      real_T up0[2];
      up0[0] = Robot_2DOF_25_03_B.the[0];
      up0[1] = Robot_2DOF_25_03_B.DiscreteTimeIntegrator1[0];
      rt_UpdateLogVar((LogVar *)var, up0, 0);
      var = var->next;
    }

    {
      real_T up1[2];
      up1[0] = Robot_2DOF_25_03_B.the[1];
      up1[1] = Robot_2DOF_25_03_B.DiscreteTimeIntegrator1[1];
      rt_UpdateLogVar((LogVar *)var, up1, 0);
    }
  }

  /* SampleTimeMath: '<S1>/TSamp'
   *
   * About '<S1>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  rtb_PEE_idx_0 = Robot_2DOF_25_03_B.the[0] * Robot_2DOF_25_03_P.TSamp_WtEt;
  rtb_TSamp[0] = rtb_PEE_idx_0;

  /* Sum: '<S1>/Diff' incorporates:
   *  SampleTimeMath: '<S1>/TSamp'
   *  UnitDelay: '<S1>/UD'
   *
   * About '<S1>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  rtb_PEE_idx_0 -= Robot_2DOF_25_03_DW.UD_DSTATE[0];
  Robot_2DOF_25_03_B.Diff[0] = rtb_PEE_idx_0;

  /* SampleTimeMath: '<S2>/TSamp' incorporates:
   *  Sum: '<S1>/Diff'
   *
   * About '<S2>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  rtb_PEE_idx_1 = rtb_PEE_idx_0 * Robot_2DOF_25_03_P.TSamp_WtEt_o;
  rtb_TSamp_e[0] = rtb_PEE_idx_1;

  /* Sum: '<S2>/Diff' incorporates:
   *  SampleTimeMath: '<S2>/TSamp'
   *  UnitDelay: '<S2>/UD'
   *
   * About '<S2>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  Robot_2DOF_25_03_B.Diff_f[0] = rtb_PEE_idx_1 -
    Robot_2DOF_25_03_DW.UD_DSTATE_f[0];

  /* DiscreteIntegrator: '<Root>/Discrete-Time Integrator' */
  Robot_2DOF_25_03_B.DiscreteTimeIntegrator[0] =
    Robot_2DOF_25_03_DW.DiscreteTimeIntegrator_DSTATE[0];

  /* MATLAB Function: '<Root>/SMC control' incorporates:
   *  DiscreteIntegrator: '<Root>/Discrete-Time Integrator'
   *  Sum: '<S1>/Diff'
   */
  B[0] = Robot_2DOF_25_03_DW.DiscreteTimeIntegrator_DSTATE[0] - rtb_PEE_idx_0;

  /* SampleTimeMath: '<S1>/TSamp'
   *
   * About '<S1>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  rtb_PEE_idx_0 = Robot_2DOF_25_03_B.the[1] * Robot_2DOF_25_03_P.TSamp_WtEt;
  rtb_TSamp[1] = rtb_PEE_idx_0;

  /* Sum: '<S1>/Diff' incorporates:
   *  SampleTimeMath: '<S1>/TSamp'
   *  UnitDelay: '<S1>/UD'
   *
   * About '<S1>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  rtb_PEE_idx_0 -= Robot_2DOF_25_03_DW.UD_DSTATE[1];
  Robot_2DOF_25_03_B.Diff[1] = rtb_PEE_idx_0;

  /* SampleTimeMath: '<S2>/TSamp' incorporates:
   *  Sum: '<S1>/Diff'
   *
   * About '<S2>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  rtb_PEE_idx_1 = rtb_PEE_idx_0 * Robot_2DOF_25_03_P.TSamp_WtEt_o;
  rtb_TSamp_e[1] = rtb_PEE_idx_1;

  /* Sum: '<S2>/Diff' incorporates:
   *  SampleTimeMath: '<S2>/TSamp'
   *  UnitDelay: '<S2>/UD'
   *
   * About '<S2>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  Robot_2DOF_25_03_B.Diff_f[1] = rtb_PEE_idx_1 -
    Robot_2DOF_25_03_DW.UD_DSTATE_f[1];

  /* DiscreteIntegrator: '<Root>/Discrete-Time Integrator' */
  Robot_2DOF_25_03_B.DiscreteTimeIntegrator[1] =
    Robot_2DOF_25_03_DW.DiscreteTimeIntegrator_DSTATE[1];

  /* MATLAB Function: '<Root>/SMC control' incorporates:
   *  DiscreteIntegrator: '<Root>/Discrete-Time Integrator'
   *  MATLAB Function: '<Root>/Dynnamic'
   *  MATLAB Function: '<Root>/Forward Kinematic'
   *  Sum: '<S1>/Diff'
   */
  B[1] = Robot_2DOF_25_03_DW.DiscreteTimeIntegrator_DSTATE[1] - rtb_PEE_idx_0;
  tmp_3 = Robot_2DOF_25_03_B.DiscreteTimeIntegrator1[0] -
    Robot_2DOF_25_03_B.the[0];
  B_1 = Robot_2DOF_25_03_B.DiscreteTimeIntegrator1[1] - Robot_2DOF_25_03_B.the[1];
  rtb_Clock = cos(Robot_2DOF_25_03_B.DiscreteTimeIntegrator1[1]);
  R = sin(Robot_2DOF_25_03_B.DiscreteTimeIntegrator1[1]);
  scale_tmp = Robot_2DOF_25_03_B.DiscreteTimeIntegrator1[0] +
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator1[1];
  rtb_PEE_idx_1 = cos(scale_tmp);
  rtb_PEE_idx_0 = cos(Robot_2DOF_25_03_B.DiscreteTimeIntegrator1[0]);
  A_0 = 4.0 * tmp_3 + 0.0 * B_1;
  s = A_0 + B[0];
  Robot_2DOF_25_03_B.s[0] = s;

  /* MATLAB Function: '<Root>/SMC control' incorporates:
   *  Sum: '<S1>/Diff'
   *  Sum: '<S2>/Diff'
   */
  t = tanh(s / 0.01);
  B_0 = Robot_2DOF_25_03_B.Diff_f[0] - (4.0 * B[0] + 0.0 * B[1]);
  tmp_1 = Robot_2DOF_25_03_B.Diff[0] - A_0;
  A_0 = 0.0 * tmp_3 + 6.0 * B_1;
  s = A_0 + B[1];
  Robot_2DOF_25_03_B.s[1] = s;

  /* MATLAB Function: '<Root>/SMC control' incorporates:
   *  Constant: '<Root>/L1'
   *  Constant: '<Root>/L2'
   *  Constant: '<Root>/g'
   *  Constant: '<Root>/m1'
   *  Constant: '<Root>/m2'
   *  MATLAB Function: '<Root>/Dynnamic'
   *  Sum: '<S1>/Diff'
   *  Sum: '<S2>/Diff'
   */
  tmp_3 = tanh(s / 0.01);
  B_1 = Robot_2DOF_25_03_B.Diff_f[1] - (0.0 * B[0] + 6.0 * B[1]);
  tmp_2 = Robot_2DOF_25_03_B.Diff[1] - A_0;
  u0_tmp = Robot_2DOF_25_03_P.L2_Value * Robot_2DOF_25_03_P.L2_Value;
  A_0 = -Robot_2DOF_25_03_P.m2_Value * Robot_2DOF_25_03_P.L1_Value *
    Robot_2DOF_25_03_P.L2_Value * R;
  s = (Robot_2DOF_25_03_P.L1_Value * Robot_2DOF_25_03_P.L2_Value * rtb_Clock +
       u0_tmp) * Robot_2DOF_25_03_P.m2_Value;
  u0_tmp_0 = Robot_2DOF_25_03_P.m2_Value * Robot_2DOF_25_03_P.g_Value *
    Robot_2DOF_25_03_P.L2_Value * rtb_PEE_idx_1;
  rtb_Clock = (2.0 * Robot_2DOF_25_03_P.L1_Value * Robot_2DOF_25_03_P.L2_Value *
               rtb_Clock + (Robot_2DOF_25_03_P.L1_Value *
    Robot_2DOF_25_03_P.L1_Value + u0_tmp)) * Robot_2DOF_25_03_P.m2_Value +
    Robot_2DOF_25_03_P.m1_Value * Robot_2DOF_25_03_P.L1_Value *
    Robot_2DOF_25_03_P.L1_Value;
  u0_tmp_1 = A_0 * Robot_2DOF_25_03_B.DiscreteTimeIntegrator[1];
  A_0 *= Robot_2DOF_25_03_B.DiscreteTimeIntegrator[0] +
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator[1];
  u0_tmp_2 = (Robot_2DOF_25_03_P.m1_Value + Robot_2DOF_25_03_P.m2_Value) *
    Robot_2DOF_25_03_P.g_Value * Robot_2DOF_25_03_P.L1_Value * rtb_PEE_idx_0 +
    u0_tmp_0;

  /* Saturate: '<Root>/Driver' incorporates:
   *  MATLAB Function: '<Root>/SMC control'
   */
  u0 = ((((rtb_Clock * B_0 + s * B_1) + (u0_tmp_1 * tmp_1 + A_0 * tmp_2)) +
         u0_tmp_2) - (18.0 * Robot_2DOF_25_03_B.s[0] + 0.0 *
                      Robot_2DOF_25_03_B.s[1])) - (0.1 * t + 0.0 * tmp_3);
  if (u0 > Robot_2DOF_25_03_P.Driver_UpperSat) {
    /* Saturate: '<Root>/Driver' */
    Robot_2DOF_25_03_B.Driver[0] = Robot_2DOF_25_03_P.Driver_UpperSat;
  } else if (u0 < Robot_2DOF_25_03_P.Driver_LowerSat) {
    /* Saturate: '<Root>/Driver' */
    Robot_2DOF_25_03_B.Driver[0] = Robot_2DOF_25_03_P.Driver_LowerSat;
  } else {
    /* Saturate: '<Root>/Driver' */
    Robot_2DOF_25_03_B.Driver[0] = u0;
  }

  /* MATLAB Function: '<Root>/SMC control' incorporates:
   *  Constant: '<Root>/L1'
   *  Constant: '<Root>/L2'
   *  Constant: '<Root>/m2'
   *  MATLAB Function: '<Root>/Dynnamic'
   */
  u0_tmp *= Robot_2DOF_25_03_P.m2_Value;
  R = Robot_2DOF_25_03_P.m2_Value * Robot_2DOF_25_03_P.L1_Value *
    Robot_2DOF_25_03_P.L2_Value * R * Robot_2DOF_25_03_B.DiscreteTimeIntegrator
    [0];

  /* Saturate: '<Root>/Driver' incorporates:
   *  MATLAB Function: '<Root>/SMC control'
   */
  u0 = ((((s * B_0 + u0_tmp * B_1) + (R * tmp_1 + 0.0 * tmp_2)) + u0_tmp_0) -
        (0.0 * Robot_2DOF_25_03_B.s[0] + 15.0 * Robot_2DOF_25_03_B.s[1])) - (0.0
    * t + 0.1 * tmp_3);
  if (u0 > Robot_2DOF_25_03_P.Driver_UpperSat) {
    /* Saturate: '<Root>/Driver' */
    Robot_2DOF_25_03_B.Driver[1] = Robot_2DOF_25_03_P.Driver_UpperSat;
  } else if (u0 < Robot_2DOF_25_03_P.Driver_LowerSat) {
    /* Saturate: '<Root>/Driver' */
    Robot_2DOF_25_03_B.Driver[1] = Robot_2DOF_25_03_P.Driver_LowerSat;
  } else {
    /* Saturate: '<Root>/Driver' */
    Robot_2DOF_25_03_B.Driver[1] = u0;
  }

  /* Scope: '<Root>/Control Signal' */
  {
    StructLogVar *svar = (StructLogVar *)
      Robot_2DOF_25_03_DW.ControlSignal_PWORK.LoggedData;
    LogVar *var = svar->signals.values;

    /* time */
    {
      double locTime = (((Robot_2DOF_25_03_M->Timing.clockTick1+
                          Robot_2DOF_25_03_M->Timing.clockTickH1* 4294967296.0))
                        * 0.001)
        ;
      rt_UpdateLogVar((LogVar *)svar->time, &locTime, 0);
    }

    /* signals */
    {
      real_T up0[2];
      up0[0] = Robot_2DOF_25_03_B.Driver[0];
      up0[1] = Robot_2DOF_25_03_B.Driver[1];
      rt_UpdateLogVar((LogVar *)var, up0, 0);
    }
  }

  /* MATLAB Function: '<Root>/Forward Kinematic' incorporates:
   *  MATLAB Function: '<Root>/Dynnamic'
   */
  t = sin(Robot_2DOF_25_03_B.DiscreteTimeIntegrator1[0]);
  scale_tmp = sin(scale_tmp);
  Robot_2DOF_25_03_B.X[0] = 0.4 * rtb_PEE_idx_1 + 0.5 * rtb_PEE_idx_0;
  Robot_2DOF_25_03_B.X[1] = 0.4 * scale_tmp + 0.5 * t;

  /* MATLAB Function: '<Root>/Interaction Environment' incorporates:
   *  Constant: '<Root>/Constant1'
   */
  tmp_3 = Robot_2DOF_25_03_B.X[0] - Robot_2DOF_25_03_P.Constant1_Value[0];
  B_1 = Robot_2DOF_25_03_B.X[1] - Robot_2DOF_25_03_P.Constant1_Value[1];
  B_0 = 5000.0 * tmp_3 + 0.0 * B_1;
  B_1 = 0.0 * tmp_3 + 5000.0 * B_1;
  if ((Robot_2DOF_25_03_B.X[0] > Robot_2DOF_25_03_P.Constant1_Value[0]) &&
      (Robot_2DOF_25_03_B.X[1] > Robot_2DOF_25_03_P.Constant1_Value[1])) {
    Robot_2DOF_25_03_B.fe[0] = 0.0;
    Robot_2DOF_25_03_B.fe[1] = 0.0;
  } else if ((Robot_2DOF_25_03_B.X[0] > Robot_2DOF_25_03_P.Constant1_Value[0]) &&
             (Robot_2DOF_25_03_B.X[1] < Robot_2DOF_25_03_P.Constant1_Value[1]))
  {
    Robot_2DOF_25_03_B.fe[0] = 0.0;
    Robot_2DOF_25_03_B.fe[1] = B_1;
  } else if ((Robot_2DOF_25_03_B.X[0] < Robot_2DOF_25_03_P.Constant1_Value[0]) &&
             (Robot_2DOF_25_03_B.X[1] > Robot_2DOF_25_03_P.Constant1_Value[1]))
  {
    Robot_2DOF_25_03_B.fe[0] = B_0;
    Robot_2DOF_25_03_B.fe[1] = 0.0;
  } else {
    Robot_2DOF_25_03_B.fe[0] = B_0;
    Robot_2DOF_25_03_B.fe[1] = B_1;
  }

  /* End of MATLAB Function: '<Root>/Interaction Environment' */

  /* FromWorkspace: '<S10>/FromWs' */
  {
    real_T *pDataValues = (real_T *) Robot_2DOF_25_03_DW.FromWs_PWORK.DataPtr;
    real_T *pTimeValues = (real_T *) Robot_2DOF_25_03_DW.FromWs_PWORK.TimePtr;
    int_T currTimeIndex = Robot_2DOF_25_03_DW.FromWs_IWORK.PrevIndex;
    real_T t = Robot_2DOF_25_03_M->Timing.t[0];

    /* Get index */
    if (t <= pTimeValues[0]) {
      currTimeIndex = 0;
    } else if (t >= pTimeValues[7]) {
      currTimeIndex = 6;
    } else {
      if (t < pTimeValues[currTimeIndex]) {
        while (t < pTimeValues[currTimeIndex]) {
          currTimeIndex--;
        }
      } else {
        while (t >= pTimeValues[currTimeIndex + 1]) {
          currTimeIndex++;
        }
      }
    }

    Robot_2DOF_25_03_DW.FromWs_IWORK.PrevIndex = currTimeIndex;

    /* Post output */
    {
      real_T t1 = pTimeValues[currTimeIndex];
      real_T t2 = pTimeValues[currTimeIndex + 1];
      if (t1 == t2) {
        if (t < t1) {
          {
            int_T elIdx;
            for (elIdx = 0; elIdx < 2; ++elIdx) {
              (&rtb_FromWs[0])[elIdx] = pDataValues[currTimeIndex];
              pDataValues += 8;
            }
          }
        } else {
          {
            int_T elIdx;
            for (elIdx = 0; elIdx < 2; ++elIdx) {
              (&rtb_FromWs[0])[elIdx] = pDataValues[currTimeIndex + 1];
              pDataValues += 8;
            }
          }
        }
      } else {
        real_T f1 = (t2 - t) / (t2 - t1);
        real_T f2 = 1.0 - f1;
        real_T d1;
        real_T d2;
        int_T TimeIndex = currTimeIndex;

        {
          int_T elIdx;
          for (elIdx = 0; elIdx < 2; ++elIdx) {
            d1 = pDataValues[TimeIndex];
            d2 = pDataValues[TimeIndex + 1];
            (&rtb_FromWs[0])[elIdx] = (real_T) rtInterpolate(d1, d2, f1, f2);
            pDataValues += 8;
          }
        }
      }
    }
  }

  /* MATLAB Function: '<Root>/MATLAB Function' incorporates:
   *  Constant: '<Root>/Constant1'
   */
  if ((Robot_2DOF_25_03_B.X[0] > Robot_2DOF_25_03_P.Constant1_Value[0]) &&
      (Robot_2DOF_25_03_B.X[1] > Robot_2DOF_25_03_P.Constant1_Value[1])) {
    Robot_2DOF_25_03_B.Fd[0] = 0.0;
    Robot_2DOF_25_03_B.Fd[1] = 0.0;
  } else if ((Robot_2DOF_25_03_B.X[0] > Robot_2DOF_25_03_P.Constant1_Value[0]) &&
             (Robot_2DOF_25_03_B.X[1] < Robot_2DOF_25_03_P.Constant1_Value[1]))
  {
    Robot_2DOF_25_03_B.Fd[0] = 0.0;
    Robot_2DOF_25_03_B.Fd[1] = rtb_FromWs[1];
  } else if ((Robot_2DOF_25_03_B.X[0] < Robot_2DOF_25_03_P.Constant1_Value[0]) &&
             (Robot_2DOF_25_03_B.X[1] > Robot_2DOF_25_03_P.Constant1_Value[1]))
  {
    Robot_2DOF_25_03_B.Fd[0] = rtb_FromWs[0];
    Robot_2DOF_25_03_B.Fd[1] = 0.0;
  } else {
    Robot_2DOF_25_03_B.Fd[0] = rtb_FromWs[0];
    Robot_2DOF_25_03_B.Fd[1] = rtb_FromWs[1];
  }

  /* End of MATLAB Function: '<Root>/MATLAB Function' */
  /* Scope: '<Root>/Sliding Surface' */
  {
    StructLogVar *svar = (StructLogVar *)
      Robot_2DOF_25_03_DW.SlidingSurface_PWORK.LoggedData;
    LogVar *var = svar->signals.values;

    /* time */
    {
      double locTime = (((Robot_2DOF_25_03_M->Timing.clockTick1+
                          Robot_2DOF_25_03_M->Timing.clockTickH1* 4294967296.0))
                        * 0.001)
        ;
      rt_UpdateLogVar((LogVar *)svar->time, &locTime, 0);
    }

    /* signals */
    {
      real_T up0[2];
      up0[0] = Robot_2DOF_25_03_B.s[0];
      up0[1] = Robot_2DOF_25_03_B.s[1];
      rt_UpdateLogVar((LogVar *)var, up0, 0);
    }
  }

  /* MATLAB Function: '<Root>/Dynnamic' */
  s_tmp[0] = rtb_Clock;
  s_tmp[2] = s;
  s_tmp[1] = s;
  s_tmp[3] = u0_tmp;

  /* DiscreteIntegrator: '<Root>/Discrete-Time Integrator2' */
  Robot_2DOF_25_03_B.DiscreteTimeIntegrator2[0] =
    Robot_2DOF_25_03_DW.DiscreteTimeIntegrator2_DSTATE[0];

  /* DiscreteIntegrator: '<Root>/Discrete-Time Integrator3' */
  Robot_2DOF_25_03_B.DiscreteTimeIntegrator3[0] =
    Robot_2DOF_25_03_DW.DiscreteTimeIntegrator3_DSTATE[0];

  /* MATLAB Function: '<Root>/Dynnamic' incorporates:
   *  Constant: '<Root>/Fc'
   *  Constant: '<Root>/Fv'
   *  Constant: '<Root>/L1'
   *  Constant: '<Root>/L2'
   *  Saturate: '<Root>/Driver'
   */
  if (rtIsNaN(Robot_2DOF_25_03_B.DiscreteTimeIntegrator[0])) {
    B_1 = (rtNaN);
  } else if (Robot_2DOF_25_03_B.DiscreteTimeIntegrator[0] < 0.0) {
    B_1 = -1.0;
  } else {
    B_1 = (Robot_2DOF_25_03_B.DiscreteTimeIntegrator[0] > 0.0);
  }

  rtb_PEE_idx_1 *= Robot_2DOF_25_03_P.L2_Value;
  B[0] = ((Robot_2DOF_25_03_B.Driver[0] - (u0_tmp_1 *
            Robot_2DOF_25_03_B.DiscreteTimeIntegrator[0] + A_0 *
            Robot_2DOF_25_03_B.DiscreteTimeIntegrator[1])) - u0_tmp_2) -
    (((-Robot_2DOF_25_03_P.L1_Value * t - Robot_2DOF_25_03_P.L2_Value *
       scale_tmp) * Robot_2DOF_25_03_B.fe[0] + (Robot_2DOF_25_03_P.L1_Value *
       rtb_PEE_idx_0 + rtb_PEE_idx_1) * Robot_2DOF_25_03_B.fe[1]) +
     (Robot_2DOF_25_03_P.Fv_Value * Robot_2DOF_25_03_B.DiscreteTimeIntegrator[0]
      + Robot_2DOF_25_03_P.Fc_Value * B_1));

  /* DiscreteIntegrator: '<Root>/Discrete-Time Integrator2' */
  Robot_2DOF_25_03_B.DiscreteTimeIntegrator2[1] =
    Robot_2DOF_25_03_DW.DiscreteTimeIntegrator2_DSTATE[1];

  /* DiscreteIntegrator: '<Root>/Discrete-Time Integrator3' */
  Robot_2DOF_25_03_B.DiscreteTimeIntegrator3[1] =
    Robot_2DOF_25_03_DW.DiscreteTimeIntegrator3_DSTATE[1];

  /* MATLAB Function: '<Root>/Dynnamic' incorporates:
   *  Constant: '<Root>/Fc'
   *  Constant: '<Root>/Fv'
   *  Constant: '<Root>/L2'
   *  Saturate: '<Root>/Driver'
   */
  if (rtIsNaN(Robot_2DOF_25_03_B.DiscreteTimeIntegrator[1])) {
    B_1 = (rtNaN);
  } else if (Robot_2DOF_25_03_B.DiscreteTimeIntegrator[1] < 0.0) {
    B_1 = -1.0;
  } else {
    B_1 = (Robot_2DOF_25_03_B.DiscreteTimeIntegrator[1] > 0.0);
  }

  B[1] = ((Robot_2DOF_25_03_B.Driver[1] - (R *
            Robot_2DOF_25_03_B.DiscreteTimeIntegrator[0] + 0.0 *
            Robot_2DOF_25_03_B.DiscreteTimeIntegrator[1])) - u0_tmp_0) -
    ((-Robot_2DOF_25_03_P.L2_Value * scale_tmp * Robot_2DOF_25_03_B.fe[0] +
      rtb_PEE_idx_1 * Robot_2DOF_25_03_B.fe[1]) + (Robot_2DOF_25_03_P.Fv_Value *
      Robot_2DOF_25_03_B.DiscreteTimeIntegrator[1] + Robot_2DOF_25_03_P.Fc_Value
      * B_1));
  if (fabs(s) > fabs(rtb_Clock)) {
    r1 = 1;
    r2 = 0;
  } else {
    r1 = 0;
    r2 = 1;
  }

  rtb_Clock = s_tmp[r2] / s_tmp[r1];
  rtb_PEE_idx_0 = s_tmp[r1 + 2];
  rtb_PEE_idx_1 = (B[r2] - B[r1] * rtb_Clock) / (s_tmp[r2 + 2] - rtb_PEE_idx_0 *
    rtb_Clock);
  Robot_2DOF_25_03_B.the_2dot[0] = (B[r1] - rtb_PEE_idx_0 * rtb_PEE_idx_1) /
    s_tmp[r1];

  /* MATLAB Function: '<Root>/Impedance Control ' */
  Robot_2DOF_25_03_B.ef[0] = Robot_2DOF_25_03_B.fe[0] - Robot_2DOF_25_03_B.Fd[0];

  /* MATLAB Function: '<Root>/Dynnamic' */
  Robot_2DOF_25_03_B.the_2dot[1] = rtb_PEE_idx_1;

  /* MATLAB Function: '<Root>/Impedance Control ' */
  Robot_2DOF_25_03_B.ef[1] = Robot_2DOF_25_03_B.fe[1] - Robot_2DOF_25_03_B.Fd[1];
  rtb_PEE_idx_0 = (((6.0 * Robot_2DOF_25_03_B.ef[0] + 0.0 *
                     Robot_2DOF_25_03_B.ef[1]) + (20.0 *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator3[0] + 0.0 *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator3[1])) - (100.0 *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator2[0] + 0.0 *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator2[1])) - (800.0 *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator4[0] + 0.0 *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator4[1]);
  rtb_PEE_idx_1 = (((0.0 * Robot_2DOF_25_03_B.ef[0] + 6.0 *
                     Robot_2DOF_25_03_B.ef[1]) + (0.0 *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator3[0] + 20.0 *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator3[1])) - (0.0 *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator2[0] + 100.0 *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator2[1])) - (0.0 *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator4[0] + 800.0 *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator4[1]);
  Robot_2DOF_25_03_B.deltaX_2d[0] = 0.1 * rtb_PEE_idx_0 + -0.0 * rtb_PEE_idx_1;
  Robot_2DOF_25_03_B.deltaX_2d[1] = -0.0 * rtb_PEE_idx_0 + 0.1 * rtb_PEE_idx_1;

  /* Matfile logging */
  rt_UpdateTXYLogVars(Robot_2DOF_25_03_M->rtwLogInfo,
                      (Robot_2DOF_25_03_M->Timing.t));

  /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator4' incorporates:
   *  DiscreteIntegrator: '<Root>/Discrete-Time Integrator2'
   */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator4_DSTATE[0] +=
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator4_gainval *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator2[0];

  /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator1' incorporates:
   *  DiscreteIntegrator: '<Root>/Discrete-Time Integrator'
   */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator1_DSTATE[0] +=
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator1_gainval *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator[0];

  /* Update for UnitDelay: '<S1>/UD' incorporates:
   *  SampleTimeMath: '<S1>/TSamp'
   *
   * About '<S1>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  Robot_2DOF_25_03_DW.UD_DSTATE[0] = rtb_TSamp[0];

  /* Update for UnitDelay: '<S2>/UD' incorporates:
   *  SampleTimeMath: '<S2>/TSamp'
   *
   * About '<S2>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  Robot_2DOF_25_03_DW.UD_DSTATE_f[0] = rtb_TSamp_e[0];

  /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator_DSTATE[0] +=
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator_gainval *
    Robot_2DOF_25_03_B.the_2dot[0];

  /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator2' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator2_DSTATE[0] +=
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator2_gainval *
    Robot_2DOF_25_03_B.deltaX_2d[0];

  /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator3' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator3_DSTATE[0] +=
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator3_gainval * Robot_2DOF_25_03_B.ef[0];

  /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator4' incorporates:
   *  DiscreteIntegrator: '<Root>/Discrete-Time Integrator2'
   */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator4_DSTATE[1] +=
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator4_gainval *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator2[1];

  /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator1' incorporates:
   *  DiscreteIntegrator: '<Root>/Discrete-Time Integrator'
   */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator1_DSTATE[1] +=
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator1_gainval *
    Robot_2DOF_25_03_B.DiscreteTimeIntegrator[1];

  /* Update for UnitDelay: '<S1>/UD' incorporates:
   *  SampleTimeMath: '<S1>/TSamp'
   *
   * About '<S1>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  Robot_2DOF_25_03_DW.UD_DSTATE[1] = rtb_TSamp[1];

  /* Update for UnitDelay: '<S2>/UD' incorporates:
   *  SampleTimeMath: '<S2>/TSamp'
   *
   * About '<S2>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  Robot_2DOF_25_03_DW.UD_DSTATE_f[1] = rtb_TSamp_e[1];

  /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator_DSTATE[1] +=
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator_gainval *
    Robot_2DOF_25_03_B.the_2dot[1];

  /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator2' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator2_DSTATE[1] +=
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator2_gainval *
    Robot_2DOF_25_03_B.deltaX_2d[1];

  /* Update for DiscreteIntegrator: '<Root>/Discrete-Time Integrator3' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator3_DSTATE[1] +=
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator3_gainval * Robot_2DOF_25_03_B.ef[1];

  /* signal main to stop simulation */
  {                                    /* Sample time: [0.0s, 0.0s] */
    if ((rtmGetTFinal(Robot_2DOF_25_03_M)!=-1) &&
        !((rtmGetTFinal(Robot_2DOF_25_03_M)-Robot_2DOF_25_03_M->Timing.t[0]) >
          Robot_2DOF_25_03_M->Timing.t[0] * (DBL_EPSILON))) {
      rtmSetErrorStatus(Robot_2DOF_25_03_M, "Simulation finished");
    }
  }

  /* Update absolute time for base rate */
  /* The "clockTick0" counts the number of times the code of this task has
   * been executed. The absolute time is the multiplication of "clockTick0"
   * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
   * overflow during the application lifespan selected.
   * Timer of this task consists of two 32 bit unsigned integers.
   * The two integers represent the low bits Timing.clockTick0 and the high bits
   * Timing.clockTickH0. When the low bit overflows to 0, the high bits increment.
   */
  if (!(++Robot_2DOF_25_03_M->Timing.clockTick0)) {
    ++Robot_2DOF_25_03_M->Timing.clockTickH0;
  }

  Robot_2DOF_25_03_M->Timing.t[0] = Robot_2DOF_25_03_M->Timing.clockTick0 *
    Robot_2DOF_25_03_M->Timing.stepSize0 +
    Robot_2DOF_25_03_M->Timing.clockTickH0 *
    Robot_2DOF_25_03_M->Timing.stepSize0 * 4294967296.0;

  {
    /* Update absolute timer for sample time: [0.001s, 0.0s] */
    /* The "clockTick1" counts the number of times the code of this task has
     * been executed. The resolution of this integer timer is 0.001, which is the step size
     * of the task. Size of "clockTick1" ensures timer will not overflow during the
     * application lifespan selected.
     * Timer of this task consists of two 32 bit unsigned integers.
     * The two integers represent the low bits Timing.clockTick1 and the high bits
     * Timing.clockTickH1. When the low bit overflows to 0, the high bits increment.
     */
    Robot_2DOF_25_03_M->Timing.clockTick1++;
    if (!Robot_2DOF_25_03_M->Timing.clockTick1) {
      Robot_2DOF_25_03_M->Timing.clockTickH1++;
    }
  }
}

/* Model initialize function */
void Robot_2DOF_25_03_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* initialize real-time model */
  (void) memset((void *)Robot_2DOF_25_03_M, 0,
                sizeof(RT_MODEL_Robot_2DOF_25_03_T));

  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&Robot_2DOF_25_03_M->solverInfo,
                          &Robot_2DOF_25_03_M->Timing.simTimeStep);
    rtsiSetTPtr(&Robot_2DOF_25_03_M->solverInfo, &rtmGetTPtr(Robot_2DOF_25_03_M));
    rtsiSetStepSizePtr(&Robot_2DOF_25_03_M->solverInfo,
                       &Robot_2DOF_25_03_M->Timing.stepSize0);
    rtsiSetErrorStatusPtr(&Robot_2DOF_25_03_M->solverInfo, (&rtmGetErrorStatus
      (Robot_2DOF_25_03_M)));
    rtsiSetRTModelPtr(&Robot_2DOF_25_03_M->solverInfo, Robot_2DOF_25_03_M);
  }

  rtsiSetSimTimeStep(&Robot_2DOF_25_03_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&Robot_2DOF_25_03_M->solverInfo, false);
  rtsiSetSolverName(&Robot_2DOF_25_03_M->solverInfo,"FixedStepDiscrete");
  rtmSetTPtr(Robot_2DOF_25_03_M, &Robot_2DOF_25_03_M->Timing.tArray[0]);
  rtmSetTFinal(Robot_2DOF_25_03_M, 10.0);
  Robot_2DOF_25_03_M->Timing.stepSize0 = 0.001;

  /* Setup for data logging */
  {
    static RTWLogInfo rt_DataLoggingInfo;
    rt_DataLoggingInfo.loggingInterval = (NULL);
    Robot_2DOF_25_03_M->rtwLogInfo = &rt_DataLoggingInfo;
  }

  /* Setup for data logging */
  {
    rtliSetLogXSignalInfo(Robot_2DOF_25_03_M->rtwLogInfo, (NULL));
    rtliSetLogXSignalPtrs(Robot_2DOF_25_03_M->rtwLogInfo, (NULL));
    rtliSetLogT(Robot_2DOF_25_03_M->rtwLogInfo, "tout");
    rtliSetLogX(Robot_2DOF_25_03_M->rtwLogInfo, "");
    rtliSetLogXFinal(Robot_2DOF_25_03_M->rtwLogInfo, "");
    rtliSetLogVarNameModifier(Robot_2DOF_25_03_M->rtwLogInfo, "rt_");
    rtliSetLogFormat(Robot_2DOF_25_03_M->rtwLogInfo, 4);
    rtliSetLogMaxRows(Robot_2DOF_25_03_M->rtwLogInfo, 0);
    rtliSetLogDecimation(Robot_2DOF_25_03_M->rtwLogInfo, 1);
    rtliSetLogY(Robot_2DOF_25_03_M->rtwLogInfo, "");
    rtliSetLogYSignalInfo(Robot_2DOF_25_03_M->rtwLogInfo, (NULL));
    rtliSetLogYSignalPtrs(Robot_2DOF_25_03_M->rtwLogInfo, (NULL));
  }

  /* block I/O */
  (void) memset(((void *) &Robot_2DOF_25_03_B), 0,
                sizeof(B_Robot_2DOF_25_03_T));

  /* states (dwork) */
  (void) memset((void *)&Robot_2DOF_25_03_DW, 0,
                sizeof(DW_Robot_2DOF_25_03_T));

  /* Matfile logging */
  rt_StartDataLoggingWithStartTime(Robot_2DOF_25_03_M->rtwLogInfo, 0.0,
    rtmGetTFinal(Robot_2DOF_25_03_M), Robot_2DOF_25_03_M->Timing.stepSize0,
    (&rtmGetErrorStatus(Robot_2DOF_25_03_M)));

  /* SetupRuntimeResources for Scope: '<Root>/ theta1' */
  {
    RTWLogSignalInfo rt_ScopeSignalInfo;
    static int_T rt_ScopeSignalWidths[] = { 2, 2 };

    static int_T rt_ScopeSignalNumDimensions[] = { 1, 1 };

    static int_T rt_ScopeSignalDimensions[] = { 2, 2 };

    static void *rt_ScopeCurrSigDims[] = { (NULL), (NULL) };

    static int_T rt_ScopeCurrSigDimsSize[] = { 4, 4 };

    static const char_T *rt_ScopeSignalLabels[] = { "",
      "" };

    static char_T rt_ScopeSignalTitles[] = "";
    static int_T rt_ScopeSignalTitleLengths[] = { 0, 0 };

    static boolean_T rt_ScopeSignalIsVarDims[] = { 0, 0 };

    static int_T rt_ScopeSignalPlotStyles[] = { 0, 0, 0, 0 };

    BuiltInDTypeId dTypes[2] = { SS_DOUBLE, SS_DOUBLE };

    static char_T rt_ScopeBlockName[] = "Robot_2DOF_25_03/ theta1";
    static int_T rt_ScopeFrameData[] = { 0, 0 };

    static RTWPreprocessingFcnPtr rt_ScopeSignalLoggingPreprocessingFcnPtrs[] =
      {
      (NULL), (NULL)
    };

    rt_ScopeSignalInfo.numSignals = 2;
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
    Robot_2DOF_25_03_DW.theta1_PWORK.LoggedData[0] = rt_CreateStructLogVar(
      Robot_2DOF_25_03_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(Robot_2DOF_25_03_M),
      Robot_2DOF_25_03_M->Timing.stepSize0,
      (&rtmGetErrorStatus(Robot_2DOF_25_03_M)),
      "ScopeData",
      1,
      0,
      1,
      0.001,
      &rt_ScopeSignalInfo,
      rt_ScopeBlockName);
    if (Robot_2DOF_25_03_DW.theta1_PWORK.LoggedData[0] == (NULL))
      return;
  }

  /* SetupRuntimeResources for Scope: '<Root>/Control Signal' */
  {
    RTWLogSignalInfo rt_ScopeSignalInfo;
    static int_T rt_ScopeSignalWidths[] = { 2 };

    static int_T rt_ScopeSignalNumDimensions[] = { 2 };

    static int_T rt_ScopeSignalDimensions[] = { 2, 1 };

    static void *rt_ScopeCurrSigDims[] = { (NULL), (NULL) };

    static int_T rt_ScopeCurrSigDimsSize[] = { 4, 4 };

    static const char_T *rt_ScopeSignalLabels[] = { "" };

    static char_T rt_ScopeSignalTitles[] = "";
    static int_T rt_ScopeSignalTitleLengths[] = { 0 };

    static boolean_T rt_ScopeSignalIsVarDims[] = { 0 };

    static int_T rt_ScopeSignalPlotStyles[] = { 0, 0 };

    BuiltInDTypeId dTypes[1] = { SS_DOUBLE };

    static char_T rt_ScopeBlockName[] = "Robot_2DOF_25_03/Control Signal";
    static int_T rt_ScopeFrameData[] = { 0 };

    static RTWPreprocessingFcnPtr rt_ScopeSignalLoggingPreprocessingFcnPtrs[] =
      {
      (NULL), (NULL)
    };

    rt_ScopeSignalInfo.numSignals = 1;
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
    Robot_2DOF_25_03_DW.ControlSignal_PWORK.LoggedData = rt_CreateStructLogVar(
      Robot_2DOF_25_03_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(Robot_2DOF_25_03_M),
      Robot_2DOF_25_03_M->Timing.stepSize0,
      (&rtmGetErrorStatus(Robot_2DOF_25_03_M)),
      "ScopeData1",
      1,
      0,
      1,
      0.001,
      &rt_ScopeSignalInfo,
      rt_ScopeBlockName);
    if (Robot_2DOF_25_03_DW.ControlSignal_PWORK.LoggedData == (NULL))
      return;
  }

  /* SetupRuntimeResources for Scope: '<Root>/Sliding Surface' */
  {
    RTWLogSignalInfo rt_ScopeSignalInfo;
    static int_T rt_ScopeSignalWidths[] = { 2 };

    static int_T rt_ScopeSignalNumDimensions[] = { 2 };

    static int_T rt_ScopeSignalDimensions[] = { 2, 1 };

    static void *rt_ScopeCurrSigDims[] = { (NULL), (NULL) };

    static int_T rt_ScopeCurrSigDimsSize[] = { 4, 4 };

    static const char_T *rt_ScopeSignalLabels[] = { "" };

    static char_T rt_ScopeSignalTitles[] = "";
    static int_T rt_ScopeSignalTitleLengths[] = { 0 };

    static boolean_T rt_ScopeSignalIsVarDims[] = { 0 };

    static int_T rt_ScopeSignalPlotStyles[] = { 0, 0 };

    BuiltInDTypeId dTypes[1] = { SS_DOUBLE };

    static char_T rt_ScopeBlockName[] = "Robot_2DOF_25_03/Sliding Surface";
    static int_T rt_ScopeFrameData[] = { 0 };

    static RTWPreprocessingFcnPtr rt_ScopeSignalLoggingPreprocessingFcnPtrs[] =
      {
      (NULL), (NULL)
    };

    rt_ScopeSignalInfo.numSignals = 1;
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
    Robot_2DOF_25_03_DW.SlidingSurface_PWORK.LoggedData = rt_CreateStructLogVar(
      Robot_2DOF_25_03_M->rtwLogInfo,
      0.0,
      rtmGetTFinal(Robot_2DOF_25_03_M),
      Robot_2DOF_25_03_M->Timing.stepSize0,
      (&rtmGetErrorStatus(Robot_2DOF_25_03_M)),
      "ScopeData2",
      1,
      0,
      1,
      0.001,
      &rt_ScopeSignalInfo,
      rt_ScopeBlockName);
    if (Robot_2DOF_25_03_DW.SlidingSurface_PWORK.LoggedData == (NULL))
      return;
  }

  /* Start for FromWorkspace: '<S10>/FromWs' */
  {
    static real_T pTimeValues0[] = { 0.0, 3.0, 4.0, 8.0, 8.7000000000000011,
      12.0, 16.0, 20.0 } ;

    static real_T pDataValues0[] = { 0.0, 0.0, -0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
      0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0 } ;

    Robot_2DOF_25_03_DW.FromWs_PWORK.TimePtr = (void *) pTimeValues0;
    Robot_2DOF_25_03_DW.FromWs_PWORK.DataPtr = (void *) pDataValues0;
    Robot_2DOF_25_03_DW.FromWs_IWORK.PrevIndex = 0;
  }

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator4' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator4_DSTATE[0] =
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator4_IC[0];

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator1' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator1_DSTATE[0] =
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator1_IC[0];

  /* InitializeConditions for UnitDelay: '<S1>/UD' */
  Robot_2DOF_25_03_DW.UD_DSTATE[0] =
    Robot_2DOF_25_03_P.DiscreteDerivative_ICPrevScaled;

  /* InitializeConditions for UnitDelay: '<S2>/UD' */
  Robot_2DOF_25_03_DW.UD_DSTATE_f[0] =
    Robot_2DOF_25_03_P.DiscreteDerivative1_ICPrevScale;

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator_DSTATE[0] =
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator_IC[0];

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator2' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator2_DSTATE[0] =
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator2_IC[0];

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator3' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator3_DSTATE[0] =
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator3_IC[0];

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator4' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator4_DSTATE[1] =
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator4_IC[1];

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator1' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator1_DSTATE[1] =
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator1_IC[1];

  /* InitializeConditions for UnitDelay: '<S1>/UD' */
  Robot_2DOF_25_03_DW.UD_DSTATE[1] =
    Robot_2DOF_25_03_P.DiscreteDerivative_ICPrevScaled;

  /* InitializeConditions for UnitDelay: '<S2>/UD' */
  Robot_2DOF_25_03_DW.UD_DSTATE_f[1] =
    Robot_2DOF_25_03_P.DiscreteDerivative1_ICPrevScale;

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator_DSTATE[1] =
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator_IC[1];

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator2' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator2_DSTATE[1] =
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator2_IC[1];

  /* InitializeConditions for DiscreteIntegrator: '<Root>/Discrete-Time Integrator3' */
  Robot_2DOF_25_03_DW.DiscreteTimeIntegrator3_DSTATE[1] =
    Robot_2DOF_25_03_P.DiscreteTimeIntegrator3_IC[1];
}

/* Model terminate function */
void Robot_2DOF_25_03_terminate(void)
{
  /* (no terminate code required) */
}
