/*!
\file       ecElmo.hpp
\brief      EtherCAT Elmo Slave Class using igh EtherCAT master (header-only)
\author     Dong-hyun Lee, phenom8305@gamil.com
\date       2021. 02. 05
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECELMO_H_
#define DTCORE_ETHERCAT_ECELMO_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/CiA402Object.h"
#include "dtCore/src/dtEtherCAT/ecDriveParam.h"
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* System-Specific Headers --------------------------------------------------*/
//* Public(Exported) Macro ---------------------------------------------------*/
// example CA[1]
// object index = 0x3000 + ('C'- 65)*26 + ('A'- 65)
// object sub index = 1
#define ELMO_OBJ(C1, C2) (0x3000 + (C1 - 65) * 26 + (C2 - 65))

// driver specific object
#define ELMO_VENDOR_ID 0x0000009a
#define ELMO_PRODUCT_CODE 0x00030924
#define ELMO_DC_ASSIGN_ACTIVE 0x0700

#define ELMO_TPDO_ANALOG_INPUT 0x2205 /* Analog Input */

#define ELMO_RPDO_0x1600_3 0x1600, 3 // Exclude 0x1601-0x1606
#define ELMO_RPDO_0x1601_2 0x1601, 2 // Exclude 0x1600, 0x1602-0x1606
#define ELMO_RPDO_0x1602_2 0x1602, 2 // Exclude 0x1600-0x1601, 0x1603-0x1606
#define ELMO_RPDO_0x1603_4 0x1603, 4 // Exclude 0x1600-0x1602, 0x1604-0x1606
#define ELMO_RPDO_0x1604_4 0x1604, 4 // Exclude 0x1600-0x1603, 0x1605-0x1606
#define ELMO_RPDO_0x1605_6 0x1605, 6 // Exclude 0x1600-0x1604, 0x1606
#define ELMO_RPDO_0x1606_6 0x1606, 6 // Exclude 0x1600-0x1605
#define ELMO_RPDO_0x160A_1 0x160A, 1
#define ELMO_RPDO_0x160B_1 0x160B, 1
#define ELMO_RPDO_0x160C_1 0x160C, 1
#define ELMO_RPDO_0x160D_1 0x160D, 1
#define ELMO_RPDO_0x160E_1 0x160E, 1
#define ELMO_RPDO_0x160F_1 0x160F, 1
#define ELMO_RPDO_0x1610_1 0x1610, 1
#define ELMO_RPDO_0x1611_1 0x1611, 1
#define ELMO_RPDO_0x1612_1 0x1612, 1
#define ELMO_RPDO_0x1613_1 0x1613, 1
#define ELMO_RPDO_0x1614_1 0x1614, 1
#define ELMO_RPDO_0x1615_1 0x1615, 1
#define ELMO_RPDO_0x1616_1 0x1616, 1
#define ELMO_RPDO_0x1617_1 0x1617, 1
#define ELMO_RPDO_0x1618_1 0x1618, 1
#define ELMO_RPDO_0x1619_1 0x1619, 1
#define ELMO_RPDO_0x161A_1 0x161A, 1
#define ELMO_RPDO_0x161B_1 0x161B, 1
#define ELMO_RPDO_0x161C_1 0x161C, 1
#define ELMO_RPDO_0x161D_1 0x161D, 1
#define ELMO_RPDO_0x161E_1 0x161E, 1

#define ELMO_RPDO_0x1600_ENTRY0 PP_TGT_POS, 0x00, 32
#define ELMO_RPDO_0x1600_ENTRY1 DIGI_OUTPUT, 0x01, 32
#define ELMO_RPDO_0x1600_ENTRY2 DC_CWORD, 0x00, 16

#define ELMO_RPDO_0x1601_ENTRY0 PV_TGT_VELO, 0x00, 32
#define ELMO_RPDO_0x1601_ENTRY1 DC_CWORD, 0x00, 16

#define ELMO_RPDO_0x1602_ENTRY0 PT_TGT_TORQ, 0x00, 16
#define ELMO_RPDO_0x1602_ENTRY1 DC_CWORD, 0x00, 16

#define ELMO_RPDO_0x1603_ENTRY0 PP_TGT_POS, 0x00, 32
#define ELMO_RPDO_0x1603_ENTRY1 DIGI_OUTPUT, 0x01, 32
#define ELMO_RPDO_0x1603_ENTRY2 CS_VELO_OFFSET, 0x00, 32
#define ELMO_RPDO_0x1603_ENTRY3 DC_CWORD, 0x00, 16

#define ELMO_RPDO_0x1604_ENTRY0 PP_TGT_POS, 0x00, 32
#define ELMO_RPDO_0x1604_ENTRY1 PV_TGT_VELO, 0x00, 32
#define ELMO_RPDO_0x1604_ENTRY2 PT_MAX_TORQ, 0x00, 16
#define ELMO_RPDO_0x1604_ENTRY3 DC_CWORD, 0x00, 16

#define ELMO_RPDO_0x1605_ENTRY0 PP_TGT_POS, 0x00, 32
#define ELMO_RPDO_0x1605_ENTRY1 PV_TGT_VELO, 0x00, 32
#define ELMO_RPDO_0x1605_ENTRY2 PT_TGT_TORQ, 0x00, 16
#define ELMO_RPDO_0x1605_ENTRY3 PT_MAX_TORQ, 0x00, 16
#define ELMO_RPDO_0x1605_ENTRY4 DC_CWORD, 0x00, 16
#define ELMO_RPDO_0x1605_ENTRY5 MO_MODE_OP, 0x00, 8

#define ELMO_RPDO_0x1606_ENTRY0 PP_TGT_POS, 0x00, 32
#define ELMO_RPDO_0x1606_ENTRY1 DIGI_OUTPUT, 0x01, 32
#define ELMO_RPDO_0x1606_ENTRY2 PV_TGT_VELO, 0x00, 32
#define ELMO_RPDO_0x1606_ENTRY3 CS_VELO_OFFSET, 0x00, 32
#define ELMO_RPDO_0x1606_ENTRY4 CS_TORQ_OFFSET, 0x00, 16
#define ELMO_RPDO_0x1606_ENTRY5 DC_CWORD, 0x00, 16

#define ELMO_RPDO_0x160A_ENTRY DC_CWORD, 0x00, 16         /* Controlword */
#define ELMO_RPDO_0x160B_ENTRY MO_MODE_OP, 0x00, 8        /* Mode of Operation */
#define ELMO_RPDO_0x160C_ENTRY PT_TGT_TORQ, 0x00, 16      /* Target torque */
#define ELMO_RPDO_0x160D_ENTRY PT_MAX_TORQ, 0x00, 16      /* Max. torque */
#define ELMO_RPDO_0x160E_ENTRY PT_MAX_CURR, 0x00, 16      /* Max. current */
#define ELMO_RPDO_0x160F_ENTRY PP_TGT_POS, 0x00, 32       /* Target Position */
#define ELMO_RPDO_0x1610_ENTRY PP_MAX_PROF_VELO, 0x00, 32 /* Max. Profile Velocity */
#define ELMO_RPDO_0x1611_ENTRY PP_PROF_VELO, 0x00, 32     /* Profile Velocity */
#define ELMO_RPDO_0x1612_ENTRY PP_END_VELO, 0x00, 32      /* End Velocity */
#define ELMO_RPDO_0x1613_ENTRY PP_PROF_ACCL, 0x00, 32     /* Profile Acceleration */
#define ELMO_RPDO_0x1614_ENTRY PP_PROF_DECL, 0x00, 32     /* Profile Deceleration */
#define ELMO_RPDO_0x1615_ENTRY PT_TORQ_SLOPE, 0x00, 16    /* Torque slope */
#define ELMO_RPDO_0x1616_ENTRY CS_POS_OFFSET, 0x00, 32    /* Position offset */
#define ELMO_RPDO_0x1617_ENTRY CS_VELO_OFFSET, 0x00, 32   /* Velocity offset */
#define ELMO_RPDO_0x1618_ENTRY CS_TORQ_OFFSET, 0x00, 16   /* Torque offset */
#define ELMO_RPDO_0x1619_ENTRY TP_FUNC, 0x00, 16          /* Touch probe function */
#define ELMO_RPDO_0x161A_ENTRY IP_DATA_REC, 0x01, 32      /* Interpolated data record(1) */
#define ELMO_RPDO_0x161B_ENTRY IP_DATA_REC, 0x02, 32      /* Interpolated data record(2) */
#define ELMO_RPDO_0x161C_ENTRY PV_TGT_VELO, 0x00, 32      /* Target velocity */
#define ELMO_RPDO_0x161D_ENTRY DIGI_OUTPUT, 0x01, 32      /* Physical outputs */
#define ELMO_RPDO_0x161E_ENTRY PP_MAX_PROF_VELO, 0x00, 8  /* Polarity */

#define ELMO_TPDO_0x1A00_3 0x1A00, 3
#define ELMO_TPDO_0x1A01_4 0x1A01, 4
#define ELMO_TPDO_0x1A02_4 0x1A02, 4
#define ELMO_TPDO_0x1A03_4 0x1A03, 4
#define ELMO_TPDO_0x1A04_5 0x1A04, 5
#define ELMO_TPDO_0x1A0A_1 0x1A0A, 1
#define ELMO_TPDO_0x1A0B_1 0x1A0B, 1
#define ELMO_TPDO_0x1A0C_1 0x1A0C, 1
#define ELMO_TPDO_0x1A0D_1 0x1A0D, 1
#define ELMO_TPDO_0x1A0E_1 0x1A0E, 1
#define ELMO_TPDO_0x1A0F_1 0x1A0F, 1
#define ELMO_TPDO_0x1A10_1 0x1A10, 1
#define ELMO_TPDO_0x1A11_1 0x1A11, 1
#define ELMO_TPDO_0x1A12_1 0x1A12, 1
#define ELMO_TPDO_0x1A13_1 0x1A13, 1
#define ELMO_TPDO_0x1A14_1 0x1A14, 1
#define ELMO_TPDO_0x1A15_1 0x1A15, 1
#define ELMO_TPDO_0x1A16_1 0x1A16, 1
#define ELMO_TPDO_0x1A17_1 0x1A17, 1
#define ELMO_TPDO_0x1A18_1 0x1A18, 1
#define ELMO_TPDO_0x1A19_1 0x1A19, 1
#define ELMO_TPDO_0x1A1A_1 0x1A1A, 1
#define ELMO_TPDO_0x1A1B_1 0x1A1B, 1
#define ELMO_TPDO_0x1A1C_1 0x1A1C, 1
#define ELMO_TPDO_0x1A1D_1 0x1A1D, 1
#define ELMO_TPDO_0x1A1E_1 0x1A1E, 1
#define ELMO_TPDO_0x1A1F_1 0x1A1F, 1

#define ELMO_TPDO_0x1A00_ENTRY0 PC_POS_ACT, 0x00, 32
#define ELMO_TPDO_0x1A00_ENTRY1 DIGI_INPUT, 0x00, 32
#define ELMO_TPDO_0x1A00_ENTRY2 DC_SWORD, 0x00, 16

#define ELMO_TPDO_0x1A01_ENTRY0 PC_POS_ACT, 0x00, 32
#define ELMO_TPDO_0x1A01_ENTRY1 PV_VELO_DMD, 0x00, 32
#define ELMO_TPDO_0x1A01_ENTRY2 PT_TORQ_DMD, 0x00, 16
#define ELMO_TPDO_0x1A01_ENTRY3 DC_SWORD, 0x00, 16

#define ELMO_TPDO_0x1A02_ENTRY0 PC_POS_ACT, 0x00, 32
#define ELMO_TPDO_0x1A02_ENTRY1 PT_TORQ_ACT, 0x00, 16
#define ELMO_TPDO_0x1A02_ENTRY2 DC_SWORD, 0x00, 16
#define ELMO_TPDO_0x1A02_ENTRY3 MO_MODE_OP_DISP, 0x00, 8

#define ELMO_TPDO_0x1A03_ENTRY0 PC_POS_ACT, 0x00, 32
#define ELMO_TPDO_0x1A03_ENTRY1 DIGI_INPUT, 0x00, 32
#define ELMO_TPDO_0x1A03_ENTRY2 PV_VELO_ACT, 0x00, 32
#define ELMO_TPDO_0x1A03_ENTRY3 DC_SWORD, 0x00, 16

#define ELMO_TPDO_0x1A04_ENTRY0 PC_POS_ACT, 0x00, 32
#define ELMO_TPDO_0x1A04_ENTRY1 PC_FL_ERR_ACT, 0x00, 32
#define ELMO_TPDO_0x1A04_ENTRY2 PC_POS_WIN, 0x00, 16
#define ELMO_TPDO_0x1A04_ENTRY3 DC_SWORD, 0x00, 16
#define ELMO_TPDO_0x1A04_ENTRY4 MO_MODE_OP_DISP, 0x00, 8

#define ELMO_TPDO_0x1A0A_ENTRY DC_SWORD, 0x00, 16               /* Status word */
#define ELMO_TPDO_0x1A0B_ENTRY MO_MODE_OP_DISP, 0x00, 8         /* Mode of operation display */
#define ELMO_TPDO_0x1A0C_ENTRY PC_POS_DMD, 0x00, 32             /* Position Demand [UU] */
#define ELMO_TPDO_0x1A0D_ENTRY PC_POS_ACT_IU, 0x00, 32          /* Actual position [cnt] */
#define ELMO_TPDO_0x1A0E_ENTRY PC_POS_ACT, 0x00, 32             /* Position actual value */
#define ELMO_TPDO_0x1A0F_ENTRY PV_VELO_SEN_ACT, 0x00, 32        /* Velocity sensor actual value [cnt/sec] */
#define ELMO_TPDO_0x1A10_ENTRY PV_VELO_DMD, 0x00, 32            /* Velocity demand [cnt/sec] */
#define ELMO_TPDO_0x1A11_ENTRY PV_VELO_ACT, 0x00, 32            /* Velocity actual value */
#define ELMO_TPDO_0x1A12_ENTRY PT_TORQ_DMD, 0x00, 16            /* Torque demand value */
#define ELMO_TPDO_0x1A13_ENTRY PT_TORQ_ACT, 0x00, 16            /* Torque actual value */
#define ELMO_TPDO_0x1A14_ENTRY TP_STATUS, 0x00, 16              /* Touch Probe status */
#define ELMO_TPDO_0x1A15_ENTRY TP_1POS_EDGE, 0x00, 32           /* Touch Probe Pos1 Positive */
#define ELMO_TPDO_0x1A16_ENTRY TP_1NEG_EDGE, 0x00, 32           /* Touch Probe Pos1 Negative */
#define ELMO_TPDO_0x1A17_ENTRY TP_2POS_EDGE, 0x00, 32           /* Touch Probe Pos2 Positive */
#define ELMO_TPDO_0x1A18_ENTRY TP_2NEG_EDGE, 0x00, 32           /* DC link circuit voltage */
#define ELMO_TPDO_0x1A19_ENTRY PC_FL_ERR_ACT, 0x00, 32          /* Position Following error */
#define ELMO_TPDO_0x1A1A_ENTRY PC_CTRL_EFFORT, 0x00, 32         /* Control Effort [cnt/sec] */
#define ELMO_TPDO_0x1A1B_ENTRY PC_POS_DMD_INC, 0x00, 32         /* Position Demand Value [cnt] */
#define ELMO_TPDO_0x1A1C_ENTRY DIGI_INPUT, 0x00, 32             /* Digital Inputs */
#define ELMO_TPDO_0x1A1D_ENTRY ELMO_TPDO_ANALOG_INPUT, 0x00, 16 /* Analog Input */
#define ELMO_TPDO_0x1A1E_ENTRY ELMO_AUX_POS, 0x00, 32           /* Auxiliary position actual value */
#define ELMO_TPDO_0x1A1F_ENTRY PT_CURR_ACT, 0x00, 16            /* Current actual value */

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t ecElmo_rpdo_entries[] = {
    {ELMO_RPDO_0x1602_ENTRY0},
    {ELMO_RPDO_0x1602_ENTRY1},
};

inline ec_pdo_entry_info_t ecElmo_tpdo_entries[] = {
    {ELMO_TPDO_0x1A03_ENTRY0},
    {ELMO_TPDO_0x1A03_ENTRY1},
    {ELMO_TPDO_0x1A03_ENTRY2},
    {ELMO_TPDO_0x1A03_ENTRY3},
    {ELMO_TPDO_0x1A1E_ENTRY},
};

inline ec_pdo_info_t ecElmo_rpdos[] = {
    {ELMO_RPDO_0x1602_2, ecElmo_rpdo_entries},
}; /* RPDO1 Mapping */

inline ec_pdo_info_t ecElmo_tpdos[] = {
    {ELMO_TPDO_0x1A03_4, ecElmo_tpdo_entries + 0}, /* TPDO1 Mapping */
    {ELMO_TPDO_0x1A1E_1, ecElmo_tpdo_entries + 4},
};

inline ec_sync_info_t ecElmo_syncs[] = {
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecElmo_rpdos, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 2, ecElmo_tpdos, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

//* Public(Exported) Functions -----------------------------------------------*/

class EcElmo final : public EcSlaveBase
{
public:
    typedef struct PdoOfs_
    {
        int ctrlWord, statWord;
        int tgtTorq;
        int actPos, actVel;
        int digitalInput;
        int actAuxPos;
    } PdoOfs;

public:
    EcElmo(uint32_t productCode = ELMO_PRODUCT_CODE) : EcSlaveBase(ELMO_VENDOR_ID, productCode, ELMO_DC_ASSIGN_ACTIVE) {}
    ~EcElmo() {}

    int8_t RegisterPdo();
    EcDriveParam *GetDriveParam() { return &m_drvPrm; }

public:
    PdoOfs ofs{};

private:
    EcDriveParam m_drvPrm;
};

inline int8_t EcElmo::RegisterPdo()
{
    if (RegPdoEntry(PT_TGT_TORQ, 0x00, &ofs.tgtTorq) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(DC_CWORD, 0x00, &ofs.ctrlWord) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(PC_POS_ACT, 0x00, &ofs.actPos) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(DIGI_INPUT, 0x00, &ofs.digitalInput) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(PV_VELO_ACT, 0x00, &ofs.actVel) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(DC_SWORD, 0x00, &ofs.statWord) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(ELMO_AUX_POS, 0x00, &ofs.actAuxPos) == (-1))
    {
        return (-1);
    }

    return 0;
}

#endif // DTCORE_ETHERCAT_ECELMO_H_
