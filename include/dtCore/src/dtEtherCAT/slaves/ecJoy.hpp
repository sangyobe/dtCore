/*!
\file       ecJoy.hpp
\brief      EtherCAT JoyStick Slave Class using igh EtherCAT master (header-only)
\author     Dong-hyun Lee, phenom8305@gamil.com / Seung-jun Kim
\date       2024. 07. 05
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECJOY_H_
#define DTCORE_ETHERCAT_ECJOY_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* Public(Exported) Macro ---------------------------------------------------*/
#define JOY_VENDOR_ID 0xE0000002
#define JOY_PRODUCT_CODE 0x26483152

#define JOY_RPDO_CWORD 0x6040 // Control Word
#define JOY_RPDO_DATA0 0x2100 // Sport idx1 Data
#define JOY_RPDO_DATA1 0x2101 // Sport idx2 Data
#define JOY_RPDO_DATA2 0x2102 // Sport idx3 Data
#define JOY_RPDO_DATA3 0x2103 // Sport idx4 Data
#define JOY_RPDO_DATA4 0x2104 // Sport idx5 Data
#define JOY_RPDO_DATA5 0x2105 // Sport idx6 Data
#define JOY_RPDO_DATA6 0x2106 // Sport idx6 Data
#define JOY_RPDO_DATA7 0x2107 // Sport idx6 Data
#define JOY_RPDO_DATA8 0x2108 // Sport idx6 Data

#define JOY_TPDO_SWORD 0x6041        // Status Word
#define JOY_TPDO_ERROR 0x2140        // SBUS Error
#define JOY_TPDO_SWITCH 0x2120       // A/B/C/D/E/F/G/H/I each 2bit
#define JOY_TPDO_LEFT_X 0x2130       // Left X
#define JOY_TPDO_LEFT_Y 0x2131       // Left Y
#define JOY_TPDO_RIGHT_X 0x2132      // Right X
#define JOY_TPDO_RIGHT_Y 0x2133      // Right Y
#define JOY_TPDO_LEFT_POT 0x2134     // Left Potentiometer
#define JOY_TPDO_LEFT_SLIDER 0x2135  // Left Slider
#define JOY_TPDO_RIGHT_POT 0x2136    // Right Potentiometer
#define JOY_TPDO_RIGHT_SLIDER 0x2137 // Right Slider

#define JOY_RPDO_0x1600_11 0x1600, 11
#define JOY_RPDO_0x1600_ENTRY0 JOY_RPDO_CWORD, 0x00, 16  // Control Word
#define JOY_RPDO_0x1600_ENTRY1 0x0000, 0x00, 16          // 16bit zero padding
#define JOY_RPDO_0x1600_ENTRY2 JOY_RPDO_DATA0, 0x00, 32  // Sport idx1 Data
#define JOY_RPDO_0x1600_ENTRY3 JOY_RPDO_DATA1, 0x00, 32  // Sport idx2 Data
#define JOY_RPDO_0x1600_ENTRY4 JOY_RPDO_DATA2, 0x00, 32  // Sport idx3 Data
#define JOY_RPDO_0x1600_ENTRY5 JOY_RPDO_DATA3, 0x00, 32  // Sport idx4 Data
#define JOY_RPDO_0x1600_ENTRY6 JOY_RPDO_DATA4, 0x00, 32  // Sport idx5 Data
#define JOY_RPDO_0x1600_ENTRY7 JOY_RPDO_DATA5, 0x00, 32  // Sport idx6 Data
#define JOY_RPDO_0x1600_ENTRY8 JOY_RPDO_DATA6, 0x00, 32  // Sport idx7 Data
#define JOY_RPDO_0x1600_ENTRY9 JOY_RPDO_DATA7, 0x00, 32  // Sport idx8 Data
#define JOY_RPDO_0x1600_ENTRY10 JOY_RPDO_DATA8, 0x00, 32 // Sport idx9 Data

#define JOY_TPDO_0x1A00_11 0x1A00, 11
#define JOY_TPDO_0x1A00_ENTRY0 JOY_TPDO_SWORD, 0x00, 16         // Status Word
#define JOY_TPDO_0x1A00_ENTRY1 JOY_TPDO_ERROR, 0x00, 16         // Lost Frame 8bit/Fail Safe 8bit
#define JOY_TPDO_0x1A00_ENTRY2 JOY_TPDO_SWITCH, 0x00, 32        // A/B/C/D/E/F/G/H/I each 2bit
#define JOY_TPDO_0x1A00_ENTRY3 JOY_TPDO_LEFT_X, 0x00, 32        // Left X (-1.0 ~ 1.0)
#define JOY_TPDO_0x1A00_ENTRY4 JOY_TPDO_LEFT_Y, 0x00, 32        // Left Y (-1.0 ~ 1.0)
#define JOY_TPDO_0x1A00_ENTRY5 JOY_TPDO_RIGHT_X, 0x00, 32       // Right X (-1.0 ~ 1.0)
#define JOY_TPDO_0x1A00_ENTRY6 JOY_TPDO_RIGHT_Y, 0x00, 32       // Right Y (-1.0 ~ 1.0)
#define JOY_TPDO_0x1A00_ENTRY7 JOY_TPDO_LEFT_POT, 0x00, 32      // Left Potentiometer (-1.0 ~ 1.0)
#define JOY_TPDO_0x1A00_ENTRY8 JOY_TPDO_LEFT_SLIDER, 0x00, 32   // Left Slider (-1.0 ~ 1.0)
#define JOY_TPDO_0x1A00_ENTRY9 JOY_TPDO_RIGHT_POT, 0x00, 32     // Right Potentiometer (-1.0 ~ 1.0)
#define JOY_TPDO_0x1A00_ENTRY10 JOY_TPDO_RIGHT_SLIDER, 0x00, 32 // Right Slider (-1.0 ~ 1.0)

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t ecJoy_rpdo_entries[] = {
    {JOY_RPDO_0x1600_ENTRY0},
    {JOY_RPDO_0x1600_ENTRY1},
    {JOY_RPDO_0x1600_ENTRY2},
    {JOY_RPDO_0x1600_ENTRY3},
    {JOY_RPDO_0x1600_ENTRY4},
    {JOY_RPDO_0x1600_ENTRY5},
    {JOY_RPDO_0x1600_ENTRY6},
    {JOY_RPDO_0x1600_ENTRY7},
    {JOY_RPDO_0x1600_ENTRY8},
    {JOY_RPDO_0x1600_ENTRY9},
    {JOY_RPDO_0x1600_ENTRY10}};

inline ec_pdo_entry_info_t ecJoy_tpdo_entries[] = {
    {JOY_TPDO_0x1A00_ENTRY0},
    {JOY_TPDO_0x1A00_ENTRY1},
    {JOY_TPDO_0x1A00_ENTRY2},
    {JOY_TPDO_0x1A00_ENTRY3},
    {JOY_TPDO_0x1A00_ENTRY4},
    {JOY_TPDO_0x1A00_ENTRY5},
    {JOY_TPDO_0x1A00_ENTRY6},
    {JOY_TPDO_0x1A00_ENTRY7},
    {JOY_TPDO_0x1A00_ENTRY8},
    {JOY_TPDO_0x1A00_ENTRY9},
    {JOY_TPDO_0x1A00_ENTRY10}};

inline ec_pdo_info_t ecJoy_rpdos[] = {
    {JOY_RPDO_0x1600_11, ecJoy_rpdo_entries}}; // RPDO1 Mapping

inline ec_pdo_info_t ecJoy_tpdos[] = {
    {JOY_TPDO_0x1A00_11, ecJoy_tpdo_entries}}; // TPDO1 Mapping

inline ec_sync_info_t ecJoy_syncs[] = {
    // index, dir, n_pdos, *pdos, watchdog_mode
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecJoy_rpdos, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 1, ecJoy_tpdos, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT}};

//* Public(Exported) Functions -----------------------------------------------*/

class EcJoy final : public EcSlaveBase
{
public:
    struct PdoOfs
    {
        int ctrlWord;
        int data_0, data_1, data_2, data_3, data_4, data_5, data_6, data_7, data_8;
        int statWord, error, button, leftX, leftY, rightX, rightY, leftPot, leftSlider, rightPot, rightSlider;
    };

public:
    EcJoy(uint32_t productCode = JOY_PRODUCT_CODE) : EcSlaveBase(JOY_VENDOR_ID, productCode) {}
    ~EcJoy() {}

    int8_t RegisterPdo();

public:
    PdoOfs ofs{};
};

inline int8_t EcJoy::RegisterPdo()
{
    if (RegPdoEntry(JOY_RPDO_CWORD, 0x00, &ofs.ctrlWord))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_RPDO_DATA0, 0x00, &ofs.data_0))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_RPDO_DATA1, 0x00, &ofs.data_1))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_RPDO_DATA2, 0x00, &ofs.data_2))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_RPDO_DATA3, 0x00, &ofs.data_3))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_RPDO_DATA4, 0x00, &ofs.data_4))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_RPDO_DATA5, 0x00, &ofs.data_5))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_RPDO_DATA6, 0x00, &ofs.data_6))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_RPDO_DATA7, 0x00, &ofs.data_7))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_RPDO_DATA8, 0x00, &ofs.data_8))
    {
        return (-1);
    }

    if (RegPdoEntry(JOY_TPDO_SWORD, 0x00, &ofs.statWord))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_TPDO_ERROR, 0x00, &ofs.error))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_TPDO_SWITCH, 0x00, &ofs.button))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_TPDO_LEFT_X, 0x00, &ofs.leftX))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_TPDO_LEFT_Y, 0x00, &ofs.leftY))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_TPDO_RIGHT_X, 0x00, &ofs.rightX))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_TPDO_RIGHT_Y, 0x00, &ofs.rightY))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_TPDO_LEFT_POT, 0x00, &ofs.leftPot))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_TPDO_LEFT_SLIDER, 0x00, &ofs.leftSlider))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_TPDO_RIGHT_POT, 0x00, &ofs.rightPot))
    {
        return (-1);
    }
    if (RegPdoEntry(JOY_TPDO_RIGHT_SLIDER, 0x00, &ofs.rightSlider))
    {
        return (-1);
    }

    return (0);
}

#endif // DTCORE_ETHERCAT_ECJOY_H_
