/*!
\file       ecHmc3Axis.hpp
\brief      EtherCAT Hmc3Axis Slave Class using igh EtherCAT master (header-only)
\author     myungjin.kim, myungjin.kim@hyundai.com
\date       2026. 01. 27
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECHMC3AXIS_H_
#define DTCORE_ETHERCAT_ECHMC3AXIS_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
// Standard CiA402 object indices (control word, target position, etc.) are defined once in
// CiA402Object.h (DC_CWORD, PP_TGT_POS, ...) and reused here instead of being redefined
// locally -- this file previously redefined the same objects under different names
// (CONTROL_WORD, TARGET_POSITION, ...) which happened to collide byte-for-byte with
// ecPanasonicDrivePdoMap.h's identically-named macros.
#include "dtCore/src/dtEtherCAT/CiA402Object.h"
#include "dtCore/src/dtEtherCAT/ecDriveParam.h"
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* Public(Exported) Macro ---------------------------------------------------*/
#define HMC3AXIS_OBJ(C1, C2) (0x3000 + (C1 - 65) * 26 + (C2 - 65))
#define HMCDRIVE_OBJ(C1, C2) (0x3000 + (C1 - 65) * 26 + (C2 - 65))
#define NUM_OF_AXIS 3

#define HMC_VENDOR_ID 0x00000a16
#define HMC_PRODUCT_CODE 0x10003101
#define HMC_DC_ASSIGN_ACTIVATE 0x0700
#define HMC_SAFETY_PRODUCT_CODE 0x10003102

// HMC-specific custom safety-protocol object (not part of standard CiA402)
#define SAFETY_DATA 0x6610
#define SUB_INC_ACTUAL 0x1
#define SUB_ABS_ACTUAL_H 0x2
#define SUB_ABS_ACTUAL_L 0x3
#define SUB_LU 0x4
#define SUB_LV 0x5
#define SUB_LW 0x6
#define SUB_DUMMY_1 0x7
#define SUB_DUMMY_2 0x8
#define SUB_TIME_STAMP 0x9
#define SUB_CRC32 0xA

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
/* Master 0, Slave 0, "ECAT_multi_axis_DC_motor drive"
 * Vendor ID:       0x00000a16
 * Product code:    0x10003101, 0x10003102 (Safety)
 * Revision number: 0x00000001
 */
inline ec_pdo_entry_info_t ecHmc3Axis_pdo_entries[] = {
    {DIGI_OUTPUT, 0x00, 32},
    {PP_TGT_POS, 0x00, 32},
    {PV_TGT_VELO, 0x00, 32},
    {PT_TGT_TORQ, 0x00, 16},
    {PT_MAX_TORQ, 0x00, 16},
    {DC_CWORD, 0x00, 16},
    {MO_MODE_OP, 0x00, 8},
    {0x0000, 0x00, 8}, /* Gap */
    {DIGI_OUTPUT + 0x0800, 0x00, 32},
    {PP_TGT_POS + 0x0800, 0x00, 32},
    {PV_TGT_VELO + 0x0800, 0x00, 32},
    {PT_TGT_TORQ + 0x0800, 0x00, 16},
    {PT_MAX_TORQ + 0x0800, 0x00, 16},
    {DC_CWORD + 0x0800, 0x00, 16},
    {MO_MODE_OP + 0x0800, 0x00, 8},
    {0x0800, 0x00, 8},
    {DIGI_OUTPUT + 0x1000, 0x00, 32},
    {PP_TGT_POS + 0x1000, 0x00, 32},
    {PV_TGT_VELO + 0x1000, 0x00, 32},
    {PT_TGT_TORQ + 0x1000, 0x00, 16},
    {PT_MAX_TORQ + 0x1000, 0x00, 16},
    {DC_CWORD + 0x1000, 0x00, 16},
    {MO_MODE_OP + 0x1000, 0x00, 8},
    {0x1000, 0x00, 8},
    {PC_AUX_POS_ACT, 0x00, 32},
    {DIGI_INPUT, 0x00, 32},
    {PC_POS_ACT, 0x00, 32},
    {PT_TORQ_ACT, 0x00, 16},
    {DC_SWORD, 0x00, 16},
    {MO_MODE_OP_DISP, 0x00, 8},
    {0x0000, 0x00, 8}, /* Gap */
    {PC_AUX_POS_ACT + 0x0800, 0x00, 32},
    {DIGI_INPUT + 0x0800, 0x00, 32},
    {PC_POS_ACT + 0x0800, 0x00, 32},
    {PT_TORQ_ACT + 0x0800, 0x00, 16},
    {DC_SWORD + 0x0800, 0x00, 16},
    {MO_MODE_OP_DISP + 0x0800, 0x00, 8},
    {0x0800, 0x00, 8},
    {PC_AUX_POS_ACT + 0x1000, 0x00, 32},
    {DIGI_INPUT + 0x1000, 0x00, 32},
    {PC_POS_ACT + 0x1000, 0x00, 32},
    {PT_TORQ_ACT + 0x1000, 0x00, 16},
    {DC_SWORD + 0x1000, 0x00, 16},
    {MO_MODE_OP_DISP + 0x1000, 0x00, 8},
    {0x1000, 0x00, 8},
};

inline ec_pdo_info_t ecHmc3Axis_pdos[] = {
    // RXPDO #1
    {0x160D, 1, ecHmc3Axis_pdo_entries + 0},
    {0x1605, 7, ecHmc3Axis_pdo_entries + 1},
    // RXPDO #2
    {0x161D, 1, ecHmc3Axis_pdo_entries + 8},
    {0x1615, 7, ecHmc3Axis_pdo_entries + 9},
    // RXPDO #3
    {0x162D, 1, ecHmc3Axis_pdo_entries + 16},
    {0x1625, 7, ecHmc3Axis_pdo_entries + 17},
    // TXPDO #1
    {0x1A0E, 1, ecHmc3Axis_pdo_entries + 24},
    {0x1A0C, 1, ecHmc3Axis_pdo_entries + 25},
    {0x1A02, 5, ecHmc3Axis_pdo_entries + 26},
    // TXPDO #2
    {0x1A1E, 1, ecHmc3Axis_pdo_entries + 31},
    {0x1A1C, 1, ecHmc3Axis_pdo_entries + 32},
    {0x1A12, 5, ecHmc3Axis_pdo_entries + 33},
    // TXPDO #3
    {0x1A2E, 1, ecHmc3Axis_pdo_entries + 38},
    {0x1A2C, 1, ecHmc3Axis_pdo_entries + 39},
    {0x1A22, 5, ecHmc3Axis_pdo_entries + 40},
};

inline ec_sync_info_t ecHmc3Axis_syncs[] = {
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 6, ecHmc3Axis_pdos + 0, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 9, ecHmc3Axis_pdos + 6, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

inline ec_pdo_entry_info_t ecHmc3Axis_safety_pdo_entries[] = {
    // RXPDO 60B
    {DIGI_OUTPUT, 0x00, 32},
    {PP_TGT_POS, 0x00, 32},
    {PV_TGT_VELO, 0x00, 32},
    {PT_TGT_TORQ, 0x00, 16},
    {PT_MAX_TORQ, 0x00, 16},
    {DC_CWORD, 0x00, 16},
    {MO_MODE_OP, 0x00, 8},
    {0x0000, 0x00, 8}, /* Gap */
    {DIGI_OUTPUT + 0x0800, 0x00, 32},
    {PP_TGT_POS + 0x0800, 0x00, 32},
    {PV_TGT_VELO + 0x0800, 0x00, 32},
    {PT_TGT_TORQ + 0x0800, 0x00, 16},
    {PT_MAX_TORQ + 0x0800, 0x00, 16},
    {DC_CWORD + 0x0800, 0x00, 16},
    {MO_MODE_OP + 0x0800, 0x00, 8},
    {0x0000, 0x00, 8}, /* Gap */
    {DIGI_OUTPUT + 0x1000, 0x00, 32},
    {PP_TGT_POS + 0x1000, 0x00, 32},
    {PV_TGT_VELO + 0x1000, 0x00, 32},
    {PT_TGT_TORQ + 0x1000, 0x00, 16},
    {PT_MAX_TORQ + 0x1000, 0x00, 16},
    {DC_CWORD + 0x1000, 0x00, 16},
    {MO_MODE_OP + 0x1000, 0x00, 8},
    {0x0000, 0x00, 8}, /* Gap */
    // TXPDO 150B
    {PC_AUX_POS_ACT, 0x00, 32},
    {DIGI_INPUT, 0x00, 32},
    {PC_POS_ACT, 0x00, 32},
    {PT_TORQ_ACT, 0x00, 16},
    {DC_SWORD, 0x00, 16},
    {MO_MODE_OP_DISP, 0x00, 8},
    {0x0000, 0x00, 8},                   /* Gap */
    {SAFETY_DATA, SUB_INC_ACTUAL, 32},   /* Incremental Encoder Actual value */
    {SAFETY_DATA, SUB_ABS_ACTUAL_H, 32}, /* Absolute Encoder Actual value high word(63~32) */
    {SAFETY_DATA, SUB_ABS_ACTUAL_L, 32}, /* Absolute Encoder Actual value low word(31~0) */
    {SAFETY_DATA, SUB_LU, 16},           /* U-phase current value */
    {SAFETY_DATA, SUB_LV, 16},           /* V-phase current value */
    {SAFETY_DATA, SUB_LW, 16},           /* W-phase current value */
    {SAFETY_DATA, SUB_DUMMY_1, 16},      /* dummy1 */
    {SAFETY_DATA, SUB_DUMMY_2, 32},      /* dummy2 */
    {SAFETY_DATA, SUB_TIME_STAMP, 32},   /* Sequence Number */
    {SAFETY_DATA, SUB_CRC32, 32},        /* CRC32 */
    {PC_AUX_POS_ACT + 0x0800, 0x00, 32},
    {DIGI_INPUT + 0x0800, 0x00, 32},
    {PC_POS_ACT + 0x0800, 0x00, 32},
    {PT_TORQ_ACT + 0x0800, 0x00, 16},
    {DC_SWORD + 0x0800, 0x00, 16},
    {MO_MODE_OP_DISP + 0x0800, 0x00, 8},
    {0x0000, 0x00, 8},                            /* Gap */
    {SAFETY_DATA + 0x0800, SUB_INC_ACTUAL, 32},   /* Incremental Encoder Actual value */
    {SAFETY_DATA + 0x0800, SUB_ABS_ACTUAL_H, 32}, /* Absolute Encoder Actual value high word(63~32) */
    {SAFETY_DATA + 0x0800, SUB_ABS_ACTUAL_L, 32}, /* Absolute Encoder Actual value low word(31~0) */
    {SAFETY_DATA + 0x0800, SUB_LU, 16},           /* U-phase current value */
    {SAFETY_DATA + 0x0800, SUB_LV, 16},           /* V-phase current value */
    {SAFETY_DATA + 0x0800, SUB_LW, 16},           /* W-phase current value */
    {SAFETY_DATA + 0x0800, SUB_DUMMY_1, 16},      /* dummy1 */
    {SAFETY_DATA + 0x0800, SUB_DUMMY_2, 32},      /* dummy2 */
    {SAFETY_DATA + 0x0800, SUB_TIME_STAMP, 32},   /* Sequence Number */
    {SAFETY_DATA + 0x0800, SUB_CRC32, 32},        /* CRC32 */
    {PC_AUX_POS_ACT + 0x1000, 0x00, 32},
    {DIGI_INPUT + 0x1000, 0x00, 32},
    {PC_POS_ACT + 0x1000, 0x00, 32},
    {PT_TORQ_ACT + 0x1000, 0x00, 16},
    {DC_SWORD + 0x1000, 0x00, 16},
    {MO_MODE_OP_DISP + 0x1000, 0x00, 8},
    {0x0000, 0x00, 8},                            /* Gap */
    {SAFETY_DATA + 0x1000, SUB_INC_ACTUAL, 32},   /* Incremental Encoder Actual value */
    {SAFETY_DATA + 0x1000, SUB_ABS_ACTUAL_H, 32}, /* Absolute Encoder Actual value high word(63~32) */
    {SAFETY_DATA + 0x1000, SUB_ABS_ACTUAL_L, 32}, /* Absolute Encoder Actual value low word(31~0) */
    {SAFETY_DATA + 0x1000, SUB_LU, 16},           /* U-phase current value */
    {SAFETY_DATA + 0x1000, SUB_LV, 16},           /* V-phase current value */
    {SAFETY_DATA + 0x1000, SUB_LW, 16},           /* W-phase current value */
    {SAFETY_DATA + 0x1000, SUB_DUMMY_1, 16},      /* dummy1 */
    {SAFETY_DATA + 0x1000, SUB_DUMMY_2, 32},      /* dummy2 */
    {SAFETY_DATA + 0x1000, SUB_TIME_STAMP, 32},   /* Sequence Number */
    {SAFETY_DATA + 0x1000, SUB_CRC32, 32},        /* CRC32 */
};

inline ec_pdo_info_t ecHmc3Axis_safety_pdos[] = {
    // RXPDO #1
    {0x160D, 1, ecHmc3Axis_safety_pdo_entries + 0},
    {0x1605, 7, ecHmc3Axis_safety_pdo_entries + 1},
    // RXPDO #2
    {0x161D, 1, ecHmc3Axis_safety_pdo_entries + 8},
    {0x1615, 7, ecHmc3Axis_safety_pdo_entries + 9},
    // RXPDO #3
    {0x162D, 1, ecHmc3Axis_safety_pdo_entries + 16},
    {0x1625, 7, ecHmc3Axis_safety_pdo_entries + 17},
    // TXPDO #1
    {0x1A0E, 1, ecHmc3Axis_safety_pdo_entries + 24},
    {0x1A0C, 1, ecHmc3Axis_safety_pdo_entries + 25},
    {0x1A02, 5, ecHmc3Axis_safety_pdo_entries + 26},
    {0x1A0B, 10, ecHmc3Axis_safety_pdo_entries + 31},
    // TXPDO #2
    {0x1A1E, 1, ecHmc3Axis_safety_pdo_entries + 41},
    {0x1A1C, 1, ecHmc3Axis_safety_pdo_entries + 42},
    {0x1A12, 5, ecHmc3Axis_safety_pdo_entries + 43},
    {0x1A1B, 10, ecHmc3Axis_safety_pdo_entries + 48},
    // TXPDO #3
    {0x1A2E, 1, ecHmc3Axis_safety_pdo_entries + 58},
    {0x1A2C, 1, ecHmc3Axis_safety_pdo_entries + 59},
    {0x1A22, 5, ecHmc3Axis_safety_pdo_entries + 60},
    {0x1A2B, 10, ecHmc3Axis_safety_pdo_entries + 65},
};

inline ec_sync_info_t ecHmc3Axis_safety_syncs[] = {
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 6, ecHmc3Axis_safety_pdos + 0, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 12, ecHmc3Axis_safety_pdos + 6, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

//* Public(Exported) Functions -----------------------------------------------*/
class EcHmc3Axis final : public EcSlaveBase
{
public:
    typedef struct PdoOfs_
    {
        int ctrlWord, statWord;
        int tgtPos, tgtVel, tgtTorq, maxTorq;
        int modeOp, modeOpDisp;
        int digiOut, digiIn;
        int absPos, incPos, actTorq, actVel;
        int incrementalActVal, absActVal1, absActVal2;
        int lu, lv, lw, timestamp, crc32;
    } PdoOfs;

public:
    EcHmc3Axis(uint32_t productCode = HMC_PRODUCT_CODE) : EcSlaveBase(HMC_VENDOR_ID, productCode, HMC_DC_ASSIGN_ACTIVATE) {}
    ~EcHmc3Axis() {}

    int8_t RegisterPdo(bool registerSafetyData);
    // returns nullptr if iAxis is out of range
    EcDriveParam *GetDriveParam(uint32_t iAxis)
    {
        return (iAxis < NUM_OF_AXIS) ? &m_drive_param[iAxis] : nullptr;
    }

    // bring in the base's explicit-argument overloads, then delete the zero-arg ones
    // (declaring ServoOn/ServoOff here hides ALL base overloads of that name unless
    // pulled back in with `using` -- without this, the 2-arg calls below would also
    // fail to resolve, not just the zero-arg ones)
    using EcSlaveBase::ServoOff;
    using EcSlaveBase::ServoOn;
    int8_t ServoOn() = delete;
    int8_t ServoOff() = delete;

    // returns -4 if iAxis is out of range (-1..-3 are reserved by EcSlaveBase::ServoOn)
    int8_t ServoOn(uint32_t iAxis)
    {
        if (iAxis >= NUM_OF_AXIS)
        {
            return (-4);
        }
        return (EcSlaveBase::ServoOn(statWord[iAxis], &ctrlWord[iAxis]));
    }

    // returns -4 if iAxis is out of range
    int8_t ServoOff(uint32_t iAxis)
    {
        if (iAxis >= NUM_OF_AXIS)
        {
            return (-4);
        }
        return (EcSlaveBase::ServoOff(statWord[iAxis], &ctrlWord[iAxis]));
    }

    uint32_t GetDigitalInput() { return m_digital_input; }
    uint32_t GetDigitalOutput() { return m_digital_output; }
    void SetDigitalInput(uint32_t value) { m_digital_input = value; }
    void SetDigitalOutput(uint32_t value) { m_digital_output = value; }

    void SetDigitalOutputPort(int port, bool value)
    {
        if (value)
        {
            m_digital_output |= (1 << port);
        }
        else
        {
            m_digital_output &= ~(1 << port);
        }
    }

    bool GetDigitalOutputPort(int port) { return (m_digital_output & (1 << port)); }

    void DisableInterpolation()
    {
        uint8_t buf8 = 0;
        for (uint32_t iAxis = 0; iAxis < NUM_OF_AXIS; iAxis++)
        {
            WriteSdo(0x60C2 + 0x800 * iAxis, 0x1, &buf8, 1);
        }
    }

public:
    PdoOfs ofs[NUM_OF_AXIS]{};
    uint16_t statWord[NUM_OF_AXIS]{};
    uint16_t ctrlWord[NUM_OF_AXIS]{};

private:
    EcDriveParam m_drive_param[NUM_OF_AXIS];
    uint32_t m_digital_input = 0;
    uint32_t m_digital_output = 0;
};

//* EcHmc3Axis implementations -----------------------------------------------*/
inline int8_t EcHmc3Axis::RegisterPdo(bool registerSafetyData)
{
    for (int iAxis = 0; iAxis < NUM_OF_AXIS; iAxis++)
    {
        uint16_t axisOfs = (uint16_t)(0x800 * iAxis);

        if (RegPdoEntry(DIGI_OUTPUT + axisOfs, 0x00, &ofs[iAxis].digiOut) == (-1))
        {
            return (-1);
        }
        if (RegPdoEntry(PP_TGT_POS + axisOfs, 0x00, &ofs[iAxis].tgtPos) == (-1))
        {
            return (-1);
        }
        if (RegPdoEntry(PV_TGT_VELO + axisOfs, 0x00, &ofs[iAxis].tgtVel) == (-1))
        {
            return (-1);
        }
        if (RegPdoEntry(PT_TGT_TORQ + axisOfs, 0x00, &ofs[iAxis].tgtTorq) == (-1))
        {
            return (-1);
        }
        if (RegPdoEntry(PT_MAX_TORQ + axisOfs, 0x00, &ofs[iAxis].maxTorq) == (-1))
        {
            return (-1);
        }
        if (RegPdoEntry(DC_CWORD + axisOfs, 0x00, &ofs[iAxis].ctrlWord) == (-1))
        {
            return (-1);
        }
        if (RegPdoEntry(MO_MODE_OP + axisOfs, 0x00, &ofs[iAxis].modeOp) == (-1))
        {
            return (-1);
        }
        if (RegPdoEntry(DC_SWORD + axisOfs, 0x00, &ofs[iAxis].statWord) == (-1))
        {
            return (-1);
        }
        if (RegPdoEntry(PC_AUX_POS_ACT + axisOfs, 0x00, &ofs[iAxis].absPos) == (-1))
        {
            return (-1);
        }
        // PV_VELO_ACT intentionally left unregistered (matches previous behavior)
        if (RegPdoEntry(PC_POS_ACT + axisOfs, 0x00, &ofs[iAxis].incPos) == (-1))
        {
            return (-1);
        }
        if (RegPdoEntry(PT_TORQ_ACT + axisOfs, 0x00, &ofs[iAxis].actTorq) == (-1))
        {
            return (-1);
        }
        if (RegPdoEntry(DIGI_INPUT + axisOfs, 0x00, &ofs[iAxis].digiIn) == (-1))
        {
            return (-1);
        }
        if (RegPdoEntry(MO_MODE_OP_DISP + axisOfs, 0x00, &ofs[iAxis].modeOpDisp) == (-1))
        {
            return (-1);
        }

        if (registerSafetyData)
        {
            if (RegPdoEntry(SAFETY_DATA + axisOfs, 0x01, &ofs[iAxis].incrementalActVal) == (-1))
            {
                return (-1);
            }
            if (RegPdoEntry(SAFETY_DATA + axisOfs, 0x02, &ofs[iAxis].absActVal1) == (-1))
            {
                return (-1);
            }
            if (RegPdoEntry(SAFETY_DATA + axisOfs, 0x03, &ofs[iAxis].absActVal2) == (-1))
            {
                return (-1);
            }
            if (RegPdoEntry(SAFETY_DATA + axisOfs, 0x04, &ofs[iAxis].lu) == (-1))
            {
                return (-1);
            }
            if (RegPdoEntry(SAFETY_DATA + axisOfs, 0x05, &ofs[iAxis].lv) == (-1))
            {
                return (-1);
            }
            if (RegPdoEntry(SAFETY_DATA + axisOfs, 0x06, &ofs[iAxis].lw) == (-1))
            {
                return (-1);
            }
            if (RegPdoEntry(SAFETY_DATA + axisOfs, 0x09, &ofs[iAxis].timestamp) == (-1))
            {
                return (-1);
            }
            if (RegPdoEntry(SAFETY_DATA + axisOfs, 0x0A, &ofs[iAxis].crc32) == (-1))
            {
                return (-1);
            }
        }
    }

    return 0;
}

#endif // DTCORE_ETHERCAT_ECHMC3AXIS_H_
