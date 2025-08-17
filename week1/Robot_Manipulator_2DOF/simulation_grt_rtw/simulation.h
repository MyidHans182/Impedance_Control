/*
 * simulation.h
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

#ifndef RTW_HEADER_simulation_h_
#define RTW_HEADER_simulation_h_
#ifndef simulation_COMMON_INCLUDES_
#define simulation_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_logging.h"
#endif                                 /* simulation_COMMON_INCLUDES_ */

#include "simulation_types.h"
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

/* Block signals (default storage) */
typedef struct {
  real_T ManualSwitch[2];              /* '<S3>/Manual Switch' */
  real_T DiscreteTimeIntegrator1[2];   /* '<Root>/Discrete-Time Integrator1' */
  real_T Sum;                          /* '<Root>/Sum' */
  real_T Sum1;                         /* '<Root>/Sum1' */
  real_T DiscreteTimeIntegrator[2];    /* '<Root>/Discrete-Time Integrator' */
  real_T Derivative[2];                /* '<S3>/Derivative' */
  real_T Gain[2];                      /* '<Root>/Gain' */
  real_T Delay[2];                     /* '<Root>/Delay' */
  real_T Delay1[2];                    /* '<Root>/Delay1' */
  real_T Saturation1;                  /* '<Root>/Saturation1' */
  real_T SineWave;                     /* '<S3>/Sine Wave' */
  real_T SineWave1;                    /* '<S3>/Sine Wave1' */
  real_T s[2];                         /* '<Root>/SMC Controller' */
  real_T the_2dot[2];                  /* '<Root>/Dynamic 2DOF' */
} B_simulation_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T DiscreteTimeIntegrator1_DSTATE[2];/* '<Root>/Discrete-Time Integrator1' */
  real_T DiscreteTimeIntegrator_DSTATE[2];/* '<Root>/Discrete-Time Integrator' */
  real_T Delay_DSTATE[2];              /* '<Root>/Delay' */
  real_T Delay1_DSTATE[2];             /* '<Root>/Delay1' */
  real_T TimeStampA;                   /* '<S3>/Derivative' */
  real_T LastUAtTimeA[2];              /* '<S3>/Derivative' */
  real_T TimeStampB;                   /* '<S3>/Derivative' */
  real_T LastUAtTimeB[2];              /* '<S3>/Derivative' */
  real_T TimeStampA_l;                 /* '<S3>/Derivative1' */
  real_T LastUAtTimeA_b[2];            /* '<S3>/Derivative1' */
  real_T TimeStampB_b;                 /* '<S3>/Derivative1' */
  real_T LastUAtTimeB_m[2];            /* '<S3>/Derivative1' */
  struct {
    void *LoggedData[7];
  } Observe_PWORK;                     /* '<Root>/Observe' */
} DW_simulation_T;

/* Continuous states (default storage) */
typedef struct {
  real_T TransferFcn_CSTATE[2];        /* '<S3>/Transfer Fcn' */
  real_T TransferFcn1_CSTATE[2];       /* '<S3>/Transfer Fcn1' */
} X_simulation_T;

/* State derivatives (default storage) */
typedef struct {
  real_T TransferFcn_CSTATE[2];        /* '<S3>/Transfer Fcn' */
  real_T TransferFcn1_CSTATE[2];       /* '<S3>/Transfer Fcn1' */
} XDot_simulation_T;

/* State disabled  */
typedef struct {
  boolean_T TransferFcn_CSTATE[2];     /* '<S3>/Transfer Fcn' */
  boolean_T TransferFcn1_CSTATE[2];    /* '<S3>/Transfer Fcn1' */
} XDis_simulation_T;

#ifndef ODE3_INTG
#define ODE3_INTG

/* ODE3 Integration Data */
typedef struct {
  real_T *y;                           /* output */
  real_T *f[3];                        /* derivatives */
} ODE3_IntgData;

#endif

/* Parameters (default storage) */
struct P_simulation_T_ {
  real_T Constant1_Value;              /* Expression: -0.2
                                        * Referenced by: '<S3>/Constant1'
                                        */
  real_T Constant2_Value;              /* Expression: 1.5
                                        * Referenced by: '<S3>/Constant2'
                                        */
  real_T Constant3_Value;              /* Expression: 0.4
                                        * Referenced by: '<S3>/Constant3'
                                        */
  real_T TransferFcn_A[2];             /* Computed Parameter: TransferFcn_A
                                        * Referenced by: '<S3>/Transfer Fcn'
                                        */
  real_T TransferFcn_C[2];             /* Computed Parameter: TransferFcn_C
                                        * Referenced by: '<S3>/Transfer Fcn'
                                        */
  real_T TransferFcn1_A[2];            /* Computed Parameter: TransferFcn1_A
                                        * Referenced by: '<S3>/Transfer Fcn1'
                                        */
  real_T TransferFcn1_C[2];            /* Computed Parameter: TransferFcn1_C
                                        * Referenced by: '<S3>/Transfer Fcn1'
                                        */
  real_T DiscreteTimeIntegrator1_gainval;
                          /* Computed Parameter: DiscreteTimeIntegrator1_gainval
                           * Referenced by: '<Root>/Discrete-Time Integrator1'
                           */
  real_T DiscreteTimeIntegrator1_IC[2];/* Expression: [0;0]
                                        * Referenced by: '<Root>/Discrete-Time Integrator1'
                                        */
  real_T DiscreteTimeIntegrator_gainval;
                           /* Computed Parameter: DiscreteTimeIntegrator_gainval
                            * Referenced by: '<Root>/Discrete-Time Integrator'
                            */
  real_T DiscreteTimeIntegrator_IC[2]; /* Expression: [0;0]
                                        * Referenced by: '<Root>/Discrete-Time Integrator'
                                        */
  real_T SineWave_Amp;                 /* Expression: 1
                                        * Referenced by: '<Root>/Sine Wave'
                                        */
  real_T SineWave_Bias;                /* Expression: 0
                                        * Referenced by: '<Root>/Sine Wave'
                                        */
  real_T SineWave_Freq;                /* Expression: 0.2*pi
                                        * Referenced by: '<Root>/Sine Wave'
                                        */
  real_T SineWave_Phase;               /* Expression: 0
                                        * Referenced by: '<Root>/Sine Wave'
                                        */
  real_T SineWave1_Amp;                /* Expression: 1
                                        * Referenced by: '<Root>/Sine Wave1'
                                        */
  real_T SineWave1_Bias;               /* Expression: 0
                                        * Referenced by: '<Root>/Sine Wave1'
                                        */
  real_T SineWave1_Freq;               /* Expression: 0.2*pi
                                        * Referenced by: '<Root>/Sine Wave1'
                                        */
  real_T SineWave1_Phase;              /* Expression: 0
                                        * Referenced by: '<Root>/Sine Wave1'
                                        */
  real_T Gain_Gain;                    /* Expression: 0
                                        * Referenced by: '<Root>/Gain'
                                        */
  real_T Delay_InitialCondition;       /* Expression: 0.0
                                        * Referenced by: '<Root>/Delay'
                                        */
  real_T Delay1_InitialCondition;      /* Expression: 0.0
                                        * Referenced by: '<Root>/Delay1'
                                        */
  real_T l3_Value;                     /* Expression: 0.7
                                        * Referenced by: '<Root>/l3'
                                        */
  real_T l4_Value;                     /* Expression: 0.5
                                        * Referenced by: '<Root>/l4'
                                        */
  real_T m3_Value;                     /* Expression: 0.5
                                        * Referenced by: '<Root>/m3'
                                        */
  real_T m4_Value;                     /* Expression: 0.3
                                        * Referenced by: '<Root>/m4'
                                        */
  real_T g1_Value;                     /* Expression: 9.81
                                        * Referenced by: '<Root>/g1'
                                        */
  real_T Saturation1_UpperSat;         /* Expression: 12
                                        * Referenced by: '<Root>/Saturation1'
                                        */
  real_T Saturation1_LowerSat;         /* Expression: -12
                                        * Referenced by: '<Root>/Saturation1'
                                        */
  real_T SineWave_Amp_h;               /* Expression: pi/4
                                        * Referenced by: '<S3>/Sine Wave'
                                        */
  real_T SineWave_Bias_h;              /* Expression: 0
                                        * Referenced by: '<S3>/Sine Wave'
                                        */
  real_T SineWave_Freq_h;              /* Expression: 0.2*pi
                                        * Referenced by: '<S3>/Sine Wave'
                                        */
  real_T SineWave_Phase_c;             /* Expression: 0
                                        * Referenced by: '<S3>/Sine Wave'
                                        */
  real_T SineWave1_Amp_g;              /* Expression: pi/2
                                        * Referenced by: '<S3>/Sine Wave1'
                                        */
  real_T SineWave1_Bias_f;             /* Expression: 0
                                        * Referenced by: '<S3>/Sine Wave1'
                                        */
  real_T SineWave1_Freq_e;             /* Expression: 0.2*pi
                                        * Referenced by: '<S3>/Sine Wave1'
                                        */
  real_T SineWave1_Phase_n;            /* Expression: 0
                                        * Referenced by: '<S3>/Sine Wave1'
                                        */
  uint8_T ManualSwitch_CurrentSetting;
                              /* Computed Parameter: ManualSwitch_CurrentSetting
                               * Referenced by: '<S3>/Manual Switch'
                               */
};

/* Real-time Model Data Structure */
struct tag_RTM_simulation_T {
  const char_T *errorStatus;
  RTWLogInfo *rtwLogInfo;
  RTWSolverInfo solverInfo;
  X_simulation_T *contStates;
  int_T *periodicContStateIndices;
  real_T *periodicContStateRanges;
  real_T *derivs;
  XDis_simulation_T *contStateDisabled;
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
extern P_simulation_T simulation_P;

/* Block signals (default storage) */
extern B_simulation_T simulation_B;

/* Continuous states (default storage) */
extern X_simulation_T simulation_X;

/* Disabled states (default storage) */
extern XDis_simulation_T simulation_XDis;

/* Block states (default storage) */
extern DW_simulation_T simulation_DW;

/* External data declarations for dependent source files */
extern const real_T simulation_RGND;   /* real_T ground */

/* Model entry point functions */
extern void simulation_initialize(void);
extern void simulation_step(void);
extern void simulation_terminate(void);

/* Real-time Model object */
extern RT_MODEL_simulation_T *const simulation_M;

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
 * '<Root>' : 'simulation'
 * '<S1>'   : 'simulation/Dynamic 2DOF'
 * '<S2>'   : 'simulation/SMC Controller'
 * '<S3>'   : 'simulation/Trajectory Planning'
 * '<S4>'   : 'simulation/Trajectory Planning/MATLAB Function1'
 * '<S5>'   : 'simulation/Trajectory Planning/MATLAB Function2'
 */
#endif                                 /* RTW_HEADER_simulation_h_ */
