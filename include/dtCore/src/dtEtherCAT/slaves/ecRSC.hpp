/*!
\file       ecRSC.hpp
\brief      EtherCAT RSC Slave Class using igh EtherCAT master (header-only)
\author     myungjin.kim, myungjin.kim@hyundai.com
\date       2026. 01. 27
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECRSC_H_
#define DTCORE_ETHERCAT_ECRSC_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>
#include <cstring>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* Public(Exported) Macro ---------------------------------------------------*/
#define RSC_VENDOR_ID 0x00000A16
#define RSC_PRODUCT_ID 0x10003201

#define RSC_RPDO_0x1600_65 0x1600, 65
// Axis#1
#define RSC_RPDO_0x1600_ENTRY0 0x7001, 0x01, 32 // incremental_actual_value
#define RSC_RPDO_0x1600_ENTRY1 0x7001, 0x02, 32 // absolute_actual_value_1
#define RSC_RPDO_0x1600_ENTRY2 0x7001, 0x03, 32 // absolute_actual_value_2
#define RSC_RPDO_0x1600_ENTRY3 0x7001, 0x04, 16 // lu
#define RSC_RPDO_0x1600_ENTRY4 0x7001, 0x05, 16 // lv
#define RSC_RPDO_0x1600_ENTRY5 0x7001, 0x06, 16 // lw
#define RSC_RPDO_0x1600_ENTRY6 0x7001, 0x07, 16 // dummy1
#define RSC_RPDO_0x1600_ENTRY7 0x7001, 0x08, 32 // dummy2
#define RSC_RPDO_0x1600_ENTRY8 0x7001, 0x09, 32 // time stamp
#define RSC_RPDO_0x1600_ENTRY9 0x7001, 0x0A, 32 // crc32
// Axis#2
#define RSC_RPDO_0x1600_ENTRY10 0x7002, 0x01, 32 // incremental_actual_value
#define RSC_RPDO_0x1600_ENTRY11 0x7002, 0x02, 32 // absolute_actual_value_1
#define RSC_RPDO_0x1600_ENTRY12 0x7002, 0x03, 32 // absolute_actual_value_2
#define RSC_RPDO_0x1600_ENTRY13 0x7002, 0x04, 16 // lu
#define RSC_RPDO_0x1600_ENTRY14 0x7002, 0x05, 16 // lv
#define RSC_RPDO_0x1600_ENTRY15 0x7002, 0x06, 16 // lw
#define RSC_RPDO_0x1600_ENTRY16 0x7002, 0x07, 16 // dummy1
#define RSC_RPDO_0x1600_ENTRY17 0x7002, 0x08, 32 // dummy2
#define RSC_RPDO_0x1600_ENTRY18 0x7002, 0x09, 32 // time stamp
#define RSC_RPDO_0x1600_ENTRY19 0x7002, 0x0A, 32 // crc32
// Axis#3
#define RSC_RPDO_0x1600_ENTRY20 0x7003, 0x01, 32 // incremental_actual_value
#define RSC_RPDO_0x1600_ENTRY21 0x7003, 0x02, 32 // absolute_actual_value_1
#define RSC_RPDO_0x1600_ENTRY22 0x7003, 0x03, 32 // absolute_actual_value_2
#define RSC_RPDO_0x1600_ENTRY23 0x7003, 0x04, 16 // lu
#define RSC_RPDO_0x1600_ENTRY24 0x7003, 0x05, 16 // lv
#define RSC_RPDO_0x1600_ENTRY25 0x7003, 0x06, 16 // lw
#define RSC_RPDO_0x1600_ENTRY26 0x7003, 0x07, 16 // dummy1
#define RSC_RPDO_0x1600_ENTRY27 0x7003, 0x08, 32 // dummy2
#define RSC_RPDO_0x1600_ENTRY28 0x7003, 0x09, 32 // time stamp
#define RSC_RPDO_0x1600_ENTRY29 0x7003, 0x0A, 32 // crc32
// Axis#4
#define RSC_RPDO_0x1600_ENTRY30 0x7004, 0x01, 32 // incremental_actual_value
#define RSC_RPDO_0x1600_ENTRY31 0x7004, 0x02, 32 // absolute_actual_value_1
#define RSC_RPDO_0x1600_ENTRY32 0x7004, 0x03, 32 // absolute_actual_value_2
#define RSC_RPDO_0x1600_ENTRY33 0x7004, 0x04, 16 // lu
#define RSC_RPDO_0x1600_ENTRY34 0x7004, 0x05, 16 // lv
#define RSC_RPDO_0x1600_ENTRY35 0x7004, 0x06, 16 // lw
#define RSC_RPDO_0x1600_ENTRY36 0x7004, 0x07, 16 // dummy1
#define RSC_RPDO_0x1600_ENTRY37 0x7004, 0x08, 32 // dummy2
#define RSC_RPDO_0x1600_ENTRY38 0x7004, 0x09, 32 // time stamp
#define RSC_RPDO_0x1600_ENTRY39 0x7004, 0x0A, 32 // crc32
// Axis#5
#define RSC_RPDO_0x1600_ENTRY40 0x7005, 0x01, 32 // incremental_actual_value
#define RSC_RPDO_0x1600_ENTRY41 0x7005, 0x02, 32 // absolute_actual_value_1
#define RSC_RPDO_0x1600_ENTRY42 0x7005, 0x03, 32 // absolute_actual_value_2
#define RSC_RPDO_0x1600_ENTRY43 0x7005, 0x04, 16 // lu
#define RSC_RPDO_0x1600_ENTRY44 0x7005, 0x05, 16 // lv
#define RSC_RPDO_0x1600_ENTRY45 0x7005, 0x06, 16 // lw
#define RSC_RPDO_0x1600_ENTRY46 0x7005, 0x07, 16 // dummy1
#define RSC_RPDO_0x1600_ENTRY47 0x7005, 0x08, 32 // dummy2
#define RSC_RPDO_0x1600_ENTRY48 0x7005, 0x09, 32 // time stamp
#define RSC_RPDO_0x1600_ENTRY49 0x7005, 0x0A, 32 // crc32
// Axis#6
#define RSC_RPDO_0x1600_ENTRY50 0x7006, 0x01, 32 // incremental_actual_value
#define RSC_RPDO_0x1600_ENTRY51 0x7006, 0x02, 32 // absolute_actual_value_1
#define RSC_RPDO_0x1600_ENTRY52 0x7006, 0x03, 32 // absolute_actual_value_2
#define RSC_RPDO_0x1600_ENTRY53 0x7006, 0x04, 16 // lu
#define RSC_RPDO_0x1600_ENTRY54 0x7006, 0x05, 16 // lv
#define RSC_RPDO_0x1600_ENTRY55 0x7006, 0x06, 16 // lw
#define RSC_RPDO_0x1600_ENTRY56 0x7006, 0x07, 16 // dummy1
#define RSC_RPDO_0x1600_ENTRY57 0x7006, 0x08, 32 // dummy2
#define RSC_RPDO_0x1600_ENTRY58 0x7006, 0x09, 32 // time stamp
#define RSC_RPDO_0x1600_ENTRY59 0x7006, 0x0A, 32 // crc32
// Command
#define RSC_RPDO_0x1600_ENTRY60 0x7007, 0x01, 8  // digital output
#define RSC_RPDO_0x1600_ENTRY61 0x7007, 0x02, 8  // robot mode
#define RSC_RPDO_0x1600_ENTRY62 0x7007, 0x03, 16 // dummy
#define RSC_RPDO_0x1600_ENTRY63 0x7007, 0x04, 32 // time stamp
#define RSC_RPDO_0x1600_ENTRY64 0x7007, 0x05, 32 // digital output

#define RSC_TPDO_0x1A00_8 0x1A00, 8
#define RSC_TPDO_0x1A00_ENTRY0 0x6001, 0x00, 8  // event flag
#define RSC_TPDO_0x1A00_ENTRY1 0x6002, 0x00, 8  // safety state
#define RSC_TPDO_0x1A00_ENTRY2 0x6003, 0x00, 8  // safety digital input
#define RSC_TPDO_0x1A00_ENTRY3 0x6004, 0x00, 8  // safety digital output
#define RSC_TPDO_0x1A00_ENTRY4 0x6005, 0x00, 16 // error code
#define RSC_TPDO_0x1A00_ENTRY5 0x6006, 0x00, 16 // dummy
#define RSC_TPDO_0x1A00_ENTRY6 0x6007, 0x00, 32 // time stamp
#define RSC_TPDO_0x1A00_ENTRY7 0x6008, 0x00, 32 // crc32

// Named single-value constants for domain PDO registration (RegisterPdo()). RSC is a
// custom safety protocol, not CiA402, so these are local to this header rather than
// CiA402Object.h -- kept in sync with the combined ENTRYnn macros above by construction
// (same index values, e.g. RSC_JOINT_INDEX_BASE == the 0x7001 used in ENTRY0..ENTRY9).
#define RSC_JOINT_INDEX_BASE 0x7001 // per joint: RSC_JOINT_INDEX_BASE + joint (0..5)
#define RSC_CMD_INDEX 0x7007
#define RSC_TX_EVENT_FLAG 0x6001
#define RSC_TX_SAFETY_STATE 0x6002
#define RSC_TX_SAFETY_DIGITAL_INPUT 0x6003
#define RSC_TX_SAFETY_DIGITAL_OUTPUT 0x6004
#define RSC_TX_ERROR_CODE 0x6005
#define RSC_TX_DUMMY 0x6006
#define RSC_TX_TIMESTAMP 0x6007
#define RSC_TX_CRC32 0x6008

//* Public(Exported) Types ---------------------------------------------------*/
#pragma pack(1)
typedef struct
{
    int32_t incremental_actual_value;
    uint32_t abs_actual_value_1;
    uint32_t abs_actual_value_2;
    int16_t lu;
    int16_t lv;
    int16_t lw;
    uint16_t dummy_1;
    uint32_t dummy_2;
    uint32_t timestamp;
    uint32_t crc32;
} HMC_SAFETY_MD_DATA, *LPHMC_SAFETY_MD_DATA;

typedef struct
{
    uint8_t digital_output;
    uint8_t robot_mode;
    uint16_t dummy;
    uint32_t timestamp;
    uint32_t crc32;
} HMC_SAFETY_RC_DATA, *LPHMC_SAFETY_RC_DATA;

typedef struct
{
    HMC_SAFETY_MD_DATA md_data[6];
    HMC_SAFETY_RC_DATA rc_cmd;
} ECAT_HMC_RSC_DATA_RXPDO, *LPECAT_HMC_RSC_DATA_RXPDO;

typedef struct
{
    uint8_t event_flag;
    uint8_t safety_state;
    uint8_t safety_digital_input;
    uint8_t safety_digital_output;
    uint16_t error_code;
    uint16_t dummy;
    uint32_t timestamp;
    uint32_t crc32;
} ECAT_HMC_RSC_DATA_TXPDO, *LPECAT_HMC_RSC_DATA_TXPDO;
#pragma pack()

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t ecRSC_rpdo_entries[65] = {
    {RSC_RPDO_0x1600_ENTRY0},
    {RSC_RPDO_0x1600_ENTRY1},
    {RSC_RPDO_0x1600_ENTRY2},
    {RSC_RPDO_0x1600_ENTRY3},
    {RSC_RPDO_0x1600_ENTRY4},
    {RSC_RPDO_0x1600_ENTRY5},
    {RSC_RPDO_0x1600_ENTRY6},
    {RSC_RPDO_0x1600_ENTRY7},
    {RSC_RPDO_0x1600_ENTRY8},
    {RSC_RPDO_0x1600_ENTRY9},
    {RSC_RPDO_0x1600_ENTRY10},
    {RSC_RPDO_0x1600_ENTRY11},
    {RSC_RPDO_0x1600_ENTRY12},
    {RSC_RPDO_0x1600_ENTRY13},
    {RSC_RPDO_0x1600_ENTRY14},
    {RSC_RPDO_0x1600_ENTRY15},
    {RSC_RPDO_0x1600_ENTRY16},
    {RSC_RPDO_0x1600_ENTRY17},
    {RSC_RPDO_0x1600_ENTRY18},
    {RSC_RPDO_0x1600_ENTRY19},
    {RSC_RPDO_0x1600_ENTRY20},
    {RSC_RPDO_0x1600_ENTRY21},
    {RSC_RPDO_0x1600_ENTRY22},
    {RSC_RPDO_0x1600_ENTRY23},
    {RSC_RPDO_0x1600_ENTRY24},
    {RSC_RPDO_0x1600_ENTRY25},
    {RSC_RPDO_0x1600_ENTRY26},
    {RSC_RPDO_0x1600_ENTRY27},
    {RSC_RPDO_0x1600_ENTRY28},
    {RSC_RPDO_0x1600_ENTRY29},
    {RSC_RPDO_0x1600_ENTRY30},
    {RSC_RPDO_0x1600_ENTRY31},
    {RSC_RPDO_0x1600_ENTRY32},
    {RSC_RPDO_0x1600_ENTRY33},
    {RSC_RPDO_0x1600_ENTRY34},
    {RSC_RPDO_0x1600_ENTRY35},
    {RSC_RPDO_0x1600_ENTRY36},
    {RSC_RPDO_0x1600_ENTRY37},
    {RSC_RPDO_0x1600_ENTRY38},
    {RSC_RPDO_0x1600_ENTRY39},
    {RSC_RPDO_0x1600_ENTRY40},
    {RSC_RPDO_0x1600_ENTRY41},
    {RSC_RPDO_0x1600_ENTRY42},
    {RSC_RPDO_0x1600_ENTRY43},
    {RSC_RPDO_0x1600_ENTRY44},
    {RSC_RPDO_0x1600_ENTRY45},
    {RSC_RPDO_0x1600_ENTRY46},
    {RSC_RPDO_0x1600_ENTRY47},
    {RSC_RPDO_0x1600_ENTRY48},
    {RSC_RPDO_0x1600_ENTRY49},
    {RSC_RPDO_0x1600_ENTRY50},
    {RSC_RPDO_0x1600_ENTRY51},
    {RSC_RPDO_0x1600_ENTRY52},
    {RSC_RPDO_0x1600_ENTRY53},
    {RSC_RPDO_0x1600_ENTRY54},
    {RSC_RPDO_0x1600_ENTRY55},
    {RSC_RPDO_0x1600_ENTRY56},
    {RSC_RPDO_0x1600_ENTRY57},
    {RSC_RPDO_0x1600_ENTRY58},
    {RSC_RPDO_0x1600_ENTRY59},
    {RSC_RPDO_0x1600_ENTRY60},
    {RSC_RPDO_0x1600_ENTRY61},
    {RSC_RPDO_0x1600_ENTRY62},
    {RSC_RPDO_0x1600_ENTRY63},
    {RSC_RPDO_0x1600_ENTRY64},
};

inline ec_pdo_entry_info_t ecRSC_tpdo_entries[8] = {
    {RSC_TPDO_0x1A00_ENTRY0},
    {RSC_TPDO_0x1A00_ENTRY1},
    {RSC_TPDO_0x1A00_ENTRY2},
    {RSC_TPDO_0x1A00_ENTRY3},
    {RSC_TPDO_0x1A00_ENTRY4},
    {RSC_TPDO_0x1A00_ENTRY5},
    {RSC_TPDO_0x1A00_ENTRY6},
    {RSC_TPDO_0x1A00_ENTRY7},
};

inline ec_pdo_info_t ecRSC_rpdos[] = {
    {RSC_RPDO_0x1600_65, ecRSC_rpdo_entries},
}; // RPDO1 Mapping

inline ec_pdo_info_t ecRSC_tpdos[] = {
    {RSC_TPDO_0x1A00_8, ecRSC_tpdo_entries},
}; // TPDO1 Mapping

inline ec_sync_info_t ecRSC_syncs[] = {
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecRSC_rpdos, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 1, ecRSC_tpdos, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

//* Public(Exported) Functions -----------------------------------------------*/

class EcRSC final : public EcSlaveBase
{
public:
    struct PdoOfsJoint
    {
        int incrementalActVal, absActVal1, absActVal2;
        int lu, lv, lw, dummy1, dummy2, timestamp, crc32;
    };

    struct PdoOfsRx
    {
        int digital_output, robot_mode, dummy, timestamp, crc32;
    };

    struct PdoOfsTx
    {
        int event_flag, safety_state, safety_digital_input;
        int safety_digital_output, error_code, dummy, timestamp, crc32;
    };

public:
    EcRSC(uint32_t productCode = RSC_PRODUCT_ID) : EcSlaveBase(RSC_VENDOR_ID, productCode) {}
    ~EcRSC() {}

    int8_t RegisterPdo();

public:
    PdoOfsJoint ofsJoint[6];
    PdoOfsRx ofsRx{};
    PdoOfsTx ofsTx{};
};

inline int8_t EcRSC::RegisterPdo()
{
    for (int iJoint = 0; iJoint < 6; iJoint++)
    {
        uint16_t jointIndex = (uint16_t)(RSC_JOINT_INDEX_BASE + iJoint);
        if (RegPdoEntry(jointIndex, 0x1, &ofsJoint[iJoint].incrementalActVal))
        {
            return (-1);
        }
        if (RegPdoEntry(jointIndex, 0x2, &ofsJoint[iJoint].absActVal1))
        {
            return (-1);
        }
        if (RegPdoEntry(jointIndex, 0x3, &ofsJoint[iJoint].absActVal2))
        {
            return (-1);
        }
        if (RegPdoEntry(jointIndex, 0x4, &ofsJoint[iJoint].lu))
        {
            return (-1);
        }
        if (RegPdoEntry(jointIndex, 0x5, &ofsJoint[iJoint].lv))
        {
            return (-1);
        }
        if (RegPdoEntry(jointIndex, 0x6, &ofsJoint[iJoint].lw))
        {
            return (-1);
        }
        if (RegPdoEntry(jointIndex, 0x7, &ofsJoint[iJoint].dummy1))
        {
            return (-1);
        }
        if (RegPdoEntry(jointIndex, 0x8, &ofsJoint[iJoint].dummy2))
        {
            return (-1);
        }
        if (RegPdoEntry(jointIndex, 0x9, &ofsJoint[iJoint].timestamp))
        {
            return (-1);
        }
        if (RegPdoEntry(jointIndex, 0xA, &ofsJoint[iJoint].crc32))
        {
            return (-1);
        }
    }

    if (RegPdoEntry(RSC_CMD_INDEX, 0x1, &ofsRx.digital_output))
    {
        return (-1);
    }
    if (RegPdoEntry(RSC_CMD_INDEX, 0x2, &ofsRx.robot_mode))
    {
        return (-1);
    }
    if (RegPdoEntry(RSC_CMD_INDEX, 0x3, &ofsRx.dummy))
    {
        return (-1);
    }
    if (RegPdoEntry(RSC_CMD_INDEX, 0x4, &ofsRx.timestamp))
    {
        return (-1);
    }
    if (RegPdoEntry(RSC_CMD_INDEX, 0x5, &ofsRx.crc32))
    {
        return (-1);
    }
    if (RegPdoEntry(RSC_TX_EVENT_FLAG, 0x0, &ofsTx.event_flag))
    {
        return (-1);
    }
    if (RegPdoEntry(RSC_TX_SAFETY_STATE, 0x0, &ofsTx.safety_state))
    {
        return (-1);
    }
    if (RegPdoEntry(RSC_TX_SAFETY_DIGITAL_INPUT, 0x0, &ofsTx.safety_digital_input))
    {
        return (-1);
    }
    if (RegPdoEntry(RSC_TX_SAFETY_DIGITAL_OUTPUT, 0x0, &ofsTx.safety_digital_output))
    {
        return (-1);
    }
    if (RegPdoEntry(RSC_TX_ERROR_CODE, 0x0, &ofsTx.error_code))
    {
        return (-1);
    }
    if (RegPdoEntry(RSC_TX_DUMMY, 0x0, &ofsTx.dummy))
    {
        return (-1);
    }
    if (RegPdoEntry(RSC_TX_TIMESTAMP, 0x0, &ofsTx.timestamp))
    {
        return (-1);
    }
    if (RegPdoEntry(RSC_TX_CRC32, 0x0, &ofsTx.crc32))
    {
        return (-1);
    }

    return 0;
}

#endif // DTCORE_ETHERCAT_ECRSC_H_
