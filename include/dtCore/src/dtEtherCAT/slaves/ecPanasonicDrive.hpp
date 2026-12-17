/*!
\file       ecPanasonicDrive.hpp
\brief      EtherCAT PANASONIC AC Servo Slave Class using igh EtherCAT master (header-only)
\author     Dong-hyun Lee, phenom8305@gamil.com
\date       2021. 02. 05
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECPANASONICDRIVE_H_
#define DTCORE_ETHERCAT_ECPANASONICDRIVE_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
// Standard CiA402 object indices are defined once in CiA402Object.h (DC_CWORD, PP_TGT_POS,
// ...) and reused here instead of being redefined locally -- this file previously redefined
// the same objects under different names (CONTROL_WORD, TARGET_POSITION, ...) which happened
// to collide byte-for-byte with ecHmc3AxisPdoMap.h's identically-named macros.
#include "dtCore/src/dtEtherCAT/CiA402Object.h"
#include "dtCore/src/dtEtherCAT/ecDriveParam.h"
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* System-Specific Headers --------------------------------------------------*/
//* Public(Exported) Macro ---------------------------------------------------*/
// example CA[1]
// object index = 0x3000 + ('C'- 65)*26 + ('A'- 65)
// object sub index = 1
#define PANASONIC_DRIVE_OBJ(C1, C2) (0x3000 + (C1 - 65) * 26 + (C2 - 65))

#define PANASONIC_VENDOR_ID 0x0000066F
#define PANASONIC_PRODUCT_CODE 0x613C0006
#define PANASONIC_DC_ASSIGN_ACTIVATE 0x0300

#define PANASONIC_RPDO_0x1601_7 0x1601, 7
#define PANASONIC_RPDO_0x1601_ENTRY0 DC_CWORD, 0x0, 16
#define PANASONIC_RPDO_0x1601_ENTRY1 MO_MODE_OP, 0x0, 8
#define PANASONIC_RPDO_0x1601_ENTRY2 PT_TGT_TORQ, 0x0, 16
#define PANASONIC_RPDO_0x1601_ENTRY3 PP_TGT_POS, 0x0, 32
#define PANASONIC_RPDO_0x1601_ENTRY4 PP_MAX_MOTOR_SPEED, 0x0, 32
#define PANASONIC_RPDO_0x1601_ENTRY5 TP_FUNC, 0x0, 16
#define PANASONIC_RPDO_0x1601_ENTRY6 PV_TGT_VELO, 0x0, 32

#define PANASONIC_TPDO_0x1A01_9 0x1A01, 9
#define PANASONIC_RPDO_0x1A01_ENTRY0 DC_ERR_CODE, 0x0, 16
#define PANASONIC_RPDO_0x1A01_ENTRY1 DC_SWORD, 0x0, 16
#define PANASONIC_RPDO_0x1A01_ENTRY2 MO_MODE_OP_DISP, 0x0, 8
#define PANASONIC_RPDO_0x1A01_ENTRY3 PC_POS_ACT, 0x0, 32
#define PANASONIC_RPDO_0x1A01_ENTRY4 PV_VELO_ACT, 0x0, 32
#define PANASONIC_RPDO_0x1A01_ENTRY5 PT_TORQ_ACT, 0x0, 16
#define PANASONIC_RPDO_0x1A01_ENTRY6 TP_STATUS, 0x0, 16
#define PANASONIC_RPDO_0x1A01_ENTRY7 TP_1POS_EDGE, 0x0, 32
#define PANASONIC_RPDO_0x1A01_ENTRY8 DIGI_INPUT, 0x0, 32

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t ecPanasonicDrive_rpdo_entries[7] = {
    {PANASONIC_RPDO_0x1601_ENTRY0},
    {PANASONIC_RPDO_0x1601_ENTRY1},
    {PANASONIC_RPDO_0x1601_ENTRY2},
    {PANASONIC_RPDO_0x1601_ENTRY3},
    {PANASONIC_RPDO_0x1601_ENTRY4},
    {PANASONIC_RPDO_0x1601_ENTRY5},
    {PANASONIC_RPDO_0x1601_ENTRY6},
};

inline ec_pdo_entry_info_t ecPanasonicDrive_tpdo_entries[9] = {
    {PANASONIC_RPDO_0x1A01_ENTRY0},
    {PANASONIC_RPDO_0x1A01_ENTRY1},
    {PANASONIC_RPDO_0x1A01_ENTRY2},
    {PANASONIC_RPDO_0x1A01_ENTRY3},
    {PANASONIC_RPDO_0x1A01_ENTRY4},
    {PANASONIC_RPDO_0x1A01_ENTRY5},
    {PANASONIC_RPDO_0x1A01_ENTRY6},
    {PANASONIC_RPDO_0x1A01_ENTRY7},
    {PANASONIC_RPDO_0x1A01_ENTRY8},
};

inline ec_pdo_info_t ecPanasonicDrive_rpdos[] = {
    {PANASONIC_RPDO_0x1601_7, ecPanasonicDrive_rpdo_entries},
}; // RPDO1 Mapping

inline ec_pdo_info_t ecPanasonicDrive_tpdos[] = {
    {PANASONIC_TPDO_0x1A01_9, ecPanasonicDrive_tpdo_entries},
}; // TPDO1 Mapping

inline ec_sync_info_t ecPanasonicDrive_syncs[] = {
    // index, dir, n_pdos, *pdos, watchdog_mode
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecPanasonicDrive_rpdos + 0, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 1, ecPanasonicDrive_tpdos + 0, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

//* Public(Exported) Functions -----------------------------------------------*/

class EcPanasonicDrive final : public EcSlaveBase
{
public:
    struct PdoOfs
    {
        int ctrlWord, modeOp, tgtTorq, tgtPos;
        int maxVel, touchProbeFunc, tgtVel;
        int errCode, statWord, modeOpDisp;
        int actPos, actVel, actTorq;
        int touchProbeStat, touchProbePos1PosVal;
        int digiIn;
    };

public:
    EcPanasonicDrive(uint32_t productCode = PANASONIC_PRODUCT_CODE) : EcSlaveBase(PANASONIC_VENDOR_ID, productCode, PANASONIC_DC_ASSIGN_ACTIVATE) {}
    ~EcPanasonicDrive() {}

    int8_t RegisterPdo();
    EcDriveParam *GetDriveParam() { return &m_drvPrm; }

private:
    EcDriveParam m_drvPrm;

public:
    PdoOfs ofs{};
};

inline int8_t EcPanasonicDrive::RegisterPdo()
{
    if (RegPdoEntry(DC_CWORD, 0x0, &ofs.ctrlWord))
    {
        return (-1);
    }
    if (RegPdoEntry(MO_MODE_OP, 0x0, &ofs.modeOp))
    {
        return (-1);
    }
    if (RegPdoEntry(PT_TGT_TORQ, 0x0, &ofs.tgtTorq))
    {
        return (-1);
    }
    if (RegPdoEntry(PP_TGT_POS, 0x0, &ofs.tgtPos))
    {
        return (-1);
    }
    if (RegPdoEntry(PP_MAX_MOTOR_SPEED, 0x0, &ofs.maxVel))
    {
        return (-1);
    }
    if (RegPdoEntry(TP_FUNC, 0x0, &ofs.touchProbeFunc))
    {
        return (-1);
    }
    if (RegPdoEntry(PV_TGT_VELO, 0x0, &ofs.tgtVel))
    {
        return (-1);
    }
    if (RegPdoEntry(DC_ERR_CODE, 0x0, &ofs.errCode))
    {
        return (-1);
    }
    if (RegPdoEntry(DC_SWORD, 0x0, &ofs.statWord))
    {
        return (-1);
    }
    if (RegPdoEntry(MO_MODE_OP_DISP, 0x0, &ofs.modeOpDisp))
    {
        return (-1);
    }
    if (RegPdoEntry(PC_POS_ACT, 0x0, &ofs.actPos))
    {
        return (-1);
    }
    if (RegPdoEntry(PV_VELO_ACT, 0x0, &ofs.actVel))
    {
        return (-1);
    }
    if (RegPdoEntry(PT_TORQ_ACT, 0x0, &ofs.actTorq))
    {
        return (-1);
    }
    if (RegPdoEntry(TP_STATUS, 0x0, &ofs.touchProbeStat))
    {
        return (-1);
    }
    if (RegPdoEntry(TP_1POS_EDGE, 0x0, &ofs.touchProbePos1PosVal))
    {
        return (-1);
    }
    if (RegPdoEntry(DIGI_INPUT, 0x0, &ofs.digiIn))
    {
        return (-1);
    }
    return 0;
}

#endif // DTCORE_ETHERCAT_ECPANASONICDRIVE_H_
