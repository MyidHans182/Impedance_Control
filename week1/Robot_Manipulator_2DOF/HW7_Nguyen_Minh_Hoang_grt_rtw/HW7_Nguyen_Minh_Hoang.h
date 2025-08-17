/*
 * HW7_Nguyen_Minh_Hoang.h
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

#ifndef RTW_HEADER_HW7_Nguyen_Minh_Hoang_h_
#define RTW_HEADER_HW7_Nguyen_Minh_Hoang_h_
#ifndef HW7_Nguyen_Minh_Hoang_COMMON_INCLUDES_
#define HW7_Nguyen_Minh_Hoang_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_logging.h"
#endif                              /* HW7_Nguyen_Minh_Hoang_COMMON_INCLUDES_ */

#include "HW7_Nguyen_Minh_Hoang_types.h"
#include "rt_nonfinite.h"
#include <stddef.h>
#include "rtGetInf.h"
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

/* Block signals (default storage) */
typedef struct {
  real_T Gain1;                        /* '<S7>/Gain1' */
  real_T Gain1_a;                      /* '<S8>/Gain1' */
  real_T Integrator[2];                /* '<S2>/Integrator' */
  real_T Gain[2];                      /* '<S4>/Gain' */
  real_T Gain1_j;                      /* '<S9>/Gain1' */
  real_T Gain1_c;                      /* '<S10>/Gain1' */
  real_T Gain_b[2];                    /* '<S3>/Gain' */
  real_T Sum2;                         /* '<Root>/Sum2' */
  real_T Sum3;                         /* '<Root>/Sum3' */
  real_T Integrator1[2];               /* '<S2>/Integrator1' */
  real_T Derivative[2];                /* '<S5>/Derivative' */
  real_T Delay[2];                     /* '<S2>/Delay' */
  real_T Delay1[2];                    /* '<S2>/Delay1' */
  real_T theta;                        /* '<S5>/MATLAB Function3' */
  real_T theta_d;                      /* '<S5>/MATLAB Function' */
  real_T the_2dot[2];                  /* '<S2>/Dynamic 2DOF' */
  real_T u[2];                         /* '<Root>/Controller' */
} B_HW7_Nguyen_Minh_Hoang_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T Delay_DSTATE[2];              /* '<S2>/Delay' */
  real_T Delay1_DSTATE[2];             /* '<S2>/Delay1' */
  real_T TimeStampA;                   /* '<S5>/Derivative' */
  real_T LastUAtTimeA[2];              /* '<S5>/Derivative' */
  real_T TimeStampB;                   /* '<S5>/Derivative' */
  real_T LastUAtTimeB[2];              /* '<S5>/Derivative' */
  real_T TimeStampA_l;                 /* '<S5>/Derivative1' */
  real_T LastUAtTimeA_b[2];            /* '<S5>/Derivative1' */
  real_T TimeStampB_b;                 /* '<S5>/Derivative1' */
  real_T LastUAtTimeB_m[2];            /* '<S5>/Derivative1' */
  struct {
    void *LoggedData[4];
  } Observer_PWORK;                    /* '<Root>/Observer' */
} DW_HW7_Nguyen_Minh_Hoang_T;

/* Continuous states (default storage) */
typedef struct {
  real_T Integrator_CSTATE[2];         /* '<S2>/Integrator' */
  real_T Integrator1_CSTATE[2];        /* '<S2>/Integrator1' */
} X_HW7_Nguyen_Minh_Hoang_T;

/* State derivatives (default storage) */
typedef struct {
  real_T Integrator_CSTATE[2];         /* '<S2>/Integrator' */
  real_T Integrator1_CSTATE[2];        /* '<S2>/Integrator1' */
} XDot_HW7_Nguyen_Minh_Hoang_T;

/* State disabled  */
typedef struct {
  boolean_T Integrator_CSTATE[2];      /* '<S2>/Integrator' */
  boolean_T Integrator1_CSTATE[2];     /* '<S2>/Integrator1' */
} XDis_HW7_Nguyen_Minh_Hoang_T;

#ifndef ODE3_INTG
#define ODE3_INTG

/* ODE3 Integration Data */
typedef struct {
  real_T *y;                           /* output */
  real_T *f[3];                        /* derivatives */
} ODE3_IntgData;

#endif

/* Parameters (default storage) */
struct P_HW7_Nguyen_Minh_Hoang_T_ {
  real_T Constant_Value;               /* Expression: 30
                                        * Referenced by: '<S5>/Constant'
                                        */
  real_T Gain1_Gain;                   /* Expression: pi/180
                                        * Referenced by: '<S7>/Gain1'
                                        */
  real_T Constant4_Value;              /* Expression: 150
                                        * Referenced by: '<S5>/Constant4'
                                        */
  real_T Gain1_Gain_m;                 /* Expression: pi/180
                                        * Referenced by: '<S8>/Gain1'
                                        */
  real_T Constant5_Value;              /* Expression: 2
                                        * Referenced by: '<S5>/Constant5'
                                        */
  real_T Integrator_IC[2];             /* Expression: [pi/6;120*pi/180]
                                        * Referenced by: '<S2>/Integrator'
                                        */
  real_T Gain_Gain;                    /* Expression: 180/pi
                                        * Referenced by: '<S4>/Gain'
                                        */
  real_T Constant6_Value;              /* Expression: 120
                                        * Referenced by: '<S5>/Constant6'
                                        */
  real_T Gain1_Gain_p;                 /* Expression: pi/180
                                        * Referenced by: '<S9>/Gain1'
                                        */
  real_T Constant7_Value;              /* Expression: 30
                                        * Referenced by: '<S5>/Constant7'
                                        */
  real_T Gain1_Gain_pz;                /* Expression: pi/180
                                        * Referenced by: '<S10>/Gain1'
                                        */
  real_T Constant8_Value;              /* Expression: 2
                                        * Referenced by: '<S5>/Constant8'
                                        */
  real_T Gain_Gain_l;                  /* Expression: 180/pi
                                        * Referenced by: '<S3>/Gain'
                                        */
  real_T Constant_Value_h;             /* Expression: 3
                                        * Referenced by: '<Root>/Constant'
                                        */
  real_T m1_Value;                     /* Expression: 5
                                        * Referenced by: '<Root>/m1'
                                        */
  real_T m2_Value;                     /* Expression: 5
                                        * Referenced by: '<Root>/m2'
                                        */
  real_T L1_Value;                     /* Expression: 0.5
                                        * Referenced by: '<Root>/L1'
                                        */
  real_T L2_Value;                     /* Expression: 0.5
                                        * Referenced by: '<Root>/L2'
                                        */
  real_T g_Value;                      /* Expression: 9.81
                                        * Referenced by: '<Root>/g'
                                        */
  real_T Integrator1_IC[2];            /* Expression: [0;0]
                                        * Referenced by: '<S2>/Integrator1'
                                        */
  real_T Delay_InitialCondition;       /* Expression: 0.0
                                        * Referenced by: '<S2>/Delay'
                                        */
  real_T Delay1_InitialCondition;      /* Expression: 0.0
                                        * Referenced by: '<S2>/Delay1'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_HW7_Nguyen_Minh_Hoang_T {
  const char_T *errorStatus;
  RTWLogInfo *rtwLogInfo;
  RTWSolverInfo solverInfo;
  X_HW7_Nguyen_Minh_Hoang_T *contStates;
  int_T *periodicContStateIndices;
  real_T *periodicContStateRanges;
  real_T *derivs;
  XDis_HW7_Nguyen_Minh_Hoang_T *contStateDisabled;
  boolean_T zCCacheNeedsReset;
  boolean_T derivCacheNeedsReset;
  boolean_T CTOutputIncnstWithState;
  real_T odeY[4];
  real_T odeF[3][4];
  ODE3_IntgData intgData;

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
extern P_HW7_Nguyen_Minh_Hoang_T HW7_Nguyen_Minh_Hoang_P;

/* Block signals (default storage) */
extern B_HW7_Nguyen_Minh_Hoang_T HW7_Nguyen_Minh_Hoang_B;

/* Continuous states (default storage) */
extern X_HW7_Nguyen_Minh_Hoang_T HW7_Nguyen_Minh_Hoang_X;

/* Disabled states (default storage) */
extern XDis_HW7_Nguyen_Minh_Hoang_T HW7_Nguyen_Minh_Hoang_XDis;

/* Block states (default storage) */
extern DW_HW7_Nguyen_Minh_Hoang_T HW7_Nguyen_Minh_Hoang_DW;

/* Model entry point functions */
extern void HW7_Nguyen_Minh_Hoang_initialize(void);
extern void HW7_Nguyen_Minh_Hoang_step(void);
extern void HW7_Nguyen_Minh_Hoang_terminate(void);

/* Real-time Model object */
extern RT_MODEL_HW7_Nguyen_Minh_Hoan_T *const HW7_Nguyen_Minh_Hoang_M;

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
 * '<Root>' : 'HW7_Nguyen_Minh_Hoang'
 * '<S1>'   : 'HW7_Nguyen_Minh_Hoang/Controller'
 * '<S2>'   : 'HW7_Nguyen_Minh_Hoang/Inverse Dynamic'
 * '<S3>'   : 'HW7_Nguyen_Minh_Hoang/Radians to Degrees1'
 * '<S4>'   : 'HW7_Nguyen_Minh_Hoang/Radians to Degrees2'
 * '<S5>'   : 'HW7_Nguyen_Minh_Hoang/Trajectory Planning'
 * '<S6>'   : 'HW7_Nguyen_Minh_Hoang/Inverse Dynamic/Dynamic 2DOF'
 * '<S7>'   : 'HW7_Nguyen_Minh_Hoang/Trajectory Planning/Degrees to Radians'
 * '<S8>'   : 'HW7_Nguyen_Minh_Hoang/Trajectory Planning/Degrees to Radians1'
 * '<S9>'   : 'HW7_Nguyen_Minh_Hoang/Trajectory Planning/Degrees to Radians2'
 * '<S10>'  : 'HW7_Nguyen_Minh_Hoang/Trajectory Planning/Degrees to Radians3'
 * '<S11>'  : 'HW7_Nguyen_Minh_Hoang/Trajectory Planning/MATLAB Function'
 * '<S12>'  : 'HW7_Nguyen_Minh_Hoang/Trajectory Planning/MATLAB Function3'
 */
#endif                                 /* RTW_HEADER_HW7_Nguyen_Minh_Hoang_h_ */
