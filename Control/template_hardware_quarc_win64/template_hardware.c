/*
 * template_hardware.c
 *
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Code generation for model "template_hardware".
 *
 * Model version              : 17.2
 * Simulink Coder version : 25.1 (R2025a) 21-Nov-2024
 * C source code generated on : Tue Oct 27 14:42:15 2026
 *
 * Target selection: quarc_win64.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "template_hardware.h"
#include "rtwtypes.h"
#include "template_hardware_private.h"
#include <string.h>
#include "rt_nonfinite.h"
#include "template_hardware_dt.h"

/* Block signals (default storage) */
B_template_hardware_T template_hardware_B;

/* Continuous states */
X_template_hardware_T template_hardware_X;

/* Disabled State Vector */
XDis_template_hardware_T template_hardware_XDis;

/* Block states (default storage) */
DW_template_hardware_T template_hardware_DW;

/* Real-time model */
static RT_MODEL_template_hardware_T template_hardware_M_;
RT_MODEL_template_hardware_T *const template_hardware_M = &template_hardware_M_;

/*
 * Time delay interpolation routine
 *
 * The linear interpolation is performed using the formula:
 *
 * (t2 - tMinusDelay)         (tMinusDelay - t1)
 * u(t)  =  ----------------- * u1  +  ------------------- * u2
 * (t2 - t1)                  (t2 - t1)
 */
real_T rt_TDelayInterpolate(
  real_T tMinusDelay,                 /* tMinusDelay = currentSimTime - delay */
  real_T tStart,
  real_T *uBuf,
  int_T bufSz,
  int_T *lastIdx,
  int_T oldestIdx,
  int_T newIdx,
  real_T initOutput,
  boolean_T discrete,
  boolean_T minorStepAndTAtLastMajorOutput)
{
  int_T i;
  real_T yout, t1, t2, u1, u2;
  real_T* tBuf = uBuf + bufSz;

  /*
   * If there is only one data point in the buffer, this data point must be
   * the t= 0 and tMinusDelay > t0, it ask for something unknown. The best
   * guess if initial output as well
   */
  if ((newIdx == 0) && (oldestIdx ==0 ) && (tMinusDelay > tStart))
    return initOutput;

  /*
   * If tMinusDelay is less than zero, should output initial value
   */
  if (tMinusDelay <= tStart)
    return initOutput;

  /* For fixed buffer extrapolation:
   * if tMinusDelay is small than the time at oldestIdx, if discrete, output
   * tailptr value,  else use tailptr and tailptr+1 value to extrapolate
   * It is also for fixed buffer. Note: The same condition can happen for transport delay block where
   * use tStart and and t[tail] other than using t[tail] and t[tail+1].
   * See below
   */
  if ((tMinusDelay <= tBuf[oldestIdx] ) ) {
    if (discrete) {
      return(uBuf[oldestIdx]);
    } else {
      int_T tempIdx= oldestIdx + 1;
      if (oldestIdx == bufSz-1)
        tempIdx = 0;
      t1= tBuf[oldestIdx];
      t2= tBuf[tempIdx];
      u1= uBuf[oldestIdx];
      u2= uBuf[tempIdx];
      if (t2 == t1) {
        if (tMinusDelay >= t2) {
          yout = u2;
        } else {
          yout = u1;
        }
      } else {
        real_T f1 = (t2-tMinusDelay) / (t2-t1);
        real_T f2 = 1.0 - f1;

        /*
         * Use Lagrange's interpolation formula.  Exact outputs at t1, t2.
         */
        yout = f1*u1 + f2*u2;
      }

      return yout;
    }
  }

  /*
   * When block does not have direct feedthrough, we use the table of
   * values to extrapolate off the end of the table for delays that are less
   * than 0 (less then step size).  This is not completely accurate.  The
   * chain of events is as follows for a given time t.  Major output - look
   * in table.  Update - add entry to table.  Now, if we call the output at
   * time t again, there is a new entry in the table. For very small delays,
   * this means that we will have a different answer from the previous call
   * to the output fcn at the same time t.  The following code prevents this
   * from happening.
   */
  if (minorStepAndTAtLastMajorOutput) {
    /* pretend that the new entry has not been added to table */
    if (newIdx != 0) {
      if (*lastIdx == newIdx) {
        (*lastIdx)--;
      }

      newIdx--;
    } else {
      if (*lastIdx == newIdx) {
        *lastIdx = bufSz-1;
      }

      newIdx = bufSz - 1;
    }
  }

  i = *lastIdx;
  if (tBuf[i] < tMinusDelay) {
    /* Look forward starting at last index */
    while (tBuf[i] < tMinusDelay) {
      /* May occur if the delay is less than step-size - extrapolate */
      if (i == newIdx)
        break;
      i = ( i < (bufSz-1) ) ? (i+1) : 0;/* move through buffer */
    }
  } else {
    /*
     * Look backwards starting at last index which can happen when the
     * delay time increases.
     */
    while (tBuf[i] >= tMinusDelay) {
      /*
       * Due to the entry condition at top of function, we
       * should never hit the end.
       */
      i = (i > 0) ? i-1 : (bufSz-1);   /* move through buffer */
    }

    i = ( i < (bufSz-1) ) ? (i+1) : 0;
  }

  *lastIdx = i;
  if (discrete) {
    /*
     * tempEps = 128 * eps;
     * localEps = max(tempEps, tempEps*fabs(tBuf[i]))/2;
     */
    double tempEps = (DBL_EPSILON) * 128.0;
    double localEps = tempEps * fabs(tBuf[i]);
    if (tempEps > localEps) {
      localEps = tempEps;
    }

    localEps = localEps / 2.0;
    if (tMinusDelay >= (tBuf[i] - localEps)) {
      yout = uBuf[i];
    } else {
      if (i == 0) {
        yout = uBuf[bufSz-1];
      } else {
        yout = uBuf[i-1];
      }
    }
  } else {
    if (i == 0) {
      t1 = tBuf[bufSz-1];
      u1 = uBuf[bufSz-1];
    } else {
      t1 = tBuf[i-1];
      u1 = uBuf[i-1];
    }

    t2 = tBuf[i];
    u2 = uBuf[i];
    if (t2 == t1) {
      if (tMinusDelay >= t2) {
        yout = u2;
      } else {
        yout = u1;
      }
    } else {
      real_T f1 = (t2-tMinusDelay) / (t2-t1);
      real_T f2 = 1.0 - f1;

      /*
       * Use Lagrange's interpolation formula.  Exact outputs at t1, t2.
       */
      yout = f1*u1 + f2*u2;
    }
  }

  return(yout);
}

/*
 * This function updates continuous states using the ODE1 fixed-step
 * solver algorithm
 */
static void rt_ertODEUpdateContinuousStates(RTWSolverInfo *si )
{
  time_T tnew = rtsiGetSolverStopTime(si);
  time_T h = rtsiGetStepSize(si);
  real_T *x = rtsiGetContStates(si);
  ODE1_IntgData *id = (ODE1_IntgData *)rtsiGetSolverData(si);
  real_T *f0 = id->f[0];
  int_T i;
  int_T nXc = 1;
  rtsiSetSimTimeStep(si,MINOR_TIME_STEP);
  rtsiSetdX(si, f0);
  template_hardware_derivatives();
  rtsiSetT(si, tnew);
  for (i = 0; i < nXc; ++i) {
    x[i] += h * f0[i];
  }

  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);
}

/* Model output function */
void template_hardware_output(void)
{
  real_T tmp;
  uint32_T ri;
  boolean_T tmp_0;
  if (rtmIsMajorTimeStep(template_hardware_M)) {
    /* set solver stop time */
    if (!(template_hardware_M->Timing.clockTick0+1)) {
      rtsiSetSolverStopTime(&template_hardware_M->solverInfo,
                            ((template_hardware_M->Timing.clockTickH0 + 1) *
        template_hardware_M->Timing.stepSize0 * 4294967296.0));
    } else {
      rtsiSetSolverStopTime(&template_hardware_M->solverInfo,
                            ((template_hardware_M->Timing.clockTick0 + 1) *
        template_hardware_M->Timing.stepSize0 +
        template_hardware_M->Timing.clockTickH0 *
        template_hardware_M->Timing.stepSize0 * 4294967296.0));
    }
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(template_hardware_M)) {
    template_hardware_M->Timing.t[0] = rtsiGetT(&template_hardware_M->solverInfo);
  }

  tmp_0 = rtmIsMajorTimeStep(template_hardware_M);
  if (tmp_0) {
    /* S-Function (hil_read_encoder_timebase_block): '<Root>/HIL Read Encoder Timebase' */

    /* S-Function Block: template_hardware/HIL Read Encoder Timebase (hil_read_encoder_timebase_block) */
    {
      t_error result;
      result = hil_task_read_encoder
        (template_hardware_DW.HILReadEncoderTimebase_Task, 1,
         &template_hardware_DW.HILReadEncoderTimebase_Buffer);
      if (result < 0) {
        template_hardware_B.y_m = 0;
        msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
          (_rt_error_message));
        rtmSetErrorStatus(template_hardware_M, _rt_error_message);
      } else {
        template_hardware_B.y_m =
          template_hardware_DW.HILReadEncoderTimebase_Buffer;
      }
    }

    /* DiscretePulseGenerator: '<Root>/Pulse Generator' */
    if ((template_hardware_DW.clockTickCounter <
         template_hardware_P.PulseGenerator_Duty) &&
        (template_hardware_DW.clockTickCounter >= 0)) {
      /* DiscretePulseGenerator: '<Root>/Pulse Generator' */
      template_hardware_B.r = template_hardware_P.PulseGenerator_Amp;
    } else {
      /* DiscretePulseGenerator: '<Root>/Pulse Generator' */
      template_hardware_B.r = 0.0;
    }

    if (template_hardware_DW.clockTickCounter >=
        template_hardware_P.PulseGenerator_Period - 1.0) {
      template_hardware_DW.clockTickCounter = 0;
    } else {
      template_hardware_DW.clockTickCounter++;
    }

    /* End of DiscretePulseGenerator: '<Root>/Pulse Generator' */

    /* Gain: '<Root>/counts to rad' */
    template_hardware_B.y_s = template_hardware_P.countstorad_Gain *
      template_hardware_B.y_m;
  }

  /* TransportDelay: '<Root>/Transport Delay' */
  if (template_hardware_P.TransportDelay_Delay == 0.0) {
    /* TransportDelay: '<Root>/Transport Delay' */
    template_hardware_B.TransportDelay = template_hardware_B.y_s;
  } else {
    tmp = rt_TDelayInterpolate(template_hardware_M->Timing.t[0] -
      template_hardware_P.TransportDelay_Delay,
      template_hardware_DW.TransportDelay_RWORK[0],(real_T *)
      template_hardware_DW.TransportDelay_PWORK[0],
      template_hardware_DW.TransportDelay_IWORK[3],
      &template_hardware_DW.TransportDelay_IWORK[2],
      template_hardware_DW.TransportDelay_IWORK[0],
      template_hardware_DW.TransportDelay_IWORK[1],
      template_hardware_P.TransportDelay_InitOutput,true,rtmIsMinorTimeStep
      (template_hardware_M) && (((real_T *)
      template_hardware_DW.TransportDelay_PWORK[0])
      [template_hardware_DW.TransportDelay_IWORK[1] +
      template_hardware_DW.TransportDelay_IWORK[3]] ==
      template_hardware_M->Timing.t[0]));

    /* TransportDelay: '<Root>/Transport Delay' */
    template_hardware_B.TransportDelay = tmp;
  }

  /* End of TransportDelay: '<Root>/Transport Delay' */

  /* Sum: '<Root>/Sum' */
  template_hardware_B.Sum = template_hardware_B.r -
    template_hardware_B.TransportDelay;

  /* Gain: '<Root>/Gain' */
  template_hardware_B.u = template_hardware_P.k_B * template_hardware_B.Sum;

  /* StateSpace: '<S1>/Internal' */
  template_hardware_B.Internal = 0.0;

  /* StateSpace: '<S1>/Internal' */
  for (ri = template_hardware_P.Internal_C_jc[0U]; ri <
       template_hardware_P.Internal_C_jc[1U]; ri++) {
    /* StateSpace: '<S1>/Internal' */
    template_hardware_B.Internal += template_hardware_P.Internal_C_pr *
      template_hardware_X.Internal_CSTATE;
  }

  for (ri = template_hardware_P.Internal_D_jc[0U]; ri <
       template_hardware_P.Internal_D_jc[1U]; ri++) {
    /* StateSpace: '<S1>/Internal' */
    template_hardware_B.Internal += template_hardware_P.Internal_D_pr *
      template_hardware_B.u;
  }

  if (tmp_0) {
    /* S-Function (hil_write_analog_block): '<Root>/HIL Write Analog' */

    /* S-Function Block: template_hardware/HIL Write Analog (hil_write_analog_block) */
    {
      t_error result;
      result = hil_write_analog(template_hardware_DW.HILInitialize_Card,
        &template_hardware_P.HILWriteAnalog_channels, 1,
        &template_hardware_B.Internal);
      if (result < 0) {
        msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
          (_rt_error_message));
        rtmSetErrorStatus(template_hardware_M, _rt_error_message);
      }
    }
  }
}

/* Model update function */
void template_hardware_update(void)
{
  /* Update for TransportDelay: '<Root>/Transport Delay' */
  if (template_hardware_DW.TransportDelay_IWORK[1] <
      template_hardware_DW.TransportDelay_IWORK[3] - 1) {
    template_hardware_DW.TransportDelay_IWORK[1]++;
  } else {
    template_hardware_DW.TransportDelay_IWORK[1] = 0;
  }

  if (template_hardware_DW.TransportDelay_IWORK[0] ==
      template_hardware_DW.TransportDelay_IWORK[1]) {
    if (template_hardware_DW.TransportDelay_IWORK[0] <
        template_hardware_DW.TransportDelay_IWORK[3] - 1) {
      template_hardware_DW.TransportDelay_IWORK[0]++;
    } else {
      template_hardware_DW.TransportDelay_IWORK[0] = 0;
    }
  }

  ((real_T *)template_hardware_DW.TransportDelay_PWORK[0])
    [template_hardware_DW.TransportDelay_IWORK[1]] = template_hardware_B.y_s;
  ((real_T *)template_hardware_DW.TransportDelay_PWORK[0])
    [template_hardware_DW.TransportDelay_IWORK[1] +
    template_hardware_DW.TransportDelay_IWORK[3]] =
    template_hardware_M->Timing.t[0];

  /* End of Update for TransportDelay: '<Root>/Transport Delay' */
  if (rtmIsMajorTimeStep(template_hardware_M)) {
    rt_ertODEUpdateContinuousStates(&template_hardware_M->solverInfo);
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
  if (!(++template_hardware_M->Timing.clockTick0)) {
    ++template_hardware_M->Timing.clockTickH0;
  }

  template_hardware_M->Timing.t[0] = rtsiGetSolverStopTime
    (&template_hardware_M->solverInfo);

  {
    /* Update absolute timer for sample time: [0.001s, 0.0s] */
    /* The "clockTick1" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick1"
     * and "Timing.stepSize1". Size of "clockTick1" ensures timer will not
     * overflow during the application lifespan selected.
     * Timer of this task consists of two 32 bit unsigned integers.
     * The two integers represent the low bits Timing.clockTick1 and the high bits
     * Timing.clockTickH1. When the low bit overflows to 0, the high bits increment.
     */
    if (!(++template_hardware_M->Timing.clockTick1)) {
      ++template_hardware_M->Timing.clockTickH1;
    }

    template_hardware_M->Timing.t[1] = template_hardware_M->Timing.clockTick1 *
      template_hardware_M->Timing.stepSize1 +
      template_hardware_M->Timing.clockTickH1 *
      template_hardware_M->Timing.stepSize1 * 4294967296.0;
  }
}

/* Derivatives for root system: '<Root>' */
void template_hardware_derivatives(void)
{
  XDot_template_hardware_T *_rtXdot;
  uint32_T ri;
  _rtXdot = ((XDot_template_hardware_T *) template_hardware_M->derivs);

  /* Derivatives for StateSpace: '<S1>/Internal' */
  _rtXdot->Internal_CSTATE = 0.0;
  for (ri = template_hardware_P.Internal_A_jc[0U]; ri <
       template_hardware_P.Internal_A_jc[1U]; ri++) {
    _rtXdot->Internal_CSTATE += template_hardware_P.Internal_A_pr *
      template_hardware_X.Internal_CSTATE;
  }

  for (ri = template_hardware_P.Internal_B_jc[0U]; ri <
       template_hardware_P.Internal_B_jc[1U]; ri++) {
    _rtXdot->Internal_CSTATE += template_hardware_P.Internal_B_pr *
      template_hardware_B.u;
  }

  /* End of Derivatives for StateSpace: '<S1>/Internal' */
}

/* Model initialize function */
void template_hardware_initialize(void)
{
  /* Start for S-Function (hil_initialize_block): '<Root>/HIL Initialize' */

  /* S-Function Block: template_hardware/HIL Initialize (hil_initialize_block) */
  {
    t_int result;
    t_boolean is_switching;
    result = hil_open("qube_servo2_usb", "0",
                      &template_hardware_DW.HILInitialize_Card);
    if (result < 0) {
      msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
        (_rt_error_message));
      rtmSetErrorStatus(template_hardware_M, _rt_error_message);
      return;
    }

    is_switching = false;
    result = hil_watchdog_clear(template_hardware_DW.HILInitialize_Card);
    if (result < 0 && result != -QERR_HIL_WATCHDOG_CLEAR) {
      msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
        (_rt_error_message));
      rtmSetErrorStatus(template_hardware_M, _rt_error_message);
      return;
    }

    if ((template_hardware_P.HILInitialize_AIPStart && !is_switching) ||
        (template_hardware_P.HILInitialize_AIPEnter && is_switching)) {
      result = hil_set_analog_input_ranges
        (template_hardware_DW.HILInitialize_Card,
         &template_hardware_P.HILInitialize_AIChannels, 1U,
         &template_hardware_P.HILInitialize_AILow,
         &template_hardware_P.HILInitialize_AIHigh);
      if (result < 0) {
        msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
          (_rt_error_message));
        rtmSetErrorStatus(template_hardware_M, _rt_error_message);
        return;
      }
    }

    if ((template_hardware_P.HILInitialize_AOPStart && !is_switching) ||
        (template_hardware_P.HILInitialize_AOPEnter && is_switching)) {
      result = hil_set_analog_output_ranges
        (template_hardware_DW.HILInitialize_Card,
         &template_hardware_P.HILInitialize_AOChannels, 1U,
         &template_hardware_P.HILInitialize_AOLow,
         &template_hardware_P.HILInitialize_AOHigh);
      if (result < 0) {
        msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
          (_rt_error_message));
        rtmSetErrorStatus(template_hardware_M, _rt_error_message);
        return;
      }
    }

    if ((template_hardware_P.HILInitialize_AOStart && !is_switching) ||
        (template_hardware_P.HILInitialize_AOEnter && is_switching)) {
      result = hil_write_analog(template_hardware_DW.HILInitialize_Card,
        &template_hardware_P.HILInitialize_AOChannels, 1U,
        &template_hardware_P.HILInitialize_AOInitial);
      if (result < 0) {
        msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
          (_rt_error_message));
        rtmSetErrorStatus(template_hardware_M, _rt_error_message);
        return;
      }
    }

    if (template_hardware_P.HILInitialize_AOReset) {
      result = hil_watchdog_set_analog_expiration_state
        (template_hardware_DW.HILInitialize_Card,
         &template_hardware_P.HILInitialize_AOChannels, 1U,
         &template_hardware_P.HILInitialize_AOWatchdog);
      if (result < 0) {
        msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
          (_rt_error_message));
        rtmSetErrorStatus(template_hardware_M, _rt_error_message);
        return;
      }
    }

    result = hil_set_digital_directions(template_hardware_DW.HILInitialize_Card,
      NULL, 0U, &template_hardware_P.HILInitialize_DOChannels, 1U);
    if (result < 0) {
      msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
        (_rt_error_message));
      rtmSetErrorStatus(template_hardware_M, _rt_error_message);
      return;
    }

    if ((template_hardware_P.HILInitialize_DOStart && !is_switching) ||
        (template_hardware_P.HILInitialize_DOEnter && is_switching)) {
      result = hil_write_digital(template_hardware_DW.HILInitialize_Card,
        &template_hardware_P.HILInitialize_DOChannels, 1U, (t_boolean *)
        &template_hardware_P.HILInitialize_DOInitial);
      if (result < 0) {
        msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
          (_rt_error_message));
        rtmSetErrorStatus(template_hardware_M, _rt_error_message);
        return;
      }
    }

    if (template_hardware_P.HILInitialize_DOReset) {
      result = hil_watchdog_set_digital_expiration_state
        (template_hardware_DW.HILInitialize_Card,
         &template_hardware_P.HILInitialize_DOChannels, 1U, (const
          t_digital_state *) &template_hardware_P.HILInitialize_DOWatchdog);
      if (result < 0) {
        msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
          (_rt_error_message));
        rtmSetErrorStatus(template_hardware_M, _rt_error_message);
        return;
      }
    }

    if ((template_hardware_P.HILInitialize_EIPStart && !is_switching) ||
        (template_hardware_P.HILInitialize_EIPEnter && is_switching)) {
      template_hardware_DW.HILInitialize_QuadratureModes[0] =
        template_hardware_P.HILInitialize_EIQuadrature;
      template_hardware_DW.HILInitialize_QuadratureModes[1] =
        template_hardware_P.HILInitialize_EIQuadrature;
      result = hil_set_encoder_quadrature_mode
        (template_hardware_DW.HILInitialize_Card,
         template_hardware_P.HILInitialize_EIChannels, 2U,
         (t_encoder_quadrature_mode *)
         &template_hardware_DW.HILInitialize_QuadratureModes[0]);
      if (result < 0) {
        msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
          (_rt_error_message));
        rtmSetErrorStatus(template_hardware_M, _rt_error_message);
        return;
      }
    }

    if ((template_hardware_P.HILInitialize_EIStart && !is_switching) ||
        (template_hardware_P.HILInitialize_EIEnter && is_switching)) {
      template_hardware_DW.HILInitialize_InitialEICounts[0] =
        template_hardware_P.HILInitialize_EIInitial;
      template_hardware_DW.HILInitialize_InitialEICounts[1] =
        template_hardware_P.HILInitialize_EIInitial;
      result = hil_set_encoder_counts(template_hardware_DW.HILInitialize_Card,
        template_hardware_P.HILInitialize_EIChannels, 2U,
        &template_hardware_DW.HILInitialize_InitialEICounts[0]);
      if (result < 0) {
        msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
          (_rt_error_message));
        rtmSetErrorStatus(template_hardware_M, _rt_error_message);
        return;
      }
    }

    if ((template_hardware_P.HILInitialize_OOStart && !is_switching) ||
        (template_hardware_P.HILInitialize_OOEnter && is_switching)) {
      result = hil_write_other(template_hardware_DW.HILInitialize_Card,
        template_hardware_P.HILInitialize_OOChannels, 3U,
        template_hardware_P.HILInitialize_OOInitial);
      if (result < 0) {
        msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
          (_rt_error_message));
        rtmSetErrorStatus(template_hardware_M, _rt_error_message);
        return;
      }
    }

    if (template_hardware_P.HILInitialize_OOReset) {
      result = hil_watchdog_set_other_expiration_state
        (template_hardware_DW.HILInitialize_Card,
         template_hardware_P.HILInitialize_OOChannels, 3U,
         template_hardware_P.HILInitialize_OOWatchdog);
      if (result < 0) {
        msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
          (_rt_error_message));
        rtmSetErrorStatus(template_hardware_M, _rt_error_message);
        return;
      }
    }
  }

  /* Start for S-Function (hil_read_encoder_timebase_block): '<Root>/HIL Read Encoder Timebase' */

  /* S-Function Block: template_hardware/HIL Read Encoder Timebase (hil_read_encoder_timebase_block) */
  {
    t_error result;
    result = hil_task_create_encoder_reader
      (template_hardware_DW.HILInitialize_Card,
       template_hardware_P.HILReadEncoderTimebase_SamplesI,
       &template_hardware_P.HILReadEncoderTimebase_Channels, 1,
       &template_hardware_DW.HILReadEncoderTimebase_Task);
    if (result >= 0) {
      result = hil_task_set_buffer_overflow_mode
        (template_hardware_DW.HILReadEncoderTimebase_Task,
         (t_buffer_overflow_mode)
         (template_hardware_P.HILReadEncoderTimebase_Overflow - 1));
    }

    if (result < 0) {
      msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
        (_rt_error_message));
      rtmSetErrorStatus(template_hardware_M, _rt_error_message);
    }
  }

  /* Start for DiscretePulseGenerator: '<Root>/Pulse Generator' */
  template_hardware_DW.clockTickCounter = 0;

  /* Start for TransportDelay: '<Root>/Transport Delay' */
  template_hardware_DW.TransportDelay_RWORK[0] = 0.0;
  template_hardware_DW.TransportDelay_IWORK[0] = 0;
  template_hardware_DW.TransportDelay_IWORK[1] = 0;
  template_hardware_DW.TransportDelay_IWORK[2] = 0;
  template_hardware_DW.TransportDelay_IWORK[3] = 1024;
  template_hardware_DW.TransportDelay_PWORK[0] =
    &template_hardware_DW.TransportDelay_RWORK[1];
  ((real_T *)template_hardware_DW.TransportDelay_PWORK[0])[0] =
    template_hardware_P.TransportDelay_InitOutput;
  ((real_T *)template_hardware_DW.TransportDelay_PWORK[0])[1024] =
    template_hardware_M->Timing.t[0];

  /* InitializeConditions for StateSpace: '<S1>/Internal' */
  template_hardware_X.Internal_CSTATE =
    template_hardware_P.Internal_InitialCondition;
}

/* Model terminate function */
void template_hardware_terminate(void)
{
  /* Terminate for S-Function (hil_initialize_block): '<Root>/HIL Initialize' */

  /* S-Function Block: template_hardware/HIL Initialize (hil_initialize_block) */
  {
    t_boolean is_switching;
    t_int result;
    t_uint32 num_final_analog_outputs = 0;
    t_uint32 num_final_digital_outputs = 0;
    t_uint32 num_final_other_outputs = 0;
    hil_task_stop_all(template_hardware_DW.HILInitialize_Card);
    hil_monitor_stop_all(template_hardware_DW.HILInitialize_Card);
    is_switching = false;
    if ((template_hardware_P.HILInitialize_AOTerminate && !is_switching) ||
        (template_hardware_P.HILInitialize_AOExit && is_switching)) {
      num_final_analog_outputs = 1U;
    } else {
      num_final_analog_outputs = 0;
    }

    if ((template_hardware_P.HILInitialize_DOTerminate && !is_switching) ||
        (template_hardware_P.HILInitialize_DOExit && is_switching)) {
      num_final_digital_outputs = 1U;
    } else {
      num_final_digital_outputs = 0;
    }

    if ((template_hardware_P.HILInitialize_OOTerminate && !is_switching) ||
        (template_hardware_P.HILInitialize_OOExit && is_switching)) {
      num_final_other_outputs = 3U;
    } else {
      num_final_other_outputs = 0;
    }

    if (0
        || num_final_analog_outputs > 0
        || num_final_digital_outputs > 0
        || num_final_other_outputs > 0
        ) {
      /* Attempt to write the final outputs atomically (due to firmware issue in old Q2-USB). Otherwise write channels individually */
      result = hil_write(template_hardware_DW.HILInitialize_Card
                         , &template_hardware_P.HILInitialize_AOChannels,
                         num_final_analog_outputs
                         , NULL, 0
                         , &template_hardware_P.HILInitialize_DOChannels,
                         num_final_digital_outputs
                         , template_hardware_P.HILInitialize_OOChannels,
                         num_final_other_outputs
                         , &template_hardware_P.HILInitialize_AOFinal
                         , NULL
                         , (t_boolean *)
                         &template_hardware_P.HILInitialize_DOFinal
                         , template_hardware_P.HILInitialize_OOFinal
                         );
      if (result == -QERR_HIL_WRITE_NOT_SUPPORTED) {
        t_error local_result;
        result = 0;

        /* The hil_write operation is not supported by this card. Write final outputs for each channel type */
        if (num_final_analog_outputs > 0) {
          local_result = hil_write_analog
            (template_hardware_DW.HILInitialize_Card,
             &template_hardware_P.HILInitialize_AOChannels,
             num_final_analog_outputs,
             &template_hardware_P.HILInitialize_AOFinal);
          if (local_result < 0) {
            result = local_result;
          }
        }

        if (num_final_digital_outputs > 0) {
          local_result = hil_write_digital
            (template_hardware_DW.HILInitialize_Card,
             &template_hardware_P.HILInitialize_DOChannels,
             num_final_digital_outputs, (t_boolean *)
             &template_hardware_P.HILInitialize_DOFinal);
          if (local_result < 0) {
            result = local_result;
          }
        }

        if (num_final_other_outputs > 0) {
          local_result = hil_write_other(template_hardware_DW.HILInitialize_Card,
            template_hardware_P.HILInitialize_OOChannels,
            num_final_other_outputs, template_hardware_P.HILInitialize_OOFinal);
          if (local_result < 0) {
            result = local_result;
          }
        }

        if (result < 0) {
          msg_get_error_messageA(NULL, result, _rt_error_message, sizeof
            (_rt_error_message));
          rtmSetErrorStatus(template_hardware_M, _rt_error_message);
        }
      }
    }

    hil_task_delete_all(template_hardware_DW.HILInitialize_Card);
    hil_monitor_delete_all(template_hardware_DW.HILInitialize_Card);
    hil_close(template_hardware_DW.HILInitialize_Card);
    template_hardware_DW.HILInitialize_Card = NULL;
  }
}

/*========================================================================*
 * Start of Classic call interface                                        *
 *========================================================================*/

/* Solver interface called by GRT_Main */
#ifndef USE_GENERATED_SOLVER

void rt_ODECreateIntegrationData(RTWSolverInfo *si)
{
  UNUSED_PARAMETER(si);
  return;
}                                      /* do nothing */

void rt_ODEDestroyIntegrationData(RTWSolverInfo *si)
{
  UNUSED_PARAMETER(si);
  return;
}                                      /* do nothing */

void rt_ODEUpdateContinuousStates(RTWSolverInfo *si)
{
  UNUSED_PARAMETER(si);
  return;
}                                      /* do nothing */

#endif

void MdlOutputs(int_T tid)
{
  template_hardware_output();
  UNUSED_PARAMETER(tid);
}

void MdlUpdate(int_T tid)
{
  template_hardware_update();
  UNUSED_PARAMETER(tid);
}

void MdlInitializeSizes(void)
{
}

void MdlInitializeSampleTimes(void)
{
}

void MdlInitialize(void)
{
}

void MdlStart(void)
{
  template_hardware_initialize();
}

void MdlTerminate(void)
{
  template_hardware_terminate();
}

/* Registration function */
RT_MODEL_template_hardware_T *template_hardware(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* initialize real-time model */
  (void) memset((void *)template_hardware_M, 0,
                sizeof(RT_MODEL_template_hardware_T));

  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&template_hardware_M->solverInfo,
                          &template_hardware_M->Timing.simTimeStep);
    rtsiSetTPtr(&template_hardware_M->solverInfo, &rtmGetTPtr
                (template_hardware_M));
    rtsiSetStepSizePtr(&template_hardware_M->solverInfo,
                       &template_hardware_M->Timing.stepSize0);
    rtsiSetdXPtr(&template_hardware_M->solverInfo, &template_hardware_M->derivs);
    rtsiSetContStatesPtr(&template_hardware_M->solverInfo, (real_T **)
                         &template_hardware_M->contStates);
    rtsiSetNumContStatesPtr(&template_hardware_M->solverInfo,
      &template_hardware_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&template_hardware_M->solverInfo,
      &template_hardware_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&template_hardware_M->solverInfo,
      &template_hardware_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&template_hardware_M->solverInfo,
      &template_hardware_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&template_hardware_M->solverInfo, (boolean_T**)
      &template_hardware_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&template_hardware_M->solverInfo, (&rtmGetErrorStatus
      (template_hardware_M)));
    rtsiSetRTModelPtr(&template_hardware_M->solverInfo, template_hardware_M);
  }

  rtsiSetSimTimeStep(&template_hardware_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&template_hardware_M->solverInfo, false);
  rtsiSetIsContModeFrozen(&template_hardware_M->solverInfo, false);
  template_hardware_M->intgData.f[0] = template_hardware_M->odeF[0];
  template_hardware_M->contStates = ((real_T *) &template_hardware_X);
  template_hardware_M->contStateDisabled = ((boolean_T *)
    &template_hardware_XDis);
  template_hardware_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&template_hardware_M->solverInfo, (void *)
                    &template_hardware_M->intgData);
  rtsiSetSolverName(&template_hardware_M->solverInfo,"ode1");

  /* Initialize timing info */
  {
    int_T *mdlTsMap = template_hardware_M->Timing.sampleTimeTaskIDArray;
    mdlTsMap[0] = 0;
    mdlTsMap[1] = 1;
    template_hardware_M->Timing.sampleTimeTaskIDPtr = (&mdlTsMap[0]);
    template_hardware_M->Timing.sampleTimes =
      (&template_hardware_M->Timing.sampleTimesArray[0]);
    template_hardware_M->Timing.offsetTimes =
      (&template_hardware_M->Timing.offsetTimesArray[0]);

    /* task periods */
    template_hardware_M->Timing.sampleTimes[0] = (0.0);
    template_hardware_M->Timing.sampleTimes[1] = (0.001);

    /* task offsets */
    template_hardware_M->Timing.offsetTimes[0] = (0.0);
    template_hardware_M->Timing.offsetTimes[1] = (0.0);
  }

  rtmSetTPtr(template_hardware_M, &template_hardware_M->Timing.tArray[0]);

  {
    int_T *mdlSampleHits = template_hardware_M->Timing.sampleHitArray;
    mdlSampleHits[0] = 1;
    mdlSampleHits[1] = 1;
    template_hardware_M->Timing.sampleHits = (&mdlSampleHits[0]);
  }

  rtmSetTFinal(template_hardware_M, 60.0);
  template_hardware_M->Timing.stepSize0 = 0.001;
  template_hardware_M->Timing.stepSize1 = 0.001;

  /* External mode info */
  template_hardware_M->Sizes.checksums[0] = (1090458528U);
  template_hardware_M->Sizes.checksums[1] = (1770386070U);
  template_hardware_M->Sizes.checksums[2] = (3561987011U);
  template_hardware_M->Sizes.checksums[3] = (2338790977U);

  {
    static const sysRanDType rtAlwaysEnabled = SUBSYS_RAN_BC_ENABLE;
    static RTWExtModeInfo rt_ExtModeInfo;
    static const sysRanDType *systemRan[1];
    template_hardware_M->extModeInfo = (&rt_ExtModeInfo);
    rteiSetSubSystemActiveVectorAddresses(&rt_ExtModeInfo, systemRan);
    systemRan[0] = &rtAlwaysEnabled;
    rteiSetModelMappingInfoPtr(template_hardware_M->extModeInfo,
      &template_hardware_M->SpecialInfo.mappingInfo);
    rteiSetChecksumsPtr(template_hardware_M->extModeInfo,
                        template_hardware_M->Sizes.checksums);
    rteiSetTPtr(template_hardware_M->extModeInfo, rtmGetTPtr(template_hardware_M));
  }

  template_hardware_M->solverInfoPtr = (&template_hardware_M->solverInfo);
  template_hardware_M->Timing.stepSize = (0.001);
  rtsiSetFixedStepSize(&template_hardware_M->solverInfo, 0.001);
  rtsiSetSolverMode(&template_hardware_M->solverInfo, SOLVER_MODE_SINGLETASKING);

  /* block I/O */
  template_hardware_M->blockIO = ((void *) &template_hardware_B);

  {
    template_hardware_B.y_m = 0.0;
    template_hardware_B.r = 0.0;
    template_hardware_B.y_s = 0.0;
    template_hardware_B.TransportDelay = 0.0;
    template_hardware_B.Sum = 0.0;
    template_hardware_B.u = 0.0;
    template_hardware_B.Internal = 0.0;
  }

  /* parameters */
  template_hardware_M->defaultParam = ((real_T *)&template_hardware_P);

  /* states (continuous) */
  {
    real_T *x = (real_T *) &template_hardware_X;
    template_hardware_M->contStates = (x);
    (void) memset((void *)&template_hardware_X, 0,
                  sizeof(X_template_hardware_T));
  }

  /* disabled states */
  {
    boolean_T *xdis = (boolean_T *) &template_hardware_XDis;
    template_hardware_M->contStateDisabled = (xdis);
    (void) memset((void *)&template_hardware_XDis, 0,
                  sizeof(XDis_template_hardware_T));
  }

  /* states (dwork) */
  template_hardware_M->dwork = ((void *) &template_hardware_DW);
  (void) memset((void *)&template_hardware_DW, 0,
                sizeof(DW_template_hardware_T));
  template_hardware_DW.HILInitialize_FilterFrequency[0] = 0.0;
  template_hardware_DW.HILInitialize_FilterFrequency[1] = 0.0;

  {
    int32_T i;
    for (i = 0; i < 2049; i++) {
      template_hardware_DW.TransportDelay_RWORK[i] = 0.0;
    }
  }

  /* data type transition information */
  {
    static DataTypeTransInfo dtInfo;
    (void) memset((char_T *) &dtInfo, 0,
                  sizeof(dtInfo));
    template_hardware_M->SpecialInfo.mappingInfo = (&dtInfo);
    dtInfo.numDataTypes = 21;
    dtInfo.dataTypeSizes = &rtDataTypeSizes[0];
    dtInfo.dataTypeNames = &rtDataTypeNames[0];

    /* Block I/O transition table */
    dtInfo.BTransTable = &rtBTransTable;

    /* Parameters transition table */
    dtInfo.PTransTable = &rtPTransTable;
  }

  /* Initialize Sizes */
  template_hardware_M->Sizes.numContStates = (1);/* Number of continuous states */
  template_hardware_M->Sizes.numPeriodicContStates = (0);
                                      /* Number of periodic continuous states */
  template_hardware_M->Sizes.numY = (0);/* Number of model outputs */
  template_hardware_M->Sizes.numU = (0);/* Number of model inputs */
  template_hardware_M->Sizes.sysDirFeedThru = (0);/* The model is not direct feedthrough */
  template_hardware_M->Sizes.numSampTimes = (2);/* Number of sample times */
  template_hardware_M->Sizes.numBlocks = (10);/* Number of blocks */
  template_hardware_M->Sizes.numBlockIO = (7);/* Number of block outputs */
  template_hardware_M->Sizes.numBlockPrms = (99);/* Sum of parameter "widths" */
  return template_hardware_M;
}

/*========================================================================*
 * End of Classic call interface                                          *
 *========================================================================*/
