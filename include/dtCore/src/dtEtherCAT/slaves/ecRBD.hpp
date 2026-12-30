/*!
\file       ecRBD.hpp
\brief      EtherCAT RBD Slave Class using igh EtherCAT master (header-only)
\author     Dong-hyun Lee, phenom8305@gamil.com
            DongHyun Ahn, dhahn@hyundai.com
\date       2021. 02. 05
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECRBD_H_
#define DTCORE_ETHERCAT_ECRBD_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/CiA402Object.h"
#include "dtCore/src/dtEtherCAT/ecDriveParam.h"
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* Public(Exported) Macro ---------------------------------------------------*/
#define RBD_VENDOR_ID 0xE0000002
#define RBD_PRODUCT_CODE 0x26483052
#define RBD_DC_ASSIGN_ACTIVATE 0x0700

#define RBD_RPDO_0x1600_2 0x1600, 2
#define RBD_RPDO_0x1600_ENTRY0 DC_CWORD, 0x00, 16
#define RBD_RPDO_0x1600_ENTRY1 PT_TGT_TORQ, 0x00, 16

#define RBD_TPDO_0x1A00_10 0x1A00, 10 // ADH
#define RBD_TPDO_0x1A00_ENTRY0 DC_SWORD, 0x00, 16
#define RBD_TPDO_0x1A00_ENTRY1 PT_TORQ_ACT, 0x00, 16
#define RBD_TPDO_0x1A00_ENTRY2 PC_POS_ACT, 0x00, 32
#define RBD_TPDO_0x1A00_ENTRY3 PC_POS_ACT_IU, 0x00, 32
#define RBD_TPDO_0x1A00_ENTRY4 PV_VELO_ACT, 0x00, 32
#define RBD_TPDO_0x1A00_ENTRY5 MCU_TEMP, 0x00, 32
#define RBD_TPDO_0x1A00_ENTRY6 INVERTER_TEMP, 0x00, 32
#define RBD_TPDO_0x1A00_ENTRY7 PRESSURE_SENSOR, 0x00, 32
#define RBD_TPDO_0x1A00_ENTRY8 INPUT_VOLTAGE, 0x00, 32
#define RBD_TPDO_0x1A00_ENTRY9 DC_ERR_CODE, 0x00, 16

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t rbd_rpdo_entries[] = {
    {RBD_RPDO_0x1600_ENTRY0},
    {RBD_RPDO_0x1600_ENTRY1}};
inline ec_pdo_entry_info_t rbd_tpdo_entries[] = {
    {RBD_TPDO_0x1A00_ENTRY0},
    {RBD_TPDO_0x1A00_ENTRY1},
    {RBD_TPDO_0x1A00_ENTRY2},
    {RBD_TPDO_0x1A00_ENTRY3},
    {RBD_TPDO_0x1A00_ENTRY4},
    {RBD_TPDO_0x1A00_ENTRY5},
    {RBD_TPDO_0x1A00_ENTRY6},
    {RBD_TPDO_0x1A00_ENTRY7},
    {RBD_TPDO_0x1A00_ENTRY8},
    {RBD_TPDO_0x1A00_ENTRY9}};

inline ec_pdo_info_t ecRBD_rpdos[] = {
    {RBD_RPDO_0x1600_2, rbd_rpdo_entries},
}; // ADH : RPDO1 Mapping

inline ec_pdo_info_t ecRBD_tpdos[] = {
    {RBD_TPDO_0x1A00_10, rbd_tpdo_entries},
}; // ADH : TPDO1 Mapping

inline ec_sync_info_t ecRBD_syncs[] = {
    // index, dir, n_pdos, *pdos, watchdog_mode
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecRBD_rpdos, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 1, ecRBD_tpdos, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

//* Public(Exported) Functions -----------------------------------------------*/

class EcRBD final : public EcSlaveBase
{
public:
    typedef struct PdoOfs_
    {
        int ctrlWord, statWord;
        int tgtTorq;
        int actPos, actPosAbs, actVel, actTorq;
        int mcuTemp, ivtTemp;
        int pressSensor, inputVoltage;
        int errCode;
    } PdoOfs;

public:
    EcRBD(uint32_t productCode = RBD_PRODUCT_CODE) : EcSlaveBase(RBD_VENDOR_ID, productCode, RBD_DC_ASSIGN_ACTIVATE)
    {
        m_drvPrm.SetMaxTPU(3000);
    }
    ~EcRBD() {}
    int8_t RegisterPdo();
    EcDriveParam *GetDriveParam() { return &m_drvPrm; }

public:
    PdoOfs ofs{};
    uint16_t errCode = 0;

private:
    EcDriveParam m_drvPrm;
};

inline int8_t EcRBD::RegisterPdo()
{
    if (RegPdoEntry(DC_CWORD, 0x00, &ofs.ctrlWord) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(PT_TGT_TORQ, 0x00, &ofs.tgtTorq) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(DC_SWORD, 0x00, &ofs.statWord) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(PT_TORQ_ACT, 0x00, &ofs.actTorq) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(PC_POS_ACT, 0x00, &ofs.actPosAbs) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(PC_POS_ACT_IU, 0x00, &ofs.actPos) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(PV_VELO_ACT, 0x00, &ofs.actVel) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(MCU_TEMP, 0x00, &ofs.mcuTemp) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(INVERTER_TEMP, 0x00, &ofs.ivtTemp) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(PRESSURE_SENSOR, 0x00, &ofs.pressSensor) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(INPUT_VOLTAGE, 0x00, &ofs.inputVoltage) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(DC_ERR_CODE, 0x00, &ofs.errCode) == (-1))
    {
        return (-1);
    }

    return 0;
}

#endif // DTCORE_ETHERCAT_ECRBD_H_
