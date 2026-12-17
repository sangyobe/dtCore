/*!
\file       ecAidin.hpp
\brief      EtherCAT Aidin 6-axis F/T+IMU Sensor Slave Class using igh EtherCAT master (header-only)
\author     Kukhyun Ahn
\date       2025. 06. 05
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECAIDIN_H_
#define DTCORE_ETHERCAT_ECAIDIN_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* Public(Exported) Macro ---------------------------------------------------*/
#define AIDIN_VENDOR_ID 0x0355
#define AIDIN_PRODUCT_CODE 0x3030

#define AIDIN_CTRL 0x7000 // Sensor control (bit-addressed)
#define AIDIN_DATA 0x6000 // Force/Torque/IMU data

#define AIDIN_RPDO_0x1600_7 0x1600, 7
#define AIDIN_RPDO_0x1600_ENTRY0 AIDIN_CTRL, 0x01, 1 // BIAS_ON
#define AIDIN_RPDO_0x1600_ENTRY1 AIDIN_CTRL, 0x02, 1 // ACC_ON
#define AIDIN_RPDO_0x1600_ENTRY2 AIDIN_CTRL, 0x03, 1 // GYRO_ON
#define AIDIN_RPDO_0x1600_ENTRY3 AIDIN_CTRL, 0x04, 1 // NC
#define AIDIN_RPDO_0x1600_ENTRY4 AIDIN_CTRL, 0x05, 1 // NC
#define AIDIN_RPDO_0x1600_ENTRY5 AIDIN_CTRL, 0x06, 1 // NC
#define AIDIN_RPDO_0x1600_ENTRY6 0x0, 0x00, 2        // Gap

#define AIDIN_TPDO_0x1A00_17 0x1A00, 17
#define AIDIN_TPDO_0x1A00_ENTRY0 AIDIN_DATA, 0x01, 32  // Force x
#define AIDIN_TPDO_0x1A00_ENTRY1 AIDIN_DATA, 0x02, 32  // Force y
#define AIDIN_TPDO_0x1A00_ENTRY2 AIDIN_DATA, 0x03, 32  // Force z
#define AIDIN_TPDO_0x1A00_ENTRY3 AIDIN_DATA, 0x04, 32  // Torque x
#define AIDIN_TPDO_0x1A00_ENTRY4 AIDIN_DATA, 0x05, 32  // Torque y
#define AIDIN_TPDO_0x1A00_ENTRY5 AIDIN_DATA, 0x06, 32  // Torque z
#define AIDIN_TPDO_0x1A00_ENTRY6 AIDIN_DATA, 0x07, 32  // Out of Range
#define AIDIN_TPDO_0x1A00_ENTRY7 AIDIN_DATA, 0x08, 32  // Out of Range status
#define AIDIN_TPDO_0x1A00_ENTRY8 AIDIN_DATA, 0x09, 32  // Acceleration x
#define AIDIN_TPDO_0x1A00_ENTRY9 AIDIN_DATA, 0x0a, 32  // Acceleration y
#define AIDIN_TPDO_0x1A00_ENTRY10 AIDIN_DATA, 0x0b, 32 // Acceleration z
#define AIDIN_TPDO_0x1A00_ENTRY11 AIDIN_DATA, 0x0c, 32 // Angular Rate x
#define AIDIN_TPDO_0x1A00_ENTRY12 AIDIN_DATA, 0x0d, 32 // Angular Rate y
#define AIDIN_TPDO_0x1A00_ENTRY13 AIDIN_DATA, 0x0e, 32 // Angular Rate z
#define AIDIN_TPDO_0x1A00_ENTRY14 AIDIN_DATA, 0x0f, 32 // Temperature
#define AIDIN_TPDO_0x1A00_ENTRY15 AIDIN_DATA, 0x10, 1  // AidinDataValid
#define AIDIN_TPDO_0x1A00_ENTRY16 0x0, 0x00, 7         // Status gap

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t ecAidin_rpdo_entries[] = {
    {AIDIN_RPDO_0x1600_ENTRY0},
    {AIDIN_RPDO_0x1600_ENTRY1},
    {AIDIN_RPDO_0x1600_ENTRY2},
    {AIDIN_RPDO_0x1600_ENTRY3},
    {AIDIN_RPDO_0x1600_ENTRY4},
    {AIDIN_RPDO_0x1600_ENTRY5},
    {AIDIN_RPDO_0x1600_ENTRY6}};

inline ec_pdo_entry_info_t ecAidin_tpdo_entries[] = {
    {AIDIN_TPDO_0x1A00_ENTRY0},
    {AIDIN_TPDO_0x1A00_ENTRY1},
    {AIDIN_TPDO_0x1A00_ENTRY2},
    {AIDIN_TPDO_0x1A00_ENTRY3},
    {AIDIN_TPDO_0x1A00_ENTRY4},
    {AIDIN_TPDO_0x1A00_ENTRY5},
    {AIDIN_TPDO_0x1A00_ENTRY6},
    {AIDIN_TPDO_0x1A00_ENTRY7},
    {AIDIN_TPDO_0x1A00_ENTRY8},
    {AIDIN_TPDO_0x1A00_ENTRY9},
    {AIDIN_TPDO_0x1A00_ENTRY10},
    {AIDIN_TPDO_0x1A00_ENTRY11},
    {AIDIN_TPDO_0x1A00_ENTRY12},
    {AIDIN_TPDO_0x1A00_ENTRY13},
    {AIDIN_TPDO_0x1A00_ENTRY14},
    {AIDIN_TPDO_0x1A00_ENTRY15},
    {AIDIN_TPDO_0x1A00_ENTRY16}};

inline ec_pdo_info_t ecAidin_rpdos[] = {
    {AIDIN_RPDO_0x1600_7, ecAidin_rpdo_entries}}; // Channel 1

inline ec_pdo_info_t ecAidin_tpdos[] = {
    {AIDIN_TPDO_0x1A00_17, ecAidin_tpdo_entries}}; // Channel 1

inline ec_sync_info_t ecAidin_syncs[] = {
    // index, dir, n_pdos, *pdos, watchdog_mode
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecAidin_rpdos, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 1, ecAidin_tpdos, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT}};

//* Public(Exported) Functions -----------------------------------------------*/

class EcAidin final : public EcSlaveBase
{
public:
    struct PdoOfs
    {
        int biasOn, accOn, gyroOn;
        int fx, fy, fz, tx, ty, tz;
        int outOfRange, outOfRangeStatus;
        int accelX, accelY, accelZ;
        int angularRateX, angularRateY, angularRateZ;
        int temperature;
        int dataValid;
        unsigned int biasOnBitPos, accOnBitPos, gyroOnBitPos, dataValidBitPos;
    };

public:
    EcAidin(uint32_t productCode = AIDIN_PRODUCT_CODE) : EcSlaveBase(AIDIN_VENDOR_ID, productCode) {}
    ~EcAidin() {}

    int8_t RegisterPdo();

public:
    PdoOfs ofs{};
};

inline int8_t EcAidin::RegisterPdo()
{
    if (RegPdoEntryBit(AIDIN_CTRL, 0x01, &ofs.biasOn, &ofs.biasOnBitPos))
    {
        return (-1);
    }
    if (RegPdoEntryBit(AIDIN_CTRL, 0x02, &ofs.accOn, &ofs.accOnBitPos))
    {
        return (-1);
    }
    if (RegPdoEntryBit(AIDIN_CTRL, 0x03, &ofs.gyroOn, &ofs.gyroOnBitPos))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x01, &ofs.fx))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x02, &ofs.fy))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x03, &ofs.fz))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x04, &ofs.tx))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x05, &ofs.ty))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x06, &ofs.tz))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x07, &ofs.outOfRange))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x08, &ofs.outOfRangeStatus))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x09, &ofs.accelX))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x0a, &ofs.accelY))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x0b, &ofs.accelZ))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x0c, &ofs.angularRateX))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x0d, &ofs.angularRateY))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x0e, &ofs.angularRateZ))
    {
        return (-1);
    }
    if (RegPdoEntry(AIDIN_DATA, 0x0f, &ofs.temperature))
    {
        return (-1);
    }
    if (RegPdoEntryBit(AIDIN_DATA, 0x10, &ofs.dataValid, &ofs.dataValidBitPos))
    {
        return (-1);
    }
    return 0;
}

#endif // DTCORE_ETHERCAT_ECAIDIN_H_
