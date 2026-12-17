/*!
\file       ecRSPCtrl.hpp
\brief      EtherCAT RSP_CTRL (Smart PDB) Slave Class using igh EtherCAT master (header-only)
\author     Dong-hyun Lee, phenom8305@gamil.com
\date       2025. 07. 29
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECRSPCTRLV2_H_
#define DTCORE_ETHERCAT_ECRSPCTRLV2_H_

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
#define RSP_V2_PID 0x10003201 // V2 robot RSP firmware PID
#define RSP_V2_VID 0x00000A16 // V2 robot RSP vendor ID

/* RSP_CTRL(Smart PDB) Object */
#define RSP_V2_POWER_CTRL 0x3000   // Power Control (RxPDO)
#define RSP_V2_SERVO_ON 0x3010     // Servo On State (RxPDO)
#define RSP_V2_TIMESTAMP 0x3020    // Timestamp (RxPDO)
#define RSP_V2_CRC32 0x3021        // CRC32 (RxPDO)
#define RSP_V2_STATUS 0x2000       // System Status
#define RSP_V2_SYS_STATE 0x2001    // System State
#define RSP_V2_SYS_EVENT 0x2002    // System Event
#define RSP_V2_SYS_ERR 0x2003      // System Error
#define RSP_V2_BAT_VOLT 0x2010     // Battery Voltage
#define RSP_V2_BAT_CURR 0x2011     // Battery Current
#define RSP_V2_BAT_SOC 0x2012      // Battery SoC
#define RSP_V2_BAT_TEMP 0x2013     // Battery Temperature
#define RSP_V2_BAT_ERR 0x2014      // Battery Error (sub1=Word0, sub2=Word1)
#define RSP_V2_MOTOR_CH1 0x2020    // Motor Ch1 (sub1=voltage, sub2=current)
#define RSP_V2_MOTOR_CH2 0x2021    // Motor Ch2 (sub1=voltage, sub2=current)
#define RSP_V2_S12V 0x2030         // S12V (sub1=voltage, sub2=out_voltage, sub3=out_current)
#define RSP_V2_INT48V 0x2031       // Internal 48V (sub1=voltage, sub2=current, sub3=temperature)
#define RSP_V2_EXT48V 0x2032       // External 48V (sub1=voltage, sub2=current, sub3=temperature)
#define RSP_V2_EXT12V 0x2033       // External 12V (sub1=voltage, sub2=current)
#define RSP_V2_EXT15V 0x2034       // External 15V (sub1=voltage, sub2=current)
#define RSP_V2_EXTETC 0x2035       // External ETC (sub1=voltage, sub2=current)
#define RSP_V2_SW_PCB 0x2040       // Switch PCB (sub1=temperature)
#define RSP_V2_TX_TIMESTAMP 0x2050 // Tx Timestamp
#define RSP_V2_TX_CRC32 0x2051     // Tx CRC32

#define RSP_V2_RPDO_0x1600_4 0x1600, 4
#define RSP_V2_RPDO_0x1600_ENTRY0 RSP_V2_POWER_CTRL, 0x00, 16 // Power Control
#define RSP_V2_RPDO_0x1600_ENTRY1 RSP_V2_SERVO_ON, 0x00, 16   // Servo On State
#define RSP_V2_RPDO_0x1600_ENTRY2 RSP_V2_TIMESTAMP, 0x00, 32  // Timestamp
#define RSP_V2_RPDO_0x1600_ENTRY3 RSP_V2_CRC32, 0x00, 32      // CRC32

#define RSP_V2_TPDO_0x1A00_32 0x1A00, 32
/* TxPDO entries — System (0x2000–0x2003, UINT16) */
#define RSP_V2_TPDO_0x1A00_ENTRY0 RSP_V2_STATUS, 0x00, 16    // System Status
#define RSP_V2_TPDO_0x1A00_ENTRY1 RSP_V2_SYS_STATE, 0x00, 16 // System State
#define RSP_V2_TPDO_0x1A00_ENTRY2 RSP_V2_SYS_EVENT, 0x00, 16 // System Event
#define RSP_V2_TPDO_0x1A00_ENTRY3 RSP_V2_SYS_ERR, 0x00, 16   // System Error
/* TxPDO entries — Battery (0x2010–0x2013, UINT16/INT16) */
#define RSP_V2_TPDO_0x1A00_ENTRY4 RSP_V2_BAT_VOLT, 0x00, 16 // Battery Voltage (UINT16, factor 0.1V)
#define RSP_V2_TPDO_0x1A00_ENTRY5 RSP_V2_BAT_CURR, 0x00, 16 // Battery Current (INT16, factor 0.1A)
#define RSP_V2_TPDO_0x1A00_ENTRY6 RSP_V2_BAT_SOC, 0x00, 16  // Battery SoC (UINT16, factor 0.1%)
#define RSP_V2_TPDO_0x1A00_ENTRY7 RSP_V2_BAT_TEMP, 0x00, 16 // Battery Temperature (INT16, factor 0.1°C)
/* TxPDO entries — Battery Error (0x2014, sub1/sub2, UINT32) */
#define RSP_V2_TPDO_0x1A00_ENTRY8 RSP_V2_BAT_ERR, 0x01, 32 // Battery Error Word0 (UINT32)
#define RSP_V2_TPDO_0x1A00_ENTRY9 RSP_V2_BAT_ERR, 0x02, 32 // Battery Error Word1 (UINT32)
/* TxPDO entries — Motor channels (0x2020–0x2021, sub1/sub2, UINT16/INT16) */
#define RSP_V2_TPDO_0x1A00_ENTRY10 RSP_V2_MOTOR_CH1, 0x01, 16 // Motor Ch1 Voltage (UINT16, factor 0.1V)
#define RSP_V2_TPDO_0x1A00_ENTRY11 RSP_V2_MOTOR_CH1, 0x02, 16 // Motor Ch1 Current (INT16, factor 0.1A)
#define RSP_V2_TPDO_0x1A00_ENTRY12 RSP_V2_MOTOR_CH2, 0x01, 16 // Motor Ch2 Voltage (UINT16, factor 0.1V)
#define RSP_V2_TPDO_0x1A00_ENTRY13 RSP_V2_MOTOR_CH2, 0x02, 16 // Motor Ch2 Current (INT16, factor 0.1A)
/* TxPDO entries — S12V (0x2030, sub1/sub2/sub3, UINT16/INT16) */
#define RSP_V2_TPDO_0x1A00_ENTRY14 RSP_V2_S12V, 0x01, 16 // S12V Voltage (UINT16, factor 0.1V)
#define RSP_V2_TPDO_0x1A00_ENTRY15 RSP_V2_S12V, 0x02, 16 // S12VOUT Voltage (UINT16, factor 0.1V)
#define RSP_V2_TPDO_0x1A00_ENTRY16 RSP_V2_S12V, 0x03, 16 // S12VOUT Current (INT16, factor 0.1A)
/* TxPDO entries — Internal 48V (0x2031, sub1/sub2/sub3, UINT16/INT16) */
#define RSP_V2_TPDO_0x1A00_ENTRY17 RSP_V2_INT48V, 0x01, 16 // Internal 48V Voltage (UINT16, factor 0.1V)
#define RSP_V2_TPDO_0x1A00_ENTRY18 RSP_V2_INT48V, 0x02, 16 // Internal 48V Current (INT16, factor 0.1A)
#define RSP_V2_TPDO_0x1A00_ENTRY19 RSP_V2_INT48V, 0x03, 16 // Internal 48V Temperature (INT16, factor 0.1°C)
/* TxPDO entries — External 48V (0x2032, sub1/sub2/sub3, UINT16/INT16) */
#define RSP_V2_TPDO_0x1A00_ENTRY20 RSP_V2_EXT48V, 0x01, 16 // External 48V Voltage (UINT16, factor 0.1V)
#define RSP_V2_TPDO_0x1A00_ENTRY21 RSP_V2_EXT48V, 0x02, 16 // External 48V Current (INT16, factor 0.1A)
#define RSP_V2_TPDO_0x1A00_ENTRY22 RSP_V2_EXT48V, 0x03, 16 // External 48V Temperature (INT16, factor 0.1°C)
/* TxPDO entries — External 12V (0x2033, sub1/sub2, UINT16/INT16) */
#define RSP_V2_TPDO_0x1A00_ENTRY23 RSP_V2_EXT12V, 0x01, 16 // External 12V Voltage (UINT16, factor 0.1V)
#define RSP_V2_TPDO_0x1A00_ENTRY24 RSP_V2_EXT12V, 0x02, 16 // External 12V Current (INT16, factor 0.1A)
/* TxPDO entries — External 15V (0x2034, sub1/sub2, UINT16/INT16) */
#define RSP_V2_TPDO_0x1A00_ENTRY25 RSP_V2_EXT15V, 0x01, 16 // External 15V Voltage (UINT16, factor 0.1V)
#define RSP_V2_TPDO_0x1A00_ENTRY26 RSP_V2_EXT15V, 0x02, 16 // External 15V Current (INT16, factor 0.1A)
/* TxPDO entries — External ETC (0x2035, sub1/sub2, UINT16/INT16) */
#define RSP_V2_TPDO_0x1A00_ENTRY27 RSP_V2_EXTETC, 0x01, 16 // External ETC Voltage (UINT16, factor 0.1V)
#define RSP_V2_TPDO_0x1A00_ENTRY28 RSP_V2_EXTETC, 0x02, 16 // External ETC Current (INT16, factor 0.1A)
/* TxPDO entries — Switch PCB (0x2040, sub1, INT16) */
#define RSP_V2_TPDO_0x1A00_ENTRY29 RSP_V2_SW_PCB, 0x01, 16 // Switch PCB Temperature (INT16, factor 0.1°C)
/* TxPDO entries — Integrity (0x2050–0x2051, UINT32) */
#define RSP_V2_TPDO_0x1A00_ENTRY30 RSP_V2_TX_TIMESTAMP, 0x00, 32 // Tx Timestamp (UINT32, ms)
#define RSP_V2_TPDO_0x1A00_ENTRY31 RSP_V2_TX_CRC32, 0x00, 32     // Tx CRC32 (UINT32)

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t ecRSPCtrlV2_rpdo_entries[] = {
    {RSP_V2_RPDO_0x1600_ENTRY0},
    {RSP_V2_RPDO_0x1600_ENTRY1},
    {RSP_V2_RPDO_0x1600_ENTRY2},
    {RSP_V2_RPDO_0x1600_ENTRY3},
};

inline ec_pdo_entry_info_t ecRSPCtrlV2_tpdo_entries[] = {
    {RSP_V2_TPDO_0x1A00_ENTRY0},  // System Status
    {RSP_V2_TPDO_0x1A00_ENTRY1},  // System State
    {RSP_V2_TPDO_0x1A00_ENTRY2},  // System Event
    {RSP_V2_TPDO_0x1A00_ENTRY3},  // System Error
    {RSP_V2_TPDO_0x1A00_ENTRY4},  // Battery Voltage
    {RSP_V2_TPDO_0x1A00_ENTRY5},  // Battery Current
    {RSP_V2_TPDO_0x1A00_ENTRY6},  // Battery SoC
    {RSP_V2_TPDO_0x1A00_ENTRY7},  // Battery Temperature
    {RSP_V2_TPDO_0x1A00_ENTRY8},  // Battery Error Word0
    {RSP_V2_TPDO_0x1A00_ENTRY9},  // Battery Error Word1
    {RSP_V2_TPDO_0x1A00_ENTRY10}, // Motor Ch1 Voltage
    {RSP_V2_TPDO_0x1A00_ENTRY11}, // Motor Ch1 Current
    {RSP_V2_TPDO_0x1A00_ENTRY12}, // Motor Ch2 Voltage
    {RSP_V2_TPDO_0x1A00_ENTRY13}, // Motor Ch2 Current
    {RSP_V2_TPDO_0x1A00_ENTRY14}, // S12V Voltage
    {RSP_V2_TPDO_0x1A00_ENTRY15}, // S12VOUT Voltage
    {RSP_V2_TPDO_0x1A00_ENTRY16}, // S12VOUT Current
    {RSP_V2_TPDO_0x1A00_ENTRY17}, // Internal 48V Voltage
    {RSP_V2_TPDO_0x1A00_ENTRY18}, // Internal 48V Current
    {RSP_V2_TPDO_0x1A00_ENTRY19}, // Internal 48V Temperature
    {RSP_V2_TPDO_0x1A00_ENTRY20}, // External 48V Voltage
    {RSP_V2_TPDO_0x1A00_ENTRY21}, // External 48V Current
    {RSP_V2_TPDO_0x1A00_ENTRY22}, // External 48V Temperature
    {RSP_V2_TPDO_0x1A00_ENTRY23}, // External 12V Voltage
    {RSP_V2_TPDO_0x1A00_ENTRY24}, // External 12V Current
    {RSP_V2_TPDO_0x1A00_ENTRY25}, // External 15V Voltage
    {RSP_V2_TPDO_0x1A00_ENTRY26}, // External 15V Current
    {RSP_V2_TPDO_0x1A00_ENTRY27}, // External ETC Voltage
    {RSP_V2_TPDO_0x1A00_ENTRY28}, // External ETC Current
    {RSP_V2_TPDO_0x1A00_ENTRY29}, // Switch PCB Temperature
    {RSP_V2_TPDO_0x1A00_ENTRY30}, // Tx Timestamp
    {RSP_V2_TPDO_0x1A00_ENTRY31}, // Tx CRC32
};

inline ec_pdo_info_t ecRSPCtrlV2_rpdos[] = {
    {RSP_V2_RPDO_0x1600_4, ecRSPCtrlV2_rpdo_entries},
};

inline ec_pdo_info_t ecRSPCtrlV2_tpdos[] = {
    {RSP_V2_TPDO_0x1A00_32, ecRSPCtrlV2_tpdo_entries},
};

inline ec_sync_info_t ecRSPCtrlV2_syncs[] = {
    // index, dir, n_pdos, *pdos, watchdog_mode
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecRSPCtrlV2_rpdos, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 1, ecRSPCtrlV2_tpdos, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

//* Public(Exported) Functions -----------------------------------------------*/

class EcRSPCtrlV2 final : public EcSlaveBase
{
public:
    struct PdoOfs
    {
        int pwrCtrl, servoOnState, rpdoTimeStamp, rpdoCrc32;
        int sysStatus, sysState, sysEvent, sysError;
        int batVolt, batCurr, batSoc, batTemp, batErrWord0, batErrWord1;
        int motCh1Volt, motCh1Curr, motCh2Volt, motCh2Curr;
        int s12VVolt, s12VoutVolt, s12VoutCurr;
        int int48VVolt, int48VCurr, int48VTemp;
        int ext48VVolt, ext48VCurr, ext48VTemp, ext12VVolt, ext12VCurr, ext15VVolt, ext15VCurr, extEtcVolt, extEtcCurr;
        int switchPCBTemp, tpdoTimeStamp, tpdoCrc32;
    };

public:
    EcRSPCtrlV2() : EcSlaveBase(RSP_V2_VID, RSP_V2_PID) {}
    ~EcRSPCtrlV2() {}

    int8_t RegisterPdo();

public:
    PdoOfs ofs{};
};

inline int8_t EcRSPCtrlV2::RegisterPdo()
{
    if (RegPdoEntry(RSP_V2_POWER_CTRL, 0x00, &ofs.pwrCtrl))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_SERVO_ON, 0x00, &ofs.servoOnState))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_TIMESTAMP, 0x00, &ofs.rpdoTimeStamp))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_CRC32, 0x00, &ofs.rpdoCrc32))
    {
        return (-1);
    }

    if (RegPdoEntry(RSP_V2_STATUS, 0x00, &ofs.sysStatus))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_SYS_STATE, 0x00, &ofs.sysState))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_SYS_EVENT, 0x00, &ofs.sysEvent))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_SYS_ERR, 0x00, &ofs.sysError))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_BAT_VOLT, 0x00, &ofs.batVolt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_BAT_CURR, 0x00, &ofs.batCurr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_BAT_SOC, 0x00, &ofs.batSoc))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_BAT_TEMP, 0x00, &ofs.batTemp))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_MOTOR_CH1, 0x01, &ofs.motCh1Volt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_MOTOR_CH1, 0x02, &ofs.motCh1Curr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_MOTOR_CH2, 0x01, &ofs.motCh2Volt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_MOTOR_CH2, 0x02, &ofs.motCh2Curr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_INT48V, 0x01, &ofs.int48VVolt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_INT48V, 0x02, &ofs.int48VCurr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_EXT48V, 0x01, &ofs.ext48VVolt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_EXT48V, 0x02, &ofs.ext48VCurr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_EXT12V, 0x01, &ofs.ext12VVolt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_EXT12V, 0x02, &ofs.ext12VCurr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_EXT15V, 0x01, &ofs.ext15VVolt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_EXT15V, 0x02, &ofs.ext15VCurr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_BAT_ERR, 0x01, &ofs.batErrWord0))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_BAT_ERR, 0x02, &ofs.batErrWord1))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_S12V, 0x01, &ofs.s12VVolt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_S12V, 0x02, &ofs.s12VoutVolt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_S12V, 0x03, &ofs.s12VoutCurr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_INT48V, 0x03, &ofs.int48VTemp))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_EXT48V, 0x03, &ofs.ext48VTemp))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_EXTETC, 0x01, &ofs.extEtcVolt))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_EXTETC, 0x02, &ofs.extEtcCurr))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_SW_PCB, 0x01, &ofs.switchPCBTemp))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_TX_TIMESTAMP, 0x00, &ofs.tpdoTimeStamp))
    {
        return (-1);
    }
    if (RegPdoEntry(RSP_V2_TX_CRC32, 0x00, &ofs.tpdoCrc32))
    {
        return (-1);
    }

    return 0;
}

#endif // DTCORE_ETHERCAT_ECRSPCTRLV2_H_
