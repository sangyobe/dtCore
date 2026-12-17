/*!
\file       ecImu.hpp
\brief      EtherCAT Imu Slave Class using igh EtherCAT master (header-only)
\author     Dong-hyun Lee, phenom8305@gamil.com
\date       2024. 07. 05
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECIMU_H_
#define DTCORE_ETHERCAT_ECIMU_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/CiA402Object.h"
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* Public(Exported) Macro ---------------------------------------------------*/
#define IMU_VENDOR_ID 0xE0000002
#define IMU_PRODUCT_CODE 0x26483252

#define IMU_CWORD 0x6040      // Control Word
#define IMU_SWORD 0x6041      // Status Word
#define IMU_EULER_Z 0x2300    // EulerZYX, Z [deg]
#define IMU_EULER_Y 0x2301    // EulerZYX, Y [deg]
#define IMU_EULER_X 0x2302    // EulerZYX, X [deg]
#define IMU_QUATER_W 0x2310   // Quaternion, W
#define IMU_QUATER_X 0x2311   // Quaternion, X
#define IMU_QUATER_Y 0x2312   // Quaternion, Y
#define IMU_QUATER_Z 0x2313   // Quaternion, Z
#define IMU_GYRO_X 0x2320     // Gyro, X [dps]
#define IMU_GYRO_Y 0x2321     // Gyro, Y [dps]
#define IMU_GYRO_Z 0x2322     // Gyro, Z [dps]
#define IMU_ACC_X 0x2331      // Accel, X [g]
#define IMU_ACC_Y 0x2332      // Accel, Y [g]
#define IMU_ACC_Z 0x2333      // Accel, Z [g]
#define IMU_TIME_STAMP 0x2340 // TimeStamp [cnt]

#define IMU_RPDO_0x1600_1 0x1600, 1
#define IMU_RPDO_0x1600_ENTRY0 IMU_CWORD, 0x00, 16 // Control Word

#define IMU_TPDO_0x1A00_12 0x1A00, 12
#define IMU_TPDO_0x1A01_13 0x1A01, 13

/* Euler Angle Mode */
#define IMU_TPDO_0x1A00_ENTRY0 IMU_SWORD, 0x00, 16       // Status Word
#define IMU_TPDO_0x1A00_ENTRY1 0x0000, 0x00, 16          // 16bit Zero Padding
#define IMU_TPDO_0x1A00_ENTRY2 IMU_EULER_Z, 0x00, 32     // EulerZYX, Z [deg]
#define IMU_TPDO_0x1A00_ENTRY3 IMU_EULER_Y, 0x00, 32     // EulerZYX, Y [deg]
#define IMU_TPDO_0x1A00_ENTRY4 IMU_EULER_X, 0x00, 32     // EulerZYX, X [deg]
#define IMU_TPDO_0x1A00_ENTRY5 IMU_GYRO_X, 0x00, 32      // Gyro, X [dps]
#define IMU_TPDO_0x1A00_ENTRY6 IMU_GYRO_Y, 0x00, 32      // Gyro, Y [dps]
#define IMU_TPDO_0x1A00_ENTRY7 IMU_GYRO_Z, 0x00, 32      // Gyro, Z [dps]
#define IMU_TPDO_0x1A00_ENTRY8 IMU_ACC_X, 0x00, 32       // Accel, X [g]
#define IMU_TPDO_0x1A00_ENTRY9 IMU_ACC_Y, 0x00, 32       // Accel, Y [g]
#define IMU_TPDO_0x1A00_ENTRY10 IMU_ACC_Z, 0x00, 32      // Accel, Z [g]
#define IMU_TPDO_0x1A00_ENTRY11 IMU_TIME_STAMP, 0x00, 32 // TimeStamp [cnt]

/* Quaternion Mode */
// #define IMU_TPDO_0x1A00_ENTRY0   IMU_SWORD,      0x00, 16  // Status Word
// #define IMU_TPDO_0x1A00_ENTRY1   0x0000,         0x00, 16  // 16bit Zero Padding
// #define IMU_TPDO_0x1A00_ENTRY2   IMU_QUATER_W,   0x00, 32  // Quaternion, W
// #define IMU_TPDO_0x1A00_ENTRY3   IMU_QUATER_X,   0x00, 32  // Quaternion, X
// #define IMU_TPDO_0x1A00_ENTRY4   IMU_QUATER_Y,   0x00, 32  // Quaternion, Y
// #define IMU_TPDO_0x1A00_ENTRY5   IMU_QUATER_Z,   0x00, 32  // Quaternion, Z
// #define IMU_TPDO_0x1A00_ENTRY6   IMU_GYRO_X,     0x00, 32  // Gyro, X [dps]
// #define IMU_TPDO_0x1A00_ENTRY7   IMU_GYRO_Y,     0x00, 32  // Gyro, Y [dps]
// #define IMU_TPDO_0x1A00_ENTRY8   IMU_GYRO_Z,     0x00, 32  // Gyro, Z [dps]
// #define IMU_TPDO_0x1A00_ENTRY9   IMU_ACC_X,      0x00, 32  // Accel, X [g]
// #define IMU_TPDO_0x1A00_ENTRY10  IMU_ACC_Y,      0x00, 32  // Accel, Y [g]
// #define IMU_TPDO_0x1A00_ENTRY11  IMU_ACC_Z,      0x00, 32  // Accel, Z [g]
// #define IMU_TPDO_0x1A00_ENTRY12  IMU_TIME_STAMP, 0x00, 32  // TimeStamp [cnt]

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t ecImu_rpdo_entries[] = {
    {IMU_RPDO_0x1600_ENTRY0},
};
inline ec_pdo_entry_info_t ecImu_tpdo_entries[] = {
    {IMU_TPDO_0x1A00_ENTRY0},
    {IMU_TPDO_0x1A00_ENTRY1},
    {IMU_TPDO_0x1A00_ENTRY2},
    {IMU_TPDO_0x1A00_ENTRY3},
    {IMU_TPDO_0x1A00_ENTRY4},
    {IMU_TPDO_0x1A00_ENTRY5},
    {IMU_TPDO_0x1A00_ENTRY6},
    {IMU_TPDO_0x1A00_ENTRY7},
    {IMU_TPDO_0x1A00_ENTRY8},
    {IMU_TPDO_0x1A00_ENTRY9},
    {IMU_TPDO_0x1A00_ENTRY10},
    {IMU_TPDO_0x1A00_ENTRY11},
};

inline ec_pdo_info_t ecImu_rpdos[] = {
    {IMU_RPDO_0x1600_1, ecImu_rpdo_entries},
}; // RPDO1 Mapping

inline ec_pdo_info_t ecImu_tpdos[] = {
    {IMU_TPDO_0x1A00_12, ecImu_tpdo_entries},
}; // TPDO1 Mapping

inline ec_sync_info_t ecImu_syncs[] = {
    // index, dir, n_pdos, *pdos, watchdog_mode
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecImu_rpdos, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 1, ecImu_tpdos, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

//* Public(Exported) Functions -----------------------------------------------*/

class EcImu final : public EcSlaveBase
{
public:
    struct PdoOfs
    {
        int ctrlWord, statWord, timeStamp;
        int eulerX, eulerY, eulerZ;
        int gyroX, gyroY, gyroZ;
        int accX, accY, accZ;
    };

public:
    EcImu(uint32_t productCode = IMU_PRODUCT_CODE) : EcSlaveBase(IMU_VENDOR_ID, productCode) {}
    ~EcImu() {}

    int8_t RegisterPdo();
    void SlaveOff()
    {
        ctrlWord = CTRL_DISABLE_VOLT;
    }

public:
    PdoOfs ofs{};
};

inline int8_t EcImu::RegisterPdo()
{
    if (RegPdoEntry(IMU_CWORD, 0x00, &ofs.ctrlWord))
    {
        return (-1);
    }
    if (RegPdoEntry(IMU_SWORD, 0x00, &ofs.statWord))
    {
        return (-1);
    }
    if (RegPdoEntry(IMU_EULER_X, 0x00, &ofs.eulerX))
    {
        return (-1);
    }
    if (RegPdoEntry(IMU_EULER_Y, 0x00, &ofs.eulerY))
    {
        return (-1);
    }
    if (RegPdoEntry(IMU_EULER_Z, 0x00, &ofs.eulerZ))
    {
        return (-1);
    }
    if (RegPdoEntry(IMU_GYRO_X, 0x00, &ofs.gyroX))
    {
        return (-1);
    }
    if (RegPdoEntry(IMU_GYRO_Y, 0x00, &ofs.gyroY))
    {
        return (-1);
    }
    if (RegPdoEntry(IMU_GYRO_Z, 0x00, &ofs.gyroZ))
    {
        return (-1);
    }
    if (RegPdoEntry(IMU_ACC_X, 0x00, &ofs.accX))
    {
        return (-1);
    }
    if (RegPdoEntry(IMU_ACC_Y, 0x00, &ofs.accY))
    {
        return (-1);
    }
    if (RegPdoEntry(IMU_ACC_Z, 0x00, &ofs.accZ))
    {
        return (-1);
    }
    if (RegPdoEntry(IMU_TIME_STAMP, 0x00, &ofs.timeStamp))
    {
        return (-1);
    }

    return (0);
}

#endif // DTCORE_ETHERCAT_ECIMU_H_
