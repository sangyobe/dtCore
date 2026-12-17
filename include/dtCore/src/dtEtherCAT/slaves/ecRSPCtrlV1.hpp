/*!
\file       ecRSPCtrl.hpp
\brief      EtherCAT RSP_CTRL (Smart PDB) Slave Class using igh EtherCAT master (header-only)
\author     Dong-hyun Lee, phenom8305@gamil.com
\date       2025. 07. 29
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECRSPCTRLV1_H_
#define DTCORE_ETHERCAT_ECRSPCTRLV1_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* Public(Exported) Macro ---------------------------------------------------*/
// Kept exactly as in the original ponytal source: RSP_PID_V1/RSP_VID are both 0x1
// and look name-swapped (RSP_PID_V1 is used as the default vid, RSP_VID as the
// default pid), but the values are identical, so this is preserved as-is rather
// than "corrected" without being able to verify against real hardware.
#define RSP_PID_V1 0x00000001
#define RSP_PID_V2 0x00000002
#define RSP_VID 0x00000001

/* RSP_CTRL(Smart PDB) Object */
#define RSP_CTRL 0x20FF       // Rx Dummy (v1)
#define RSP_PWR_CTRL 0x207F   // Power Control (v2)
#define RSP_FRONT_LED 0x2080  // Front RGB LED Control (v2)
#define RSP_REAR_LED 0x2081   // Rear RGB LED Control (v2)
#define RSP_STATUS 0x2004     // System Status
#define RSP_BAT_VOLT 0x2006   // Battery Voltage
#define RSP_INPUT_VOLT 0x2011 // Input Voltage
#define RSP_INPUT_CURR 0x2016 // Input Current
#define RSP_CH1_VOLT 0x201C   // Ch1 Voltage
#define RSP_CH1_CURR 0x2021   // Ch1 Current
#define RSP_CH2_VOLT 0x2027   // Ch2 Voltage
#define RSP_CH2_CURR 0x202C   // Ch2 Current
#define RSP_CH3_VOLT 0x2032   // Ch3 Voltage
#define RSP_CH3_CURR 0x2037   // Ch3 Current
#define RSP_CH4_VOLT 0x203D   // Ch4 Voltage
#define RSP_CH4_CURR 0x2042   // Ch4 Current
#define RSP_CH5_VOLT 0x2048   // Ch5 Voltage
#define RSP_CH5_CURR 0x204D   // Ch5 Current

#define RSP_RPDO_0x1600_1 0x1600, 1
#define RSP_RPDO_0x1600_3 0x1600, 3

#define RSP_RPDO_0x1600_ENTRY0 RSP_CTRL, 0x00, 32     // Rx Dummy (v1)
#define RSP_RPDO_0x1600_ENTRY1 RSP_PWR_CTRL, 0x00, 16 // Power Control (v2)
#define RSP_RPDO_0x1600_ENTRY2 RSP_FRONT_LED, 0x00, 8 // Front RGB LED Control (v2)
#define RSP_RPDO_0x1600_ENTRY3 RSP_REAR_LED, 0x00, 8  // Rear RGB LED Control (v2)

#define RSP_TPDO_0x1A00_14 0x1A00, 14
#define RSP_TPDO_0x1A00_ENTRY0 RSP_STATUS, 0x00, 32     // System Status
#define RSP_TPDO_0x1A00_ENTRY1 RSP_BAT_VOLT, 0x00, 32   // Battery Voltage
#define RSP_TPDO_0x1A00_ENTRY2 RSP_INPUT_VOLT, 0x00, 32 // Input Voltage
#define RSP_TPDO_0x1A00_ENTRY3 RSP_INPUT_CURR, 0x00, 32 // Input Current
#define RSP_TPDO_0x1A00_ENTRY4 RSP_CH1_VOLT, 0x00, 32   // Ch1 Voltage
#define RSP_TPDO_0x1A00_ENTRY5 RSP_CH1_CURR, 0x00, 32   // Ch1 Current
#define RSP_TPDO_0x1A00_ENTRY6 RSP_CH2_VOLT, 0x00, 32   // Ch2 Voltage
#define RSP_TPDO_0x1A00_ENTRY7 RSP_CH2_CURR, 0x00, 32   // Ch2 Current
#define RSP_TPDO_0x1A00_ENTRY8 RSP_CH3_VOLT, 0x00, 32   // Ch3 Voltage
#define RSP_TPDO_0x1A00_ENTRY9 RSP_CH3_CURR, 0x00, 32   // Ch3 Current
#define RSP_TPDO_0x1A00_ENTRY10 RSP_CH4_VOLT, 0x00, 32  // Ch4 Voltage
#define RSP_TPDO_0x1A00_ENTRY11 RSP_CH4_CURR, 0x00, 32  // Ch4 Current
#define RSP_TPDO_0x1A00_ENTRY12 RSP_CH5_VOLT, 0x00, 32  // Ch5 Voltage
#define RSP_TPDO_0x1A00_ENTRY13 RSP_CH5_CURR, 0x00, 32  // Ch5 Current

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t ecRSPCtrlV1_rpdo_entries_v1[] = {
    {RSP_RPDO_0x1600_ENTRY0}, /* Rx Dummy */
};

inline ec_pdo_entry_info_t ecRSPCtrlV1_rpdo_entries_v2[] = {
    {RSP_RPDO_0x1600_ENTRY1}, /* Power Control */
    {RSP_RPDO_0x1600_ENTRY2}, /* Front RGB LED Control */
    {RSP_RPDO_0x1600_ENTRY3}, /* Rear RGB LED Control */
};

inline ec_pdo_entry_info_t ecRSPCtrlV1_tpdo_entries[] = {
    {RSP_TPDO_0x1A00_ENTRY0},  // System Status
    {RSP_TPDO_0x1A00_ENTRY1},  // Battery Voltage
    {RSP_TPDO_0x1A00_ENTRY2},  // Input Voltage
    {RSP_TPDO_0x1A00_ENTRY3},  // Input Current
    {RSP_TPDO_0x1A00_ENTRY4},  // Ch1 Voltage
    {RSP_TPDO_0x1A00_ENTRY5},  // Ch1 Current
    {RSP_TPDO_0x1A00_ENTRY6},  // Ch2 Voltage
    {RSP_TPDO_0x1A00_ENTRY7},  // Ch2 Current
    {RSP_TPDO_0x1A00_ENTRY8},  // Ch3 Voltage
    {RSP_TPDO_0x1A00_ENTRY9},  // Ch3 Current
    {RSP_TPDO_0x1A00_ENTRY10}, // Ch4 Voltage
    {RSP_TPDO_0x1A00_ENTRY11}, // Ch4 Current
    {RSP_TPDO_0x1A00_ENTRY12}, // Ch5 Voltage
    {RSP_TPDO_0x1A00_ENTRY13}, // Ch5 Current
};

inline ec_pdo_info_t ecRSPCtrlV1_rpdos_v1[] = {
    {RSP_RPDO_0x1600_1, ecRSPCtrlV1_rpdo_entries_v1},
};

inline ec_pdo_info_t ecRSPCtrlV1_rpdos_v2[] = {
    {RSP_RPDO_0x1600_3, ecRSPCtrlV1_rpdo_entries_v2},
};

inline ec_pdo_info_t ecRSPCtrlV1_tpdos[] = {
    {RSP_TPDO_0x1A00_14, ecRSPCtrlV1_tpdo_entries},
};

inline ec_sync_info_t ecRSPCtrlV1_syncs_v1[] = {
    // index, dir, n_pdos, *pdos, watchdog_mode
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecRSPCtrlV1_rpdos_v1, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 1, ecRSPCtrlV1_tpdos, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

inline ec_sync_info_t ecRSPCtrlV1_syncs_v2[] = {
    // index, dir, n_pdos, *pdos, watchdog_mode
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecRSPCtrlV1_rpdos_v2, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 1, ecRSPCtrlV1_tpdos, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

enum class EcRSPVersion : uint32_t
{
    V1 = RSP_PID_V1,
    V2 = RSP_PID_V2,
};

//* Public(Exported) Functions -----------------------------------------------*/

class EcRSPCtrlV1 final : public EcSlaveBase
{
public:
    struct PdoOfs
    {
        int ctrlDummy;                  // v1
        int pwrCtrl, frontLed, rearLed; // v2
        int sysStatus, batVolt, inputVolt, inputCurr;
        int ch1Volt, ch1Curr, ch2Volt, ch2Curr, ch3Volt, ch3Curr, ch4Volt, ch4Curr, ch5Volt, ch5Curr;
    };

public:
    EcRSPCtrlV1(EcRSPVersion ver = EcRSPVersion::V1) : EcSlaveBase(RSP_VID, static_cast<uint32_t>(ver)), m_ver(ver) {}
    ~EcRSPCtrlV1() {}

    int8_t RegisterPdo();

public:
    PdoOfs ofs{};

private:
    EcRSPVersion m_ver;
};

inline int8_t EcRSPCtrlV1::RegisterPdo()
{
    if (m_ver == EcRSPVersion::V2)
    {
        if (RegPdoEntry(RSP_PWR_CTRL, 0x00, &ofs.pwrCtrl))
        {
            return (-1);
        }
        if (RegPdoEntry(RSP_FRONT_LED, 0x00, &ofs.frontLed))
        {
            return (-1);
        }
        if (RegPdoEntry(RSP_REAR_LED, 0x00, &ofs.rearLed))
        {
            return (-1);
        }
    }
    else
    {
        if (RegPdoEntry(RSP_CTRL, 0x00, &ofs.ctrlDummy))
        {
            return (-1);
        }
    }

    if (RegPdoEntry(RSP_STATUS, 0x00, &ofs.sysStatus))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_BAT_VOLT, 0x00, &ofs.batVolt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_INPUT_VOLT, 0x00, &ofs.inputVolt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_INPUT_CURR, 0x00, &ofs.inputCurr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_CH1_VOLT, 0x00, &ofs.ch1Volt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_CH1_CURR, 0x00, &ofs.ch1Curr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_CH2_VOLT, 0x00, &ofs.ch2Volt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_CH2_CURR, 0x00, &ofs.ch2Curr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_CH3_VOLT, 0x00, &ofs.ch3Volt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_CH3_CURR, 0x00, &ofs.ch3Curr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_CH4_VOLT, 0x00, &ofs.ch4Volt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_CH4_CURR, 0x00, &ofs.ch4Curr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_CH5_VOLT, 0x00, &ofs.ch5Volt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_CH5_CURR, 0x00, &ofs.ch5Curr))
    {
        return (-1);
    }

    return 0;
}

#endif // DTCORE_ETHERCAT_ECRSPCTRLV1_H_
