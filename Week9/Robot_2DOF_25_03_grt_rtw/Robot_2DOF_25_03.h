/*
 * Robot_2DOF_25_03.h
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

#ifndef RTW_HEADER_Robot_2DOF_25_03_h_
#define RTW_HEADER_Robot_2DOF_25_03_h_
#ifndef Robot_2DOF_25_03_COMMON_INCLUDES_
#define Robot_2DOF_25_03_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_logging.h"
#endif                                 /* Robot_2DOF_25_03_COMMON_INCLUDES_ */

#include "Robot_2DOF_25_03_types.h"
#include <math.h>
#include <stddef.h>
#include "rt_nonfinite.h"
#include "rtGetInf.h"
#include "rtGetNaN.h"
#include <float.h>
#include <string.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetFinalTime
#define rtmGetFinalTime(rtm)           ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetRTWLogInfo
#define rtmGetRTWLogInfo(rtm)          ((rtm)->rtwLogInfo)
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

/* Block signals (default storage) */
typedef struct {
  real_T DiscreteTimeIntegrator4[2];   /* '<Root>/Discrete-Time Integrator4' */
  real_T DiscreteTimeIntegrator1[2];   /* '<Root>/Discrete-Time Integrator1' */
  real_T Diff[2];                      /* '<S1>/Diff' */
  real_T Diff_f[2];                    /* '<S2>/Diff' */
  real_T DiscreteTimeIntegrator[2];    /* '<Root>/Discrete-Time Integrator' */
  real_T Driver[2];                    /* '<Root>/Driver' */
  real_T DiscreteTimeIntegrator2[2];   /* '<Root>/Discrete-Time Integrator2' */
  real_T DiscreteTimeIntegrator3[2];   /* '<Root>/Discrete-Time Integrator3' */
  real_T s[2];                         /* '<Root>/SMC control' */
  real_T Fd[2];                        /* '<Root>/MATLAB Function' */
  real_T the[2];                       /* '<Root>/Inverse Kinematic' */
  real_T fe[2];                        /* '<Root>/Interaction Environment' */
  real_T deltaX_2d[2];                 /* '<Root>/Impedance Control ' */
  real_T ef[2];                        /* '<Root>/Impedance Control ' */
  real_T X[2];                         /* '<Root>/Forward Kinematic' */
  real_T the_2dot[2];                  /* '<Root>/Dynnamic' */
} B_Robot_2DOF_25_03_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T DiscreteTimeIntegrator4_DSTATE[2];/* '<Root>/Discrete-Time Integrator4' */
  real_T DiscreteTimeIntegrator1_DSTATE[2];/* '<Root>/Discrete-Time Integrator1' */
  real_T UD_DSTATE[2];                 /* '<S1>/UD' */
  real_T UD_DSTATE_f[2];               /* '<S2>/UD' */
  real_T DiscreteTimeIntegrator_DSTATE[2];/* '<Root>/Discrete-Time Integrator' */
  real_T DiscreteTimeIntegrator2_DSTATE[2];/* '<Root>/Discrete-Time Integrator2' */
  real_T DiscreteTimeIntegrator3_DSTATE[2];/* '<Root>/Discrete-Time Integrator3' */
  struct {
    void *LoggedData[2];
  } theta1_PWORK;                      /* '<Root>/ theta1' */

  struct {
    void *LoggedData;
  } ControlSignal_PWORK;               /* '<Root>/Control Signal' */

  struct {
    void *TimePtr;
    void *DataPtr;
    void *RSimInfoPtr;
  } FromWs_PWORK;                      /* '<S10>/FromWs' */

  struct {
    void *LoggedData;
  } SlidingSurface_PWORK;              /* '<Root>/Sliding Surface' */

  struct {
    int_T PrevIndex;
  } FromWs_IWORK;                      /* '<S10>/FromWs' */
} DW_Robot_2DOF_25_03_T;

/* Parameters (default storage) */
struct P_Robot_2DOF_25_03_T_ {
  real_T DiscreteDerivative_ICPrevScaled;
                              /* Mask Parameter: DiscreteDerivative_ICPrevScaled
                               * Referenced by: '<S1>/UD'
                               */
  real_T DiscreteDerivative1_ICPrevScale;
                              /* Mask Parameter: DiscreteDerivative1_ICPrevScale
                               * Referenced by: '<S2>/UD'
                               */
  real_T xA_Value;                     /* Expression: 0.6
                                        * Referenced by: '<Root>/xA'
                                        */
  real_T yA_Value;                     /* Expression: 0.49
                                        * Referenced by: '<Root>/yA'
                                        */
  real_T xB_Value;                     /* Expression: 0.6
                                        * Referenced by: '<Root>/xB'
                                        */
  real_T yB_Value;                     /* Expression: 0.35
                                        * Referenced by: '<Root>/yB'
                                        */
  real_T v0_Value;                     /* Expression: 0
                                        * Referenced by: '<Root>/v0'
                                        */
  real_T vf_Value;                     /* Expression: 0
                                        * Referenced by: '<Root>/vf'
                                        */
  real_T t0_Value;                     /* Expression: 0
                                        * Referenced by: '<Root>/t0'
                                        */
  real_T tf_Value;                     /* Expression: 10
                                        * Referenced by: '<Root>/tf'
                                        */
  real_T Constant_Value;               /* Expression: 1
                                        * Referenced by: '<Root>/Constant'
                                        */
  real_T DiscreteTimeIntegrator4_gainval;
                          /* Computed Parameter: DiscreteTimeIntegrator4_gainval
                           * Referenced by: '<Root>/Discrete-Time Integrator4'
                           */
  real_T DiscreteTimeIntegrator4_IC[2];/* Expression: [0;0]
                                        * Referenced by: '<Root>/Discrete-Time Integrator4'
                                        */
  real_T DiscreteTimeIntegrator1_gainval;
                          /* Computed Parameter: DiscreteTimeIntegrator1_gainval
                           * Referenced by: '<Root>/Discrete-Time Integrator1'
                           */
  real_T DiscreteTimeIntegrator1_IC[2];/* Expression: [0.2145;1.1767
                                          ]
                                        * Referenced by: '<Root>/Discrete-Time Integrator1'
                                        */
  real_T m1_Value;                     /* Expression: 1.5
                                        * Referenced by: '<Root>/m1'
                                        */
  real_T m2_Value;                     /* Expression: 1
                                        * Referenced by: '<Root>/m2'
                                        */
  real_T L1_Value;                     /* Expression: 0.5
                                        * Referenced by: '<Root>/L1'
                                        */
  real_T L2_Value;                     /* Expression: 0.4
                                        * Referenced by: '<Root>/L2'
                                        */
  real_T g_Value;                      /* Expression: 9.81
                                        * Referenced by: '<Root>/g'
                                        */
  real_T Fv_Value;                     /* Expression: 0.2
                                        * Referenced by: '<Root>/Fv'
                                        */
  real_T Fc_Value;                     /* Expression: 0.01
                                        * Referenced by: '<Root>/Fc'
                                        */
  real_T TSamp_WtEt;                   /* Computed Parameter: TSamp_WtEt
                                        * Referenced by: '<S1>/TSamp'
                                        */
  real_T TSamp_WtEt_o;                 /* Computed Parameter: TSamp_WtEt_o
                                        * Referenced by: '<S2>/TSamp'
                                        */
  real_T DiscreteTimeIntegrator_gainval;
                           /* Computed Parameter: DiscreteTimeIntegrator_gainval
                            * Referenced by: '<Root>/Discrete-Time Integrator'
                            */
  real_T DiscreteTimeIntegrator_IC[2]; /* Expression: [0;0]
                                        * Referenced by: '<Root>/Discrete-Time Integrator'
                                        */
  real_T Driver_UpperSat;              /* Expression: 24
                                        * Referenced by: '<Root>/Driver'
                                        */
  real_T Driver_LowerSat;              /* Expression: -24
                                        * Referenced by: '<Root>/Driver'
                                        */
  real_T Constant1_Value[2];           /* Expression: [0.59;0.4]
                                        * Referenced by: '<Root>/Constant1'
                                        */
  real_T DiscreteTimeIntegrator2_gainval;
                          /* Computed Parameter: DiscreteTimeIntegrator2_gainval
                           * Referenced by: '<Root>/Discrete-Time Integrator2'
                           */
  real_T DiscreteTimeIntegrator2_IC[2];/* Expression: [0;0]
                                        * Referenced by: '<Root>/Discrete-Time Integrator2'
                                        */
  real_T DiscreteTimeIntegrator3_gainval;
                          /* Computed Parameter: DiscreteTimeIntegrator3_gainval
                           * Referenced by: '<Root>/Discrete-Time Integrator3'
                           */
  real_T DiscreteTimeIntegrator3_IC[2];/* Expression: [0;0]
                                        * Referenced by: '<Root>/Discrete-Time Integrator3'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_Robot_2DOF_25_03_T {
  const char_T *errorStatus;
  RTWLogInfo *rtwLogInfo;
  RTWSolverInfo solverInfo;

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
    time_T tFinal;
    SimTimeStep simTimeStep;
    boolean_T stopRequestedFlag;
    time_T *t;
    time_T tArray[2];
  } Timing;
};

/* Block parameters (default storage) */
extern P_Robot_2DOF_25_03_T Robot_2DOF_25_03_P;

/* Block signals (default storage) */
extern B_Robot_2DOF_25_03_T Robot_2DOF_25_03_B;

/* Block states (default storage) */
extern DW_Robot_2DOF_25_03_T Robot_2DOF_25_03_DW;

/* Model entry point functions */
extern void Robot_2DOF_25_03_initialize(void);
extern void Robot_2DOF_25_03_step(void);
extern void Robot_2DOF_25_03_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Robot_2DOF_25_03_T *const Robot_2DOF_25_03_M;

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
 * '<Root>' : 'Robot_2DOF_25_03'
 * '<S1>'   : 'Robot_2DOF_25_03/Discrete Derivative'
 * '<S2>'   : 'Robot_2DOF_25_03/Discrete Derivative1'
 * '<S3>'   : 'Robot_2DOF_25_03/Dynnamic'
 * '<S4>'   : 'Robot_2DOF_25_03/Forward Kinematic'
 * '<S5>'   : 'Robot_2DOF_25_03/Impedance Control '
 * '<S6>'   : 'Robot_2DOF_25_03/Interaction Environment'
 * '<S7>'   : 'Robot_2DOF_25_03/Inverse Kinematic'
 * '<S8>'   : 'Robot_2DOF_25_03/MATLAB Function'
 * '<S9>'   : 'Robot_2DOF_25_03/SMC control'
 * '<S10>'  : 'Robot_2DOF_25_03/Signal Builder'
 * '<S11>'  : 'Robot_2DOF_25_03/Trajectory Planning'
 */
#endif                                 /* RTW_HEADER_Robot_2DOF_25_03_h_ */
