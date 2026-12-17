/*!
\file   CiA402Object.h
\brief  CANOpen CiA402 Object define
\author Dong-hyun Lee, phenom8305@gmail.com
\date   2019. 06. 17
\version  1.0.0
*/

#ifndef DTCORE_ETHERCAT_CIA402OBJECT_H_
#define DTCORE_ETHERCAT_CIA402OBJECT_H_

/****** DSP 402 Object Index ******/
/** Device Control Objects **/
#define DC_CWORD 0x6040           // Controlword (UNSIGNED16)
#define DC_SWORD 0x6041           // Statusword (UNSIGNED16)
#define DC_QSTOP_OPT 0x605A       // Quick stop option code (INTEGER16)
#define DC_SHUTDWN_OPT 0x605B     // Shutdown option code (INTEGER16)
#define DC_DIS_OP_OPT 0x605C      // Disable operation option code (INTEGER16)
#define DC_HALT_OPT 0x605D        // Halt option code (INTEGER16)
#define DC_FAULT_REACT_OPT 0x605E // Fault reaction option code (INTEGER16)
#define DC_ERR_CODE 0x603F        // Error code (UNSIGNED16)

// Controlword State
#define CTRL_SHUTDOWN 0x6
#define CTRL_SWITCH_ON 0x7
#define CTRL_DISABLE_VOLT 0x0
#define CTRL_QUICK_STOP 0x2
#define CTRL_OP_QUICK_STOP 0xB
#define CTRL_DISABLE_OP 0x7
#define CTRL_ENABLE_OP 0xF
#define CTRL_FAULT_RESET 0x80

// Controlword Op mode
#define CTRL_HALT 0x100
#define CTRL_HOME_START 0x10
#define CTRL_NEW_POINT 0x10
#define CTRL_CHANGE_NOW 0x20
#define CTRL_REL_MOVE 0x40
#define CTRL_NEW_POINT_BUF 0x2000
#define CTRL_ENABLE_IP 0x10

// Statusword State interpret
#define STAT_NOT_READY_SW_ON1 0x0000
#define STAT_NOT_READY_SW_ON2 0x0020
#define STAT_SW_DISABLED1 0x0040
#define STAT_SW_DISABLED2 0x0060
#define STAT_READY_SW_ON 0x0021
#define STAT_SW_ON 0x0023
#define STAT_OP_ENABLED 0x0027
#define STAT_QSTOP_ACTIVE 0x0007
#define STAT_FAULT_REACT1 0x000F
#define STAT_FAULT_REACT2 0x002F
#define STAT_FAULT1 0x0008
#define STAT_FAULT2 0x0028

// Statusword State Operation Mode
#define STAT_TGT_REACHED (1 << 10)
#define STAT_HOMING_ATTAINED (1 << 12)
#define STAT_NEW_POINT (1 << 12)
#define STAT_SPEED_ZERO (1 << 12)
#define STAT_HOMING_ERR (1 << 13)
#define STAT_FF_ERR (1 << 13)

/** Modes of Operation Objects **/
#define MO_MODE_OP 0x6060      // Modes of operation (INTEGER8)
#define MO_MODE_OP_DISP 0x6061 // Modes of operation display (INTEGER8)

#define MODE_NO_MODE -1
#define MODE_PROFILED_POS 1
#define MODE_PROFILED_VELO 3
#define MODE_TORQ_PROFILED 4
#define MODE_HOMING 6
#define MODE_INTERPOLATED_POS 7
#define MODE_CYCLIC_SYNC_POS 8
#define MODE_CYCLIC_SYNC_VELO 9
#define MODE_CYCLIC_SYNC_TORQ 10

/** Position Control Function Objects **/
#define PC_POS_DMD 0x6062        // Position demand value (INTEGER32)
#define PC_POS_ACT_IU 0x6063     // Position actual value internal uint (INTEGER32)
#define PC_POS_ACT 0x6064        // Position actual value user Unit (INTEGER32)
#define PC_FL_ERR_WIN 0x6065     // Following error window (UNSIGNED32)
#define PC_FL_ERR_TIMEOUT 0x6066 // Following error time out (UNSIGNED16)
#define PC_POS_WIN 0x6067        // Position window (UNSIGNED32)
#define PC_POS_WIN_TIME 0x6068   // Position window time (UNSIGNED16)
#define PC_FL_ERR_ACT 0x60F4     // Following error actual value (INTEGER32)
#define PC_CTRL_EFFORT 0x60FA    // Control effort (INTEGER32)
#define PC_POS_DMD_INC 0x60FC    // Position demand internal value - increments (INTEGER32)
#define PC_AUX_POS_ACT 0x60E4    // additional position actual value (INTEGER32)

/** Profiled Position Objects **/
#define PP_TGT_POS 0x607A          // Target position (INTEGER32)
#define PP_POS_LIMIT 0x607B        // Position range limit (INTEGER32)
#define PP_POS_LIMIT_MIN 0x1       // Position Min limit (INTEGER32)
#define PP_POS_LIMIT_MAX 0x2       // Position Max limit (INTEGER32)
#define PP_SW_POS_LIMIT 0x607D     // Software position limit (INTEGER32)
#define PP_SW_POS_LIMIT_MIN 0x1    // Position Min limit (INTEGER32)
#define PP_SW_POS_LIMIT_MAX 0x2    // Position Max limit (INTEGER32)
#define PP_MAX_PROF_VELO 0x607F    // Max profile velocity (UNSIGNED32)
#define PP_MAX_MOTOR_SPEED 0x6080  // Max Motor Speed (UNSIGNED32)
#define PP_PROF_VELO 0x6081        // Profile velocity (UNSIGNED32)
#define PP_END_VELO 0x6082         // End velocity (not yet implemented)
#define PP_PROF_ACCL 0x6083        // Profile acceleration (UNSIGNED32)
#define PP_PROF_DECL 0x6084        // Profile deceleration (UNSIGNED32)
#define PP_QUICK_STOP_DECL 0x6085  // Quick stop deceleration (UNSIGNED32)
#define PP_MOTION_PROF_TYPE 0x6086 // Motion profile type (INTEGER16)
#define PP_MAX_ACCL 0x60C5         // Max Acceleration (UNSIGNED32)
#define PP_MAX_DECL 0x60C6         // Max Deceleration (UNSIGNED32)

/** Interpolated Position Objects **/
#define IP_SUB_MODE 0x60C0       // Interpolation sub mode select (INTEGER16)
#define IP_DATA_REC 0x60C1       // Interpolation data record (INTEGER32)?
#define IP_TIME_PERIOD 0x60C2    // Interpolation time period
#define IP_TIME_PERIOD_UNIT 0x1  // Interpolation time unit (UNSIGNED8), Range:1~255, default:1, 1ms
                                 // @IP_TIME_PERIOD_INDEX:-3
#define IP_TIME_PERIOD_INDEX 0x2 // Interpolation time index (INTEGER8), Range:63~-128, default:-3->[ms]
#define IP_SYNC_DEFINE 0x60C3    // Interpolation sync definition
#define IP_DATA_CONFIG 0x60C4    // Interpolation data configuration

/** Profiled Velocity Objects **/
#define PV_VELO_SEN_ACT 0x6069  // Velocity sensor actual value (INTEGER32)
#define PV_SEN_SELECT 0x606A    // Sensor selection code (INTEGER16)
#define PV_VELO_DMD 0x606B      // Velocity demand value (INTEGER32)
#define PV_VELO_ACT 0x606C      // Velocity actual value (INTEGER32)
#define PV_VELO_WIN 0x606D      // Velocity window (UNSIGNED16)
#define PV_VELO_WIN_TIME 0x606E // Velocity window time (UNSIGNED16)
#define PV_VELO_TH 0x606F       // Velocity threshold (UNSIGNED16)
#define PV_VELO_TH_TIME 0x6070  // Velocity threshold time (UNSIGNED16)
#define PV_TGT_VELO 0x60FF      // Target velocity (INTEGER32)

/** Profiled Torque Mode Objects **/
#define PT_TGT_TORQ 0x6071      // Target torque (INTEGER16)
#define PT_MAX_TORQ 0x6072      // Max torque (UNSIGNED16)
#define PT_MAX_CURR 0x6073      // Max Current (UNSIGNED16)
#define PT_TORQ_DMD 0x6074      // Torque Demand value (INTEGER16)
#define PT_MOT_RATE_CURR 0x6075 // Motor Rate Current (UNSIGNED32)
#define PT_MOT_RATE_TORQ 0x6076 // Motor Rate Torque (UNSIGNED32)
#define PT_TORQ_ACT 0x6077      // Torque Actual value (INTEGER16)
#define PT_CURR_ACT 0x6078      // Current Actual value (INTEGER16)
#define PT_DC_LINK_VOLT 0x6079  // DC Link Circuit Voltage (UNSIGNED32)
#define PT_TORQ_SLOPE 0x6087    // Torque slope (UNSIGNED32)
#define PT_TORQ_PRO_TYPE 0x6088 // Torque profile type (INTEGER16)

/** Homing Mode Objects **/
#define HM_OFFSET 0x607C     // Home offset (INTEGER32)
#define HM_METHOD 0x6098     // Homing method (INTEGER8)
#define HM_SPEEDS 0x6099     // Homing speeds (Array, UNSIGNED32)
#define HM_SPEEDS_SWITCH 0x1 // Speed during search for switch (UNSIGNED32)
#define HM_SPEEDS_ZERO 0x2   // Speed during search for zero (UNSIGNED32)
#define HM_ACC 0x609A        // Homing acceleration (UNSIGNED32)

/** Cyclic Sync Position Mode Objects **/
#define CS_POS_OFFSET 0x60B0  // Position Offset (INTEGER32)
#define CS_VELO_OFFSET 0x60B1 // Velocity Offset (INTEGER32)
#define CS_TORQ_OFFSET 0x60B2 // Torque Offset (INTEGER16)

/** Touch Probe Functionality Objects **/
#define TP_FUNC 0x60B8      // Touch Probe Function
#define TP_STATUS 0x60B9    // Touch Probe Status
#define TP_1POS_EDGE 0x60BA // Touch Probe 1 Positive Edge
#define TP_1NEG_EDGE 0x60BB // Touch Probe 1 Negative Edge
#define TP_2POS_EDGE 0x60BC // Touch Probe 2 Positive Edge
#define TP_2NEG_EDGE 0x60BD // Touch Probe 2 Negative Edge

/** Drive Data Objects **/
#define DIGI_INPUT 0x60FD  // Digital inputs (UNSIGNED32)
#define DIGI_OUTPUT 0x60FE // Digital outputs (UNSIGNED32)
#define DIGI_INPUT2 0x6130 // Digital inputs (UNSIGNED32)

/** Temperature **/
#define TEMP_INVERTER 0x6120 // Inverter temperature
#define TEMP_MCU 0x6121      // MCU temperature

/** Elmo Object **/
#define MCU_TEMP 0x2200
#define INVERTER_TEMP 0x2201
#define PRESSURE_SENSOR 0x2202
#define INPUT_VOLTAGE 0x2203

#define ELMO_ANALOG_mVOLT 0x1
#define ELMO_ANALOG_4095 0x2
#define ELMO_AUX_POS 0x20A0 // Auxiliary position actual value
#endif                      // DTCORE_ETHERCAT_CIA402OBJECT_H_
