/*!
\file       ecArtGripper.hpp
\brief      EtherCAT Art Gripper Slave Class using igh EtherCAT master (header-only)
\author     Dong-hyun Lee, phenom8305@gamil.com
\date       2025. 07. 28
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECARTGRIPPER_H_
#define DTCORE_ETHERCAT_ECARTGRIPPER_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* Public(Exported) Macro ---------------------------------------------------*/
#define ART_GRIPPER_VENDOR_ID 0xE0000044
#define ART_GRIPPER_PRODUCT_CODE 0x0000003D
#define ART_GRIPPER_MAX_TPU 1500

/** Gripper Object **/
#define GRIPPER_CTRL 0x2000          // Control mode (UNSIGNED8)
#define GRIPPER_TGT_WIDTH_POS 0x2001 // Target width in mm (UNSIGNED8)
#define GRIPPER_TGT_POSE_POS 0x2002  // Target pose in deg (UNSIGNED8)
#define GRIPPER_TGT_WIDTH_SPD 0x2003 // Gripping speed in mm/s (UNSIGNED8)
#define GRIPPER_TGT_POSE_SPD 0x2004  // Posing speed in deg/s (UNSIGNED8)
#define GRIPPER_TGT_FORCE 0x2005     // Gripping force in N (UNSIGNED8)
#define GRIPPER_CNTCT_SENS 0x2006    // Contact detection level (UNSIGNED8)
#define GRIPPER_TGT_CURRENT 0x2100   // Target current 1~4 (INTEGER16)
#define GRIPPER_STATUS 0x3000        // Control status (UNSIGNED8)
#define GRIPPER_WIDTH_ACT 0x3001     // Current width in mm (UNSIGNED8)
#define GRIPPER_POSE_ACT 0x3002      // Current pose in deg (UNSIGNED8)
#define GRIPPER_SWORD 0x3100         // Statusword 1~4 (UNSIGNED16)
#define GRIPPER_POS_ACT 0x3101       // Position actual value 1~4 (INTEGER32)
#define GRIPPER_POS_AUX_ACT 0x3102   // Auxiliary actual value 1~4 (INTEGER32)
#define GRIPPER_VEL_ACT 0x3103       // Velocity actual value 1~4 (INTEGER32)
#define GRIPPER_CUR_ACT 0x3104       // Current actual value 1~4 (INTEGER16)

#define GRIPPER_RPDO_0x1600_11 0x1600, 11
#define GRIPPER_RPDO_0x1600_ENTRY0 GRIPPER_CTRL, 0x00, 8          // Gripper Control
#define GRIPPER_RPDO_0x1600_ENTRY1 GRIPPER_TGT_WIDTH_POS, 0x00, 8 // Target width position [mm], 0~100
#define GRIPPER_RPDO_0x1600_ENTRY2 GRIPPER_TGT_POSE_POS, 0x00, 8  // Target pose position [deg], 0~180
#define GRIPPER_RPDO_0x1600_ENTRY3 GRIPPER_TGT_WIDTH_SPD, 0x00, 8 // Target width speed [mm/s], 1~200(default 150)
#define GRIPPER_RPDO_0x1600_ENTRY4 GRIPPER_TGT_POSE_SPD, 0x00, 8  // Target pose speed [dps], 1~255(default 180)
#define GRIPPER_RPDO_0x1600_ENTRY5 GRIPPER_TGT_FORCE, 0x00, 8     // Target Gripping force [N], 1~100(default 30)
#define GRIPPER_RPDO_0x1600_ENTRY6 GRIPPER_CNTCT_SENS, 0x00, 8    // Contact detection sensitivity, 1~100(default 80)
#define GRIPPER_RPDO_0x1600_ENTRY7 GRIPPER_TGT_CURRENT, 0x01, 16  // Target Current 1 [TPU]
#define GRIPPER_RPDO_0x1600_ENTRY8 GRIPPER_TGT_CURRENT, 0x02, 16  // Target Current 2 [TPU]
#define GRIPPER_RPDO_0x1600_ENTRY9 GRIPPER_TGT_CURRENT, 0x03, 16  // Target Current 3 [TPU]
#define GRIPPER_RPDO_0x1600_ENTRY10 GRIPPER_TGT_CURRENT, 0x04, 16 // Target Current 4 [TPU]

#define GRIPPER_TPDO_0x1A00_23 0x1A00, 23
#define GRIPPER_TPDO_0x1A00_ENTRY0 GRIPPER_STATUS, 0x00, 8        // Gripper status
#define GRIPPER_TPDO_0x1A00_ENTRY1 GRIPPER_WIDTH_ACT, 0x00, 8     // Width position actual value [mm], 1~100
#define GRIPPER_TPDO_0x1A00_ENTRY2 GRIPPER_POSE_ACT, 0x00, 8      // Pose position actual value [deg], 0~180
#define GRIPPER_TPDO_0x1A00_ENTRY3 GRIPPER_SWORD, 0x01, 16        // MotorDrv Status 1
#define GRIPPER_TPDO_0x1A00_ENTRY4 GRIPPER_SWORD, 0x02, 16        // MotorDrv Status 2
#define GRIPPER_TPDO_0x1A00_ENTRY5 GRIPPER_SWORD, 0x03, 16        // MotorDrv Status 3
#define GRIPPER_TPDO_0x1A00_ENTRY6 GRIPPER_SWORD, 0x04, 16        // MotorDrv Status 4
#define GRIPPER_TPDO_0x1A00_ENTRY7 GRIPPER_POS_ACT, 0x01, 32      // Position actual value 1 [cnt]
#define GRIPPER_TPDO_0x1A00_ENTRY8 GRIPPER_POS_ACT, 0x02, 32      // Position actual value 2 [cnt]
#define GRIPPER_TPDO_0x1A00_ENTRY9 GRIPPER_POS_ACT, 0x03, 32      // Position actual value 3 [cnt]
#define GRIPPER_TPDO_0x1A00_ENTRY10 GRIPPER_POS_ACT, 0x04, 32     // Position actual value 4 [cnt]
#define GRIPPER_TPDO_0x1A00_ENTRY11 GRIPPER_POS_AUX_ACT, 0x01, 32 // Position auxiliary value 1 [cnt]
#define GRIPPER_TPDO_0x1A00_ENTRY12 GRIPPER_POS_AUX_ACT, 0x02, 32 // Position auxiliary value 2 [cnt]
#define GRIPPER_TPDO_0x1A00_ENTRY13 GRIPPER_POS_AUX_ACT, 0x03, 32 // Position auxiliary value 3 [cnt]
#define GRIPPER_TPDO_0x1A00_ENTRY14 GRIPPER_POS_AUX_ACT, 0x04, 32 // Position auxiliary value 4 [cnt]
#define GRIPPER_TPDO_0x1A00_ENTRY15 GRIPPER_VEL_ACT, 0x01, 32     // Velocity actual value 1 [cnt/sec]
#define GRIPPER_TPDO_0x1A00_ENTRY16 GRIPPER_VEL_ACT, 0x02, 32     // Velocity actual value 2 [cnt/sec]
#define GRIPPER_TPDO_0x1A00_ENTRY17 GRIPPER_VEL_ACT, 0x03, 32     // Velocity actual value 3 [cnt/sec]
#define GRIPPER_TPDO_0x1A00_ENTRY18 GRIPPER_VEL_ACT, 0x04, 32     // Velocity actual value 4 [cnt/sec]
#define GRIPPER_TPDO_0x1A00_ENTRY19 GRIPPER_CUR_ACT, 0x01, 16     // Current actual value 1 [TPU]
#define GRIPPER_TPDO_0x1A00_ENTRY20 GRIPPER_CUR_ACT, 0x02, 16     // Current actual value 2 [TPU]
#define GRIPPER_TPDO_0x1A00_ENTRY21 GRIPPER_CUR_ACT, 0x03, 16     // Current actual value 3 [TPU]
#define GRIPPER_TPDO_0x1A00_ENTRY22 GRIPPER_CUR_ACT, 0x04, 16     // Current actual value 4 [TPU]

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t ecArtGripper_rpdo_entries[] = {
    {GRIPPER_RPDO_0x1600_ENTRY0},
    {GRIPPER_RPDO_0x1600_ENTRY1},
    {GRIPPER_RPDO_0x1600_ENTRY2},
    {GRIPPER_RPDO_0x1600_ENTRY3},
    {GRIPPER_RPDO_0x1600_ENTRY4},
    {GRIPPER_RPDO_0x1600_ENTRY5},
    {GRIPPER_RPDO_0x1600_ENTRY6},
    {GRIPPER_RPDO_0x1600_ENTRY7},
    {GRIPPER_RPDO_0x1600_ENTRY8},
    {GRIPPER_RPDO_0x1600_ENTRY9},
    {GRIPPER_RPDO_0x1600_ENTRY10}};

inline ec_pdo_entry_info_t ecArtGripper_tpdo_entries[] = {
    {GRIPPER_TPDO_0x1A00_ENTRY0},
    {GRIPPER_TPDO_0x1A00_ENTRY1},
    {GRIPPER_TPDO_0x1A00_ENTRY2},
    {GRIPPER_TPDO_0x1A00_ENTRY3},
    {GRIPPER_TPDO_0x1A00_ENTRY4},
    {GRIPPER_TPDO_0x1A00_ENTRY5},
    {GRIPPER_TPDO_0x1A00_ENTRY6},
    {GRIPPER_TPDO_0x1A00_ENTRY7},
    {GRIPPER_TPDO_0x1A00_ENTRY8},
    {GRIPPER_TPDO_0x1A00_ENTRY9},
    {GRIPPER_TPDO_0x1A00_ENTRY10},
    {GRIPPER_TPDO_0x1A00_ENTRY11},
    {GRIPPER_TPDO_0x1A00_ENTRY12},
    {GRIPPER_TPDO_0x1A00_ENTRY13},
    {GRIPPER_TPDO_0x1A00_ENTRY14},
    {GRIPPER_TPDO_0x1A00_ENTRY15},
    {GRIPPER_TPDO_0x1A00_ENTRY16},
    {GRIPPER_TPDO_0x1A00_ENTRY17},
    {GRIPPER_TPDO_0x1A00_ENTRY18},
    {GRIPPER_TPDO_0x1A00_ENTRY19},
    {GRIPPER_TPDO_0x1A00_ENTRY20},
    {GRIPPER_TPDO_0x1A00_ENTRY21},
    {GRIPPER_TPDO_0x1A00_ENTRY22}};

inline ec_pdo_info_t ecArtGripper_rpdos[] = {
    {GRIPPER_RPDO_0x1600_11, ecArtGripper_rpdo_entries}};

inline ec_pdo_info_t ecArtGripper_tpdos[] = {
    {GRIPPER_TPDO_0x1A00_23, ecArtGripper_tpdo_entries}};

inline ec_sync_info_t ecArtGripper_syncs[] = {
    // index, dir, n_pdos, *pdos, watchdog_mode
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecArtGripper_rpdos, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 1, ecArtGripper_tpdos, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT}};

//* Public(Exported) Functions -----------------------------------------------*/

class EcArtGripper final : public EcSlaveBase
{
public:
    struct PdoOfs
    {
        int ctrl, tgtWidthPos, tgtPosePos, tgtWidthSpd, tgtPoseSpd, tgtForce, cntctSens;
        int tgtCurrent[4];
        int status, widthAct, poseAct;
        int sword[4];
        int posAct[4];
        int posAuxAct[4];
        int velAct[4];
        int curAct[4];
    };

public:
    EcArtGripper(uint32_t productCode = ART_GRIPPER_PRODUCT_CODE) : EcSlaveBase(ART_GRIPPER_VENDOR_ID, productCode) {}
    ~EcArtGripper() {}

    int8_t RegisterPdo();
    int16_t CurrA2Tpu(int type, double A);
    double CurrTpu2A(int type, int16_t tpu);

public:
    PdoOfs ofs{};
};

inline int8_t EcArtGripper::RegisterPdo()
{
    if (RegPdoEntry(GRIPPER_CTRL, 0x00, &ofs.ctrl))
    {
        return (-1);
    }
    if (RegPdoEntry(GRIPPER_TGT_WIDTH_POS, 0x00, &ofs.tgtWidthPos))
    {
        return (-1);
    }
    if (RegPdoEntry(GRIPPER_TGT_POSE_POS, 0x00, &ofs.tgtPosePos))
    {
        return (-1);
    }
    if (RegPdoEntry(GRIPPER_TGT_WIDTH_SPD, 0x00, &ofs.tgtWidthSpd))
    {
        return (-1);
    }
    if (RegPdoEntry(GRIPPER_TGT_POSE_SPD, 0x00, &ofs.tgtPoseSpd))
    {
        return (-1);
    }
    if (RegPdoEntry(GRIPPER_TGT_FORCE, 0x00, &ofs.tgtForce))
    {
        return (-1);
    }
    if (RegPdoEntry(GRIPPER_CNTCT_SENS, 0x00, &ofs.cntctSens))
    {
        return (-1);
    }
    for (uint8_t i = 0; i < 4; ++i)
    {
        if (RegPdoEntry(GRIPPER_TGT_CURRENT, i + 1, &ofs.tgtCurrent[i]))
        {
            return (-1);
        }
    }

    if (RegPdoEntry(GRIPPER_STATUS, 0x00, &ofs.status))
    {
        return (-1);
    }
    if (RegPdoEntry(GRIPPER_WIDTH_ACT, 0x00, &ofs.widthAct))
    {
        return (-1);
    }
    if (RegPdoEntry(GRIPPER_POSE_ACT, 0x00, &ofs.poseAct))
    {
        return (-1);
    }
    for (uint8_t i = 0; i < 4; ++i)
    {
        if (RegPdoEntry(GRIPPER_SWORD, i + 1, &ofs.sword[i]))
        {
            return (-1);
        }
    }
    for (uint8_t i = 0; i < 4; ++i)
    {
        if (RegPdoEntry(GRIPPER_POS_ACT, i + 1, &ofs.posAct[i]))
        {
            return (-1);
        }
    }
    for (uint8_t i = 0; i < 4; ++i)
    {
        if (RegPdoEntry(GRIPPER_POS_AUX_ACT, i + 1, &ofs.posAuxAct[i]))
        {
            return (-1);
        }
    }
    for (uint8_t i = 0; i < 4; ++i)
    {
        if (RegPdoEntry(GRIPPER_VEL_ACT, i + 1, &ofs.velAct[i]))
        {
            return (-1);
        }
    }
    for (uint8_t i = 0; i < 4; ++i)
    {
        if (RegPdoEntry(GRIPPER_CUR_ACT, i + 1, &ofs.curAct[i]))
        {
            return (-1);
        }
    }

    return 0;
}

inline int16_t EcArtGripper::CurrA2Tpu(int type, double A)
{
    // 2-finger(1000TPU-2.3A)
    // 3-finger(tran: 1000TPU-1.48A)
    // 3-finger(rot: 1000TPU-0.896A)

    double tpu;

    switch (type)
    {
    case 0: // F2_TR
        tpu = 1000 * A / 2.3;
        break;
    case 1: // F3_TR
        tpu = 1000 * A / 1.48;
        break;
    case 2: // F3_RO
        tpu = 1000 * A / 0.896;
        break;
    default:
        tpu = 0;
        break;
    }

    /* limiter: clamp in double BEFORE narrowing to int16_t (out-of-range cast is UB and flips the sign) */
    if (tpu != tpu) // NaN -> no current
    {
        return 0;
    }
    if (tpu > ART_GRIPPER_MAX_TPU)
    {
        return static_cast<int16_t>(ART_GRIPPER_MAX_TPU);
    }
    if (tpu < -ART_GRIPPER_MAX_TPU)
    {
        return static_cast<int16_t>(-ART_GRIPPER_MAX_TPU);
    }

    return static_cast<int16_t>(tpu);
}

inline double EcArtGripper::CurrTpu2A(int type, int16_t tpu)
{
    // 2-finger(1000TPU-2.3A)
    // 3-finger(tran: 1000TPU-1.48A)
    // 3-finger(rot: 1000TPU-0.896A)

    double curr_A;

    switch (type)
    {
    case 0: // F2_TR
        curr_A = 2.3 * tpu / 1000;
        break;
    case 1: // F3_TR
        curr_A = 1.48 * tpu / 1000;
        break;
    case 2: // F3_RO
        curr_A = 0.896 * tpu / 1000;
        break;
    default:
        curr_A = 0;
        break;
    }

    return curr_A;
}

#endif // DTCORE_ETHERCAT_ECARTGRIPPER_H_
