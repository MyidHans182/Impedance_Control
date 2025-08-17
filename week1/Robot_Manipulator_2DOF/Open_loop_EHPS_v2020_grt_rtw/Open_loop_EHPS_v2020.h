/*
 * Open_loop_EHPS_v2020.h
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

#ifndef RTW_HEADER_Open_loop_EHPS_v2020_h_
#define RTW_HEADER_Open_loop_EHPS_v2020_h_
#ifndef Open_loop_EHPS_v2020_COMMON_INCLUDES_
#define Open_loop_EHPS_v2020_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_logging.h"
#endif                               /* Open_loop_EHPS_v2020_COMMON_INCLUDES_ */

#include "Open_loop_EHPS_v2020_types.h"
#include "rt_nonfinite.h"
#include <stddef.h>
#include "rtGetInf.h"
#include "rtGetNaN.h"
#include <float.h>
#include <string.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetContStateDisabled
#define rtmGetContStateDisabled(rtm)   ((rtm)->contStateDisabled)
#endif

#ifndef rtmSetContStateDisabled
#define rtmSetContStateDisabled(rtm, val) ((rtm)->contStateDisabled = (val))
#endif

#ifndef rtmGetContStates
#define rtmGetContStates(rtm)          ((rtm)->contStates)
#endif

#ifndef rtmSetContStates
#define rtmSetContStates(rtm, val)     ((rtm)->contStates = (val))
#endif

#ifndef rtmGetContTimeOutputInconsistentWithStateAtMajorStepFlag
#define rtmGetContTimeOutputInconsistentWithStateAtMajorStepFlag(rtm) ((rtm)->CTOutputIncnstWithState)
#endif

#ifndef rtmSetContTimeOutputInconsistentWithStateAtMajorStepFlag
#define rtmSetContTimeOutputInconsistentWithStateAtMajorStepFlag(rtm, val) ((rtm)->CTOutputIncnstWithState = (val))
#endif

#ifndef rtmGetDerivCacheNeedsReset
#define rtmGetDerivCacheNeedsReset(rtm) ((rtm)->derivCacheNeedsReset)
#endif

#ifndef rtmSetDerivCacheNeedsReset
#define rtmSetDerivCacheNeedsReset(rtm, val) ((rtm)->derivCacheNeedsReset = (val))
#endif

#ifndef rtmGetFinalTime
#define rtmGetFinalTime(rtm)           ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetIntgData
#define rtmGetIntgData(rtm)            ((rtm)->intgData)
#endif

#ifndef rtmSetIntgData
#define rtmSetIntgData(rtm, val)       ((rtm)->intgData = (val))
#endif

#ifndef rtmGetOdeF
#define rtmGetOdeF(rtm)                ((rtm)->odeF)
#endif

#ifndef rtmSetOdeF
#define rtmSetOdeF(rtm, val)           ((rtm)->odeF = (val))
#endif

#ifndef rtmGetOdeY
#define rtmGetOdeY(rtm)                ((rtm)->odeY)
#endif

#ifndef rtmSetOdeY
#define rtmSetOdeY(rtm, val)           ((rtm)->odeY = (val))
#endif

#ifndef rtmGetPeriodicContStateIndices
#define rtmGetPeriodicContStateIndices(rtm) ((rtm)->periodicContStateIndices)
#endif

#ifndef rtmSetPeriodicContStateIndices
#define rtmSetPeriodicContStateIndices(rtm, val) ((rtm)->periodicContStateIndices = (val))
#endif

#ifndef rtmGetPeriodicContStateRanges
#define rtmGetPeriodicContStateRanges(rtm) ((rtm)->periodicContStateRanges)
#endif

#ifndef rtmSetPeriodicContStateRanges
#define rtmSetPeriodicContStateRanges(rtm, val) ((rtm)->periodicContStateRanges = (val))
#endif

#ifndef rtmGetRTWLogInfo
#define rtmGetRTWLogInfo(rtm)          ((rtm)->rtwLogInfo)
#endif

#ifndef rtmGetZCCacheNeedsReset
#define rtmGetZCCacheNeedsReset(rtm)   ((rtm)->zCCacheNeedsReset)
#endif

#ifndef rtmSetZCCacheNeedsReset
#define rtmSetZCCacheNeedsReset(rtm, val) ((rtm)->zCCacheNeedsReset = (val))
#endif

#ifndef rtmGetdX
#define rtmGetdX(rtm)                  ((rtm)->derivs)
#endif

#ifndef rtmSetdX
#define rtmSetdX(rtm, val)             ((rtm)->derivs = (val))
#endif

#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmGetStopRequested
#define rtmGetStopRequested(rtm)       ((rtm)->Timing.stopRequestedFlag)
#endif

#ifndef rtmSetStopRequested
#define rtmSetStopRequested(rtm, val)  ((rtm)->Timing.stopRequestedFlag = (val))
#endif

#ifndef rtmGetStopRequestedPtr
#define rtmGetStopRequestedPtr(rtm)    (&((rtm)->Timing.stopRequestedFlag))
#endif

#ifndef rtmGetT
#define rtmGetT(rtm)                   (rtmGetTPtr((rtm))[0])
#endif

#ifndef rtmGetTFinal
#define rtmGetTFinal(rtm)              ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                ((rtm)->Timing.t)
#endif

#ifndef rtmGetTStart
#define rtmGetTStart(rtm)              ((rtm)->Timing.tStart)
#endif

/* Block signals for system '<S3>/SOED' */
typedef struct {
  real_T dz1;                          /* '<S3>/SOED' */
  real_T dz2;                          /* '<S3>/SOED' */
} B_SOED_Open_loop_EHPS_v2020_T;

/* Block signals for system '<S3>/valve-controlled' */
typedef struct {
  real_T dx1;                          /* '<S3>/valve-controlled' */
  real_T dx2;                          /* '<S3>/valve-controlled' */
  real_T dP1;                          /* '<S3>/valve-controlled' */
  real_T dP2;                          /* '<S3>/valve-controlled' */
} B_valvecontrolled_Open_loop_E_T;

/* Block signals (default storage) */
typedef struct {
  real_T Integrator;                   /* '<S4>/Integrator' */
  real_T Integrator_c;                 /* '<S3>/Integrator' */
  real_T Sum;                          /* '<Root>/Sum' */
  real_T Sum1;                         /* '<Root>/Sum1' */
  real_T ePID;                         /* '<Root>/ePID' */
  real_T Gain;                         /* '<Root>/Gain' */
  real_T UnitDelay2;                   /* '<Root>/Unit Delay2' */
  real_T UnitDelay1;                   /* '<Root>/Unit Delay1' */
  real_T Integrator2;                  /* '<S3>/Integrator2' */
  real_T Integrator3;                  /* '<S3>/Integrator3' */
  real_T u;                            /* '<S9>/Gain6' */
  real_T u_o;                          /* '<S9>/Gain7' */
  real_T u_e;                          /* '<S9>/Gain4' */
  real_T u_g;                          /* '<S9>/Gain5' */
  real_T u3;                           /* '<S9>/Gain3' */
  real_T u2;                           /* '<S9>/Gain' */
  real_T u4;                           /* '<S9>/Gain2' */
  real_T u6;                           /* '<S9>/Gain9' */
  real_T Delay27;                      /* '<S3>/Delay27' */
  real_T Delay28;                      /* '<S3>/Delay28' */
  real_T Delay29;                      /* '<S3>/Delay29' */
  real_T Integrator2_j;                /* '<S4>/Integrator2' */
  real_T Integrator3_i;                /* '<S4>/Integrator3' */
  real_T Delay27_i;                    /* '<S4>/Delay27' */
  real_T Delay28_a;                    /* '<S4>/Delay28' */
  real_T Delay29_p;                    /* '<S4>/Delay29' */
  real_T IntegralGain;                 /* '<S92>/Integral Gain' */
  real_T FilterCoefficient;            /* '<S98>/Filter Coefficient' */
  real_T u_l;                          /* '<Root>/Sine Wave' */
  real_T Gain_o;                       /* '<S8>/Gain' */
  real_T Integrator1;                  /* '<S8>/Integrator1' */
  real_T Integrator2_i;                /* '<S8>/Integrator2' */
  real_T Integrator3_h;                /* '<S8>/Integrator3' */
  real_T Delay27_n;                    /* '<S8>/Delay27' */
  real_T Delay28_e;                    /* '<S8>/Delay28' */
  real_T Delay29_m;                    /* '<S8>/Delay29' */
  real_T V01;                          /* '<S9>/MATLAB Function' */
  real_T V02;                          /* '<S9>/MATLAB Function' */
  real_T dx1;                          /* '<S8>/valve-controlled' */
  real_T dx2;                          /* '<S8>/valve-controlled' */
  real_T dP1;                          /* '<S8>/valve-controlled' */
  real_T dP2;                          /* '<S8>/valve-controlled' */
  real_T xd;                           /* '<Root>/MATLAB Function1' */
  real_T u_b;                          /* '<Root>/BSC' */
  real_T x2d;                          /* '<Root>/BSC' */
  real_T x3d;                          /* '<Root>/BSC' */
  B_SOED_Open_loop_EHPS_v2020_T sf_SOED_l;/* '<S8>/SOED' */
  B_valvecontrolled_Open_loop_E_T sf_valvecontrolled_g;/* '<S4>/valve-controlled' */
  B_SOED_Open_loop_EHPS_v2020_T sf_SOED_k;/* '<S4>/SOED' */
  B_valvecontrolled_Open_loop_E_T sf_valvecontrolled;/* '<S3>/valve-controlled' */
  B_SOED_Open_loop_EHPS_v2020_T sf_SOED;/* '<S3>/SOED' */
} B_Open_loop_EHPS_v2020_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T Integrator_DSTATE;            /* '<S45>/Integrator' */
  real_T Filter_DSTATE;                /* '<S40>/Filter' */
  real_T UnitDelay2_DSTATE;            /* '<Root>/Unit Delay2' */
  real_T UnitDelay1_DSTATE;            /* '<Root>/Unit Delay1' */
  real_T Delay27_DSTATE;               /* '<S3>/Delay27' */
  real_T Delay28_DSTATE;               /* '<S3>/Delay28' */
  real_T Delay29_DSTATE;               /* '<S3>/Delay29' */
  real_T DiscreteTimeIntegrator8_DSTATE;/* '<S3>/Discrete-Time Integrator8' */
  real_T DiscreteTimeIntegrator9_DSTATE;/* '<S3>/Discrete-Time Integrator9' */
  real_T Delay27_DSTATE_c;             /* '<S4>/Delay27' */
  real_T Delay28_DSTATE_e;             /* '<S4>/Delay28' */
  real_T Delay29_DSTATE_a;             /* '<S4>/Delay29' */
  real_T DiscreteTimeIntegrator8_DSTAT_g;/* '<S4>/Discrete-Time Integrator8' */
  real_T DiscreteTimeIntegrator9_DSTAT_d;/* '<S4>/Discrete-Time Integrator9' */
  real_T Delay27_DSTATE_i;             /* '<S8>/Delay27' */
  real_T Delay28_DSTATE_k;             /* '<S8>/Delay28' */
  real_T Delay29_DSTATE_i;             /* '<S8>/Delay29' */
  real_T DiscreteTimeIntegrator8_DSTAT_h;/* '<S8>/Discrete-Time Integrator8' */
  real_T DiscreteTimeIntegrator9_DSTA_dx;/* '<S8>/Discrete-Time Integrator9' */
  real_T TimeStampA;                   /* '<Root>/Derivative1' */
  real_T LastUAtTimeA;                 /* '<Root>/Derivative1' */
  real_T TimeStampB;                   /* '<Root>/Derivative1' */
  real_T LastUAtTimeB;                 /* '<Root>/Derivative1' */
  real_T TimeStampA_k;                 /* '<Root>/Derivative2' */
  real_T LastUAtTimeA_b;               /* '<Root>/Derivative2' */
  real_T TimeStampB_o;                 /* '<Root>/Derivative2' */
  real_T LastUAtTimeB_h;               /* '<Root>/Derivative2' */
  real_T TimeStampA_n;                 /* '<Root>/Derivative3' */
  real_T LastUAtTimeA_n;               /* '<Root>/Derivative3' */
  real_T TimeStampB_h;                 /* '<Root>/Derivative3' */
  real_T LastUAtTimeB_c;               /* '<Root>/Derivative3' */
  real_T lastSin;                      /* '<S9>/ref' */
  real_T lastCos;                      /* '<S9>/ref' */
  real_T lastSin_j;                    /* '<S9>/ref1' */
  real_T lastCos_m;                    /* '<S9>/ref1' */
  real_T lastSin_h;                    /* '<Root>/Sine Wave' */
  real_T lastCos_l;                    /* '<Root>/Sine Wave' */
  struct {
    void *LoggedData[4];
  } Observer_PWORK;                    /* '<Root>/Observer' */

  int32_T systemEnable;                /* '<S9>/ref' */
  int32_T systemEnable_b;              /* '<S9>/ref1' */
  int32_T systemEnable_k;              /* '<Root>/Sine Wave' */
} DW_Open_loop_EHPS_v2020_T;

/* Continuous states (default storage) */
typedef struct {
  real_T Integrator_CSTATE;            /* '<S4>/Integrator' */
  real_T Integrator_CSTATE_a;          /* '<S3>/Integrator' */
  real_T Integrator1_CSTATE;           /* '<S3>/Integrator1' */
  real_T Integrator2_CSTATE;           /* '<S3>/Integrator2' */
  real_T Integrator3_CSTATE;           /* '<S3>/Integrator3' */
  real_T Integrator2_CSTATE_i;         /* '<S4>/Integrator2' */
  real_T Integrator3_CSTATE_c;         /* '<S4>/Integrator3' */
  real_T Integrator1_CSTATE_a;         /* '<S4>/Integrator1' */
  real_T Filter_CSTATE;                /* '<S90>/Filter' */
  real_T Integrator_CSTATE_h;          /* '<S95>/Integrator' */
  real_T Integrator_CSTATE_f;          /* '<S8>/Integrator' */
  real_T Integrator1_CSTATE_n;         /* '<S8>/Integrator1' */
  real_T Integrator2_CSTATE_h;         /* '<S8>/Integrator2' */
  real_T Integrator3_CSTATE_l;         /* '<S8>/Integrator3' */
} X_Open_loop_EHPS_v2020_T;

/* State derivatives (default storage) */
typedef struct {
  real_T Integrator_CSTATE;            /* '<S4>/Integrator' */
  real_T Integrator_CSTATE_a;          /* '<S3>/Integrator' */
  real_T Integrator1_CSTATE;           /* '<S3>/Integrator1' */
  real_T Integrator2_CSTATE;           /* '<S3>/Integrator2' */
  real_T Integrator3_CSTATE;           /* '<S3>/Integrator3' */
  real_T Integrator2_CSTATE_i;         /* '<S4>/Integrator2' */
  real_T Integrator3_CSTATE_c;         /* '<S4>/Integrator3' */
  real_T Integrator1_CSTATE_a;         /* '<S4>/Integrator1' */
  real_T Filter_CSTATE;                /* '<S90>/Filter' */
  real_T Integrator_CSTATE_h;          /* '<S95>/Integrator' */
  real_T Integrator_CSTATE_f;          /* '<S8>/Integrator' */
  real_T Integrator1_CSTATE_n;         /* '<S8>/Integrator1' */
  real_T Integrator2_CSTATE_h;         /* '<S8>/Integrator2' */
  real_T Integrator3_CSTATE_l;         /* '<S8>/Integrator3' */
} XDot_Open_loop_EHPS_v2020_T;

/* State disabled  */
typedef struct {
  boolean_T Integrator_CSTATE;         /* '<S4>/Integrator' */
  boolean_T Integrator_CSTATE_a;       /* '<S3>/Integrator' */
  boolean_T Integrator1_CSTATE;        /* '<S3>/Integrator1' */
  boolean_T Integrator2_CSTATE;        /* '<S3>/Integrator2' */
  boolean_T Integrator3_CSTATE;        /* '<S3>/Integrator3' */
  boolean_T Integrator2_CSTATE_i;      /* '<S4>/Integrator2' */
  boolean_T Integrator3_CSTATE_c;      /* '<S4>/Integrator3' */
  boolean_T Integrator1_CSTATE_a;      /* '<S4>/Integrator1' */
  boolean_T Filter_CSTATE;             /* '<S90>/Filter' */
  boolean_T Integrator_CSTATE_h;       /* '<S95>/Integrator' */
  boolean_T Integrator_CSTATE_f;       /* '<S8>/Integrator' */
  boolean_T Integrator1_CSTATE_n;      /* '<S8>/Integrator1' */
  boolean_T Integrator2_CSTATE_h;      /* '<S8>/Integrator2' */
  boolean_T Integrator3_CSTATE_l;      /* '<S8>/Integrator3' */
} XDis_Open_loop_EHPS_v2020_T;

#ifndef ODE4_INTG
#define ODE4_INTG

/* ODE4 Integration Data */
typedef struct {
  real_T *y;                           /* output */
  real_T *f[4];                        /* derivatives */
} ODE4_IntgData;

#endif

/* Parameters (default storage) */
struct P_Open_loop_EHPS_v2020_T_ {
  real_T Ps;                           /* Variable: Ps
                                        * Referenced by:
                                        *   '<S3>/Integrator2'
                                        *   '<S3>/Integrator3'
                                        *   '<S4>/Integrator2'
                                        *   '<S4>/Integrator3'
                                        *   '<S8>/Integrator2'
                                        *   '<S8>/Integrator3'
                                        */
  real_T Pt;                           /* Variable: Pt
                                        * Referenced by:
                                        *   '<S3>/Integrator2'
                                        *   '<S3>/Integrator3'
                                        *   '<S4>/Integrator2'
                                        *   '<S4>/Integrator3'
                                        *   '<S8>/Integrator2'
                                        *   '<S8>/Integrator3'
                                        */
  real_T PIDController_D;              /* Mask Parameter: PIDController_D
                                        * Referenced by: '<S39>/Derivative Gain'
                                        */
  real_T PIDController2DOF_D;          /* Mask Parameter: PIDController2DOF_D
                                        * Referenced by: '<S89>/Derivative Gain'
                                        */
  real_T PIDController_I;              /* Mask Parameter: PIDController_I
                                        * Referenced by: '<S42>/Integral Gain'
                                        */
  real_T PIDController2DOF_I;          /* Mask Parameter: PIDController2DOF_I
                                        * Referenced by: '<S92>/Integral Gain'
                                        */
  real_T PIDController_InitialConditionF;
                              /* Mask Parameter: PIDController_InitialConditionF
                               * Referenced by: '<S40>/Filter'
                               */
  real_T PIDController2DOF_InitialCondit;
                              /* Mask Parameter: PIDController2DOF_InitialCondit
                               * Referenced by: '<S90>/Filter'
                               */
  real_T PIDController_InitialConditio_j;
                              /* Mask Parameter: PIDController_InitialConditio_j
                               * Referenced by: '<S45>/Integrator'
                               */
  real_T PIDController2DOF_InitialCond_d;
                              /* Mask Parameter: PIDController2DOF_InitialCond_d
                               * Referenced by: '<S95>/Integrator'
                               */
  real_T PIDController_N;              /* Mask Parameter: PIDController_N
                                        * Referenced by: '<S48>/Filter Coefficient'
                                        */
  real_T PIDController2DOF_N;          /* Mask Parameter: PIDController2DOF_N
                                        * Referenced by: '<S98>/Filter Coefficient'
                                        */
  real_T PIDController_P;              /* Mask Parameter: PIDController_P
                                        * Referenced by: '<S50>/Proportional Gain'
                                        */
  real_T PIDController2DOF_c;          /* Mask Parameter: PIDController2DOF_c
                                        * Referenced by: '<S111>/Setpoint Weighting (Derivative)'
                                        */
  real_T Integrator_IC;                /* Expression: 0
                                        * Referenced by: '<S4>/Integrator'
                                        */
  real_T Integrator_UpperSat;          /* Expression: 60*pi/180
                                        * Referenced by: '<S4>/Integrator'
                                        */
  real_T Integrator_LowerSat;          /* Expression: -60*pi/180
                                        * Referenced by: '<S4>/Integrator'
                                        */
  real_T Integrator_IC_k;              /* Expression: 0
                                        * Referenced by: '<S3>/Integrator'
                                        */
  real_T Integrator_gainval;           /* Computed Parameter: Integrator_gainval
                                        * Referenced by: '<S45>/Integrator'
                                        */
  real_T Filter_gainval;               /* Computed Parameter: Filter_gainval
                                        * Referenced by: '<S40>/Filter'
                                        */
  real_T Saturation3_UpperSat;         /* Expression: 300
                                        * Referenced by: '<Root>/Saturation3'
                                        */
  real_T Saturation3_LowerSat;         /* Expression: -300
                                        * Referenced by: '<Root>/Saturation3'
                                        */
  real_T Gain_Gain;                    /* Expression: 1
                                        * Referenced by: '<Root>/Gain'
                                        */
  real_T Integrator1_IC;               /* Expression: 0
                                        * Referenced by: '<S3>/Integrator1'
                                        */
  real_T UnitDelay2_InitialCondition;  /* Expression: 0
                                        * Referenced by: '<Root>/Unit Delay2'
                                        */
  real_T UnitDelay1_InitialCondition;  /* Expression: 0
                                        * Referenced by: '<Root>/Unit Delay1'
                                        */
  real_T A1_Value;                     /* Expression: 5.8442e-6
                                        * Referenced by: '<S9>/A1'
                                        */
  real_T Gain6_Gain;                   /* Expression: 1
                                        * Referenced by: '<S9>/Gain6'
                                        */
  real_T A2_Value;                     /* Expression: 5.8442e-6
                                        * Referenced by: '<S9>/A2'
                                        */
  real_T Gain7_Gain;                   /* Expression: 1
                                        * Referenced by: '<S9>/Gain7'
                                        */
  real_T L_Value;                      /* Expression: 0.5
                                        * Referenced by: '<S9>/L'
                                        */
  real_T inertiaJ_Value;               /* Expression: 0.2
                                        * Referenced by: '<S9>/inertia J'
                                        */
  real_T b1x2_Value;                   /* Expression: 10
                                        * Referenced by: '<S9>/b1*x2'
                                        */
  real_T Gain4_Gain;                   /* Expression: 1
                                        * Referenced by: '<S9>/Gain4'
                                        */
  real_T b2signx2_Value;               /* Expression: 10
                                        * Referenced by: '<S9>/b2*sign(x2)'
                                        */
  real_T Gain5_Gain;                   /* Expression: 1
                                        * Referenced by: '<S9>/Gain5'
                                        */
  real_T DpDeta_Value;                 /* Expression: 1.544*10^-7
                                        * Referenced by: '<S9>/Dp=D*eta'
                                        */
  real_T lambda_Value;                 /* Expression: 10
                                        * Referenced by: '<S9>/lambda'
                                        */
  real_T Gain3_Gain;                   /* Expression: 1
                                        * Referenced by: '<S9>/Gain3'
                                        */
  real_T beta_Value;                   /* Expression: 1.5e9
                                        * Referenced by: '<S9>/beta'
                                        */
  real_T Ct2_Value;                    /* Expression: 0
                                        * Referenced by: '<S9>/Ct2'
                                        */
  real_T Gain_Gain_p;                  /* Expression: 0
                                        * Referenced by: '<S9>/Gain'
                                        */
  real_T Step1_Time;                   /* Expression: 6
                                        * Referenced by: '<S9>/Step1'
                                        */
  real_T Step1_Y0;                     /* Expression: 0
                                        * Referenced by: '<S9>/Step1'
                                        */
  real_T Step1_YFinal;                 /* Expression: 4.267e-12
                                        * Referenced by: '<S9>/Step1'
                                        */
  real_T Gain1_Gain;                   /* Expression: 1
                                        * Referenced by: '<S9>/Gain1'
                                        */
  real_T Ct0_Value;                    /* Expression: 0
                                        * Referenced by: '<S9>/Ct0'
                                        */
  real_T Gain2_Gain;                   /* Expression: 0
                                        * Referenced by: '<S9>/Gain2'
                                        */
  real_T Kpump_Value;                  /* Expression: 1
                                        * Referenced by: '<S9>/Kpump'
                                        */
  real_T ref_Amp;                      /* Expression: 5
                                        * Referenced by: '<S9>/ref'
                                        */
  real_T ref_Bias;                     /* Expression: 0
                                        * Referenced by: '<S9>/ref'
                                        */
  real_T ref_Freq;                     /* Expression: 2*pi/1.5
                                        * Referenced by: '<S9>/ref'
                                        */
  real_T ref_Hsin;                     /* Computed Parameter: ref_Hsin
                                        * Referenced by: '<S9>/ref'
                                        */
  real_T ref_HCos;                     /* Computed Parameter: ref_HCos
                                        * Referenced by: '<S9>/ref'
                                        */
  real_T ref_PSin;                     /* Computed Parameter: ref_PSin
                                        * Referenced by: '<S9>/ref'
                                        */
  real_T ref_PCos;                     /* Computed Parameter: ref_PCos
                                        * Referenced by: '<S9>/ref'
                                        */
  real_T ref1_Amp;                     /* Expression: 2
                                        * Referenced by: '<S9>/ref1'
                                        */
  real_T ref1_Bias;                    /* Expression: 0
                                        * Referenced by: '<S9>/ref1'
                                        */
  real_T ref1_Freq;                    /* Expression: 2*pi/2.5
                                        * Referenced by: '<S9>/ref1'
                                        */
  real_T ref1_Hsin;                    /* Computed Parameter: ref1_Hsin
                                        * Referenced by: '<S9>/ref1'
                                        */
  real_T ref1_HCos;                    /* Computed Parameter: ref1_HCos
                                        * Referenced by: '<S9>/ref1'
                                        */
  real_T ref1_PSin;                    /* Computed Parameter: ref1_PSin
                                        * Referenced by: '<S9>/ref1'
                                        */
  real_T ref1_PCos;                    /* Computed Parameter: ref1_PCos
                                        * Referenced by: '<S9>/ref1'
                                        */
  real_T Gain9_Gain;                   /* Expression: 0
                                        * Referenced by: '<S9>/Gain9'
                                        */
  real_T Step2_Time;                   /* Expression: 12
                                        * Referenced by: '<S9>/Step2'
                                        */
  real_T Step2_Y0;                     /* Expression: 0
                                        * Referenced by: '<S9>/Step2'
                                        */
  real_T Step2_YFinal;                 /* Expression: -20
                                        * Referenced by: '<S9>/Step2'
                                        */
  real_T Gain8_Gain;                   /* Expression: 1
                                        * Referenced by: '<S9>/Gain8'
                                        */
  real_T Delay27_InitialCondition;     /* Expression: 0
                                        * Referenced by: '<S3>/Delay27'
                                        */
  real_T Delay28_InitialCondition;     /* Expression: 0
                                        * Referenced by: '<S3>/Delay28'
                                        */
  real_T Delay29_InitialCondition;     /* Expression: 0
                                        * Referenced by: '<S3>/Delay29'
                                        */
  real_T DiscreteTimeIntegrator8_gainval;
                          /* Computed Parameter: DiscreteTimeIntegrator8_gainval
                           * Referenced by: '<S3>/Discrete-Time Integrator8'
                           */
  real_T DiscreteTimeIntegrator8_IC;   /* Expression: 0
                                        * Referenced by: '<S3>/Discrete-Time Integrator8'
                                        */
  real_T DiscreteTimeIntegrator9_gainval;
                          /* Computed Parameter: DiscreteTimeIntegrator9_gainval
                           * Referenced by: '<S3>/Discrete-Time Integrator9'
                           */
  real_T DiscreteTimeIntegrator9_IC;   /* Expression: 0
                                        * Referenced by: '<S3>/Discrete-Time Integrator9'
                                        */
  real_T choice1_Value;                /* Expression: 5
                                        * Referenced by: '<S3>/choice1'
                                        */
  real_T choice3_Value;                /* Expression: 10
                                        * Referenced by: '<S3>/choice3'
                                        */
  real_T choice4_Value;                /* Expression: 5
                                        * Referenced by: '<S3>/choice4'
                                        */
  real_T Delay27_InitialCondition_g;   /* Expression: 0
                                        * Referenced by: '<S4>/Delay27'
                                        */
  real_T Delay28_InitialCondition_m;   /* Expression: 0
                                        * Referenced by: '<S4>/Delay28'
                                        */
  real_T Delay29_InitialCondition_l;   /* Expression: 0
                                        * Referenced by: '<S4>/Delay29'
                                        */
  real_T DiscreteTimeIntegrator8_gainv_b;
                          /* Computed Parameter: DiscreteTimeIntegrator8_gainv_b
                           * Referenced by: '<S4>/Discrete-Time Integrator8'
                           */
  real_T DiscreteTimeIntegrator8_IC_l; /* Expression: 0
                                        * Referenced by: '<S4>/Discrete-Time Integrator8'
                                        */
  real_T DiscreteTimeIntegrator9_gainv_p;
                          /* Computed Parameter: DiscreteTimeIntegrator9_gainv_p
                           * Referenced by: '<S4>/Discrete-Time Integrator9'
                           */
  real_T DiscreteTimeIntegrator9_IC_e; /* Expression: 0
                                        * Referenced by: '<S4>/Discrete-Time Integrator9'
                                        */
  real_T Integrator1_IC_g;             /* Expression: 0
                                        * Referenced by: '<S4>/Integrator1'
                                        */
  real_T choice1_Value_i;              /* Expression: 5
                                        * Referenced by: '<S4>/choice1'
                                        */
  real_T choice3_Value_k;              /* Expression: 10
                                        * Referenced by: '<S4>/choice3'
                                        */
  real_T choice4_Value_m;              /* Expression: 5
                                        * Referenced by: '<S4>/choice4'
                                        */
  real_T SineWave_Amp;                 /* Expression: 12
                                        * Referenced by: '<Root>/Sine Wave'
                                        */
  real_T SineWave_Bias;                /* Expression: 0
                                        * Referenced by: '<Root>/Sine Wave'
                                        */
  real_T SineWave_Freq;                /* Expression: 2*pi/5
                                        * Referenced by: '<Root>/Sine Wave'
                                        */
  real_T SineWave_Hsin;                /* Computed Parameter: SineWave_Hsin
                                        * Referenced by: '<Root>/Sine Wave'
                                        */
  real_T SineWave_HCos;                /* Computed Parameter: SineWave_HCos
                                        * Referenced by: '<Root>/Sine Wave'
                                        */
  real_T SineWave_PSin;                /* Computed Parameter: SineWave_PSin
                                        * Referenced by: '<Root>/Sine Wave'
                                        */
  real_T SineWave_PCos;                /* Computed Parameter: SineWave_PCos
                                        * Referenced by: '<Root>/Sine Wave'
                                        */
  real_T Integrator_IC_i;              /* Expression: 0
                                        * Referenced by: '<S8>/Integrator'
                                        */
  real_T Integrator_UpperSat_g;        /* Expression: 60*pi/180
                                        * Referenced by: '<S8>/Integrator'
                                        */
  real_T Integrator_LowerSat_o;        /* Expression: -60*pi/180
                                        * Referenced by: '<S8>/Integrator'
                                        */
  real_T Gain_Gain_c;                  /* Expression: 1
                                        * Referenced by: '<S8>/Gain'
                                        */
  real_T Integrator1_IC_k;             /* Expression: 0
                                        * Referenced by: '<S8>/Integrator1'
                                        */
  real_T Delay27_InitialCondition_m;   /* Expression: 0
                                        * Referenced by: '<S8>/Delay27'
                                        */
  real_T Delay28_InitialCondition_k;   /* Expression: 0
                                        * Referenced by: '<S8>/Delay28'
                                        */
  real_T Delay29_InitialCondition_f;   /* Expression: 0
                                        * Referenced by: '<S8>/Delay29'
                                        */
  real_T DiscreteTimeIntegrator8_gainv_c;
                          /* Computed Parameter: DiscreteTimeIntegrator8_gainv_c
                           * Referenced by: '<S8>/Discrete-Time Integrator8'
                           */
  real_T DiscreteTimeIntegrator8_IC_e; /* Expression: 0
                                        * Referenced by: '<S8>/Discrete-Time Integrator8'
                                        */
  real_T DiscreteTimeIntegrator9_gainv_l;
                          /* Computed Parameter: DiscreteTimeIntegrator9_gainv_l
                           * Referenced by: '<S8>/Discrete-Time Integrator9'
                           */
  real_T DiscreteTimeIntegrator9_IC_n; /* Expression: 0
                                        * Referenced by: '<S8>/Discrete-Time Integrator9'
                                        */
  real_T choice1_Value_b;              /* Expression: 5
                                        * Referenced by: '<S8>/choice1'
                                        */
  real_T choice3_Value_h;              /* Expression: 10
                                        * Referenced by: '<S8>/choice3'
                                        */
  real_T choice4_Value_i;              /* Expression: 5
                                        * Referenced by: '<S8>/choice4'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_Open_loop_EHPS_v2020_T {
  const char_T *errorStatus;
  RTWLogInfo *rtwLogInfo;
  RTWSolverInfo solverInfo;
  X_Open_loop_EHPS_v2020_T *contStates;
  int_T *periodicContStateIndices;
  real_T *periodicContStateRanges;
  real_T *derivs;
  XDis_Open_loop_EHPS_v2020_T *contStateDisabled;
  boolean_T zCCacheNeedsReset;
  boolean_T derivCacheNeedsReset;
  boolean_T CTOutputIncnstWithState;
  real_T odeY[14];
  real_T odeF[4][14];
  ODE4_IntgData intgData;

  /*
   * Sizes:
   * The following substructure contains sizes information
   * for many of the model attributes such as inputs, outputs,
   * dwork, sample times, etc.
   */
  struct {
    int_T numContStates;
    int_T numPeriodicContStates;
    int_T numSampTimes;
  } Sizes;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    uint32_T clockTick0;
    uint32_T clockTickH0;
    time_T stepSize0;
    uint32_T clockTick1;
    uint32_T clockTickH1;
    time_T tStart;
    time_T tFinal;
    SimTimeStep simTimeStep;
    boolean_T stopRequestedFlag;
    time_T *t;
    time_T tArray[2];
  } Timing;
};

/* Block parameters (default storage) */
extern P_Open_loop_EHPS_v2020_T Open_loop_EHPS_v2020_P;

/* Block signals (default storage) */
extern B_Open_loop_EHPS_v2020_T Open_loop_EHPS_v2020_B;

/* Continuous states (default storage) */
extern X_Open_loop_EHPS_v2020_T Open_loop_EHPS_v2020_X;

/* Disabled states (default storage) */
extern XDis_Open_loop_EHPS_v2020_T Open_loop_EHPS_v2020_XDis;

/* Block states (default storage) */
extern DW_Open_loop_EHPS_v2020_T Open_loop_EHPS_v2020_DW;

/* External data declarations for dependent source files */
extern const real_T Open_loop_EHPS_v2020_RGND;/* real_T ground */

/* Model entry point functions */
extern void Open_loop_EHPS_v2020_initialize(void);
extern void Open_loop_EHPS_v2020_step(void);
extern void Open_loop_EHPS_v2020_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Open_loop_EHPS_v2020_T *const Open_loop_EHPS_v2020_M;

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
 * '<Root>' : 'Open_loop_EHPS_v2020'
 * '<S1>'   : 'Open_loop_EHPS_v2020/BSC'
 * '<S2>'   : 'Open_loop_EHPS_v2020/Discrete Derivative'
 * '<S3>'   : 'Open_loop_EHPS_v2020/EHPS1'
 * '<S4>'   : 'Open_loop_EHPS_v2020/EHPS3'
 * '<S5>'   : 'Open_loop_EHPS_v2020/MATLAB Function1'
 * '<S6>'   : 'Open_loop_EHPS_v2020/PID Controller'
 * '<S7>'   : 'Open_loop_EHPS_v2020/PID Controller (2DOF)'
 * '<S8>'   : 'Open_loop_EHPS_v2020/Test'
 * '<S9>'   : 'Open_loop_EHPS_v2020/parameters'
 * '<S10>'  : 'Open_loop_EHPS_v2020/EHPS1/SOED'
 * '<S11>'  : 'Open_loop_EHPS_v2020/EHPS1/valve-controlled'
 * '<S12>'  : 'Open_loop_EHPS_v2020/EHPS3/SOED'
 * '<S13>'  : 'Open_loop_EHPS_v2020/EHPS3/valve-controlled'
 * '<S14>'  : 'Open_loop_EHPS_v2020/PID Controller/Anti-windup'
 * '<S15>'  : 'Open_loop_EHPS_v2020/PID Controller/D Gain'
 * '<S16>'  : 'Open_loop_EHPS_v2020/PID Controller/Filter'
 * '<S17>'  : 'Open_loop_EHPS_v2020/PID Controller/Filter ICs'
 * '<S18>'  : 'Open_loop_EHPS_v2020/PID Controller/I Gain'
 * '<S19>'  : 'Open_loop_EHPS_v2020/PID Controller/Ideal P Gain'
 * '<S20>'  : 'Open_loop_EHPS_v2020/PID Controller/Ideal P Gain Fdbk'
 * '<S21>'  : 'Open_loop_EHPS_v2020/PID Controller/Integrator'
 * '<S22>'  : 'Open_loop_EHPS_v2020/PID Controller/Integrator ICs'
 * '<S23>'  : 'Open_loop_EHPS_v2020/PID Controller/N Copy'
 * '<S24>'  : 'Open_loop_EHPS_v2020/PID Controller/N Gain'
 * '<S25>'  : 'Open_loop_EHPS_v2020/PID Controller/P Copy'
 * '<S26>'  : 'Open_loop_EHPS_v2020/PID Controller/Parallel P Gain'
 * '<S27>'  : 'Open_loop_EHPS_v2020/PID Controller/Reset Signal'
 * '<S28>'  : 'Open_loop_EHPS_v2020/PID Controller/Saturation'
 * '<S29>'  : 'Open_loop_EHPS_v2020/PID Controller/Saturation Fdbk'
 * '<S30>'  : 'Open_loop_EHPS_v2020/PID Controller/Sum'
 * '<S31>'  : 'Open_loop_EHPS_v2020/PID Controller/Sum Fdbk'
 * '<S32>'  : 'Open_loop_EHPS_v2020/PID Controller/Tracking Mode'
 * '<S33>'  : 'Open_loop_EHPS_v2020/PID Controller/Tracking Mode Sum'
 * '<S34>'  : 'Open_loop_EHPS_v2020/PID Controller/Tsamp - Integral'
 * '<S35>'  : 'Open_loop_EHPS_v2020/PID Controller/Tsamp - Ngain'
 * '<S36>'  : 'Open_loop_EHPS_v2020/PID Controller/postSat Signal'
 * '<S37>'  : 'Open_loop_EHPS_v2020/PID Controller/preSat Signal'
 * '<S38>'  : 'Open_loop_EHPS_v2020/PID Controller/Anti-windup/Passthrough'
 * '<S39>'  : 'Open_loop_EHPS_v2020/PID Controller/D Gain/Internal Parameters'
 * '<S40>'  : 'Open_loop_EHPS_v2020/PID Controller/Filter/Disc. Forward Euler Filter'
 * '<S41>'  : 'Open_loop_EHPS_v2020/PID Controller/Filter ICs/Internal IC - Filter'
 * '<S42>'  : 'Open_loop_EHPS_v2020/PID Controller/I Gain/Internal Parameters'
 * '<S43>'  : 'Open_loop_EHPS_v2020/PID Controller/Ideal P Gain/Passthrough'
 * '<S44>'  : 'Open_loop_EHPS_v2020/PID Controller/Ideal P Gain Fdbk/Disabled'
 * '<S45>'  : 'Open_loop_EHPS_v2020/PID Controller/Integrator/Discrete'
 * '<S46>'  : 'Open_loop_EHPS_v2020/PID Controller/Integrator ICs/Internal IC'
 * '<S47>'  : 'Open_loop_EHPS_v2020/PID Controller/N Copy/Disabled'
 * '<S48>'  : 'Open_loop_EHPS_v2020/PID Controller/N Gain/Internal Parameters'
 * '<S49>'  : 'Open_loop_EHPS_v2020/PID Controller/P Copy/Disabled'
 * '<S50>'  : 'Open_loop_EHPS_v2020/PID Controller/Parallel P Gain/Internal Parameters'
 * '<S51>'  : 'Open_loop_EHPS_v2020/PID Controller/Reset Signal/Disabled'
 * '<S52>'  : 'Open_loop_EHPS_v2020/PID Controller/Saturation/Passthrough'
 * '<S53>'  : 'Open_loop_EHPS_v2020/PID Controller/Saturation Fdbk/Disabled'
 * '<S54>'  : 'Open_loop_EHPS_v2020/PID Controller/Sum/Sum_PID'
 * '<S55>'  : 'Open_loop_EHPS_v2020/PID Controller/Sum Fdbk/Disabled'
 * '<S56>'  : 'Open_loop_EHPS_v2020/PID Controller/Tracking Mode/Disabled'
 * '<S57>'  : 'Open_loop_EHPS_v2020/PID Controller/Tracking Mode Sum/Passthrough'
 * '<S58>'  : 'Open_loop_EHPS_v2020/PID Controller/Tsamp - Integral/TsSignalSpecification'
 * '<S59>'  : 'Open_loop_EHPS_v2020/PID Controller/Tsamp - Ngain/Passthrough'
 * '<S60>'  : 'Open_loop_EHPS_v2020/PID Controller/postSat Signal/Forward_Path'
 * '<S61>'  : 'Open_loop_EHPS_v2020/PID Controller/preSat Signal/Forward_Path'
 * '<S62>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Anti-windup'
 * '<S63>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/D Gain'
 * '<S64>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Filter'
 * '<S65>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Filter ICs'
 * '<S66>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/I Gain'
 * '<S67>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Ideal P Gain'
 * '<S68>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Ideal P Gain Fdbk'
 * '<S69>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Integrator'
 * '<S70>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Integrator ICs'
 * '<S71>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/N Copy'
 * '<S72>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/N Gain'
 * '<S73>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/P Copy'
 * '<S74>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Parallel P Gain'
 * '<S75>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Reset Signal'
 * '<S76>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Saturation'
 * '<S77>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Saturation Fdbk'
 * '<S78>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Sum'
 * '<S79>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Sum Fdbk'
 * '<S80>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Tracking Mode'
 * '<S81>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Tracking Mode Sum'
 * '<S82>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Tsamp - Integral'
 * '<S83>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Tsamp - Ngain'
 * '<S84>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/b Gain'
 * '<S85>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/c Gain'
 * '<S86>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/postSat Signal'
 * '<S87>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/preSat Signal'
 * '<S88>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Anti-windup/Passthrough'
 * '<S89>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/D Gain/Internal Parameters'
 * '<S90>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Filter/Cont. Filter'
 * '<S91>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Filter ICs/Internal IC - Filter'
 * '<S92>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/I Gain/Internal Parameters'
 * '<S93>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Ideal P Gain/Passthrough'
 * '<S94>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Ideal P Gain Fdbk/Disabled'
 * '<S95>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Integrator/Continuous'
 * '<S96>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Integrator ICs/Internal IC'
 * '<S97>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/N Copy/Disabled'
 * '<S98>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/N Gain/Internal Parameters'
 * '<S99>'  : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/P Copy/Disabled'
 * '<S100>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Parallel P Gain/Internal Parameters'
 * '<S101>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Reset Signal/Disabled'
 * '<S102>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Saturation/Passthrough'
 * '<S103>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Saturation Fdbk/Disabled'
 * '<S104>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Sum/Sum_PID'
 * '<S105>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Sum Fdbk/Disabled'
 * '<S106>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Tracking Mode/Disabled'
 * '<S107>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Tracking Mode Sum/Passthrough'
 * '<S108>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Tsamp - Integral/TsSignalSpecification'
 * '<S109>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/Tsamp - Ngain/Passthrough'
 * '<S110>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/b Gain/Internal Parameters'
 * '<S111>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/c Gain/Internal Parameters'
 * '<S112>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/postSat Signal/Forward_Path'
 * '<S113>' : 'Open_loop_EHPS_v2020/PID Controller (2DOF)/preSat Signal/Forward_Path'
 * '<S114>' : 'Open_loop_EHPS_v2020/Test/SOED'
 * '<S115>' : 'Open_loop_EHPS_v2020/Test/valve-controlled'
 * '<S116>' : 'Open_loop_EHPS_v2020/parameters/MATLAB Function'
 */
#endif                                 /* RTW_HEADER_Open_loop_EHPS_v2020_h_ */
