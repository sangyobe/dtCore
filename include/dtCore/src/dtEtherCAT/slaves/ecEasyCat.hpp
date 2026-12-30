/*!
\file       ecEasyCat.hpp
\brief      EtherCAT EasyCat Slave Class using igh EtherCAT master (header-only)
\author     myungjin.kim, myungjin.kim@hyundai.com
\date       2026. 01. 27
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECEASYCAT_H_
#define DTCORE_ETHERCAT_ECEASYCAT_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* Public(Exported) Macro ---------------------------------------------------*/
#define EASYCAT_VENDOR_ID 0x0000079A
#define EASYCAT_PRODUCT_CODE 0xDEFEDE64

#define EASYCAT_BYTE_RX_BASE 0x0005 // RX[64]
#define EASYCAT_BYTE_TX_BASE 0x0006 // TX[64]

#define EASYCAT_RPDO_0x1600_64 0x1600, 64
#define EASYCAT_RPDO_0x1600_ENTRY0 EASYCAT_BYTE_RX_BASE, 0x01, 8 // ByteRX[0]

#define EASYCAT_TPDO_0x1A00_64 0x1A00, 64
#define EASYCAT_TPDO_0x1A00_ENTRY0 EASYCAT_BYTE_TX_BASE, 0x01, 8 // ByteTX[0]

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t ecEasyCat_rpdo_entries[64] = {};
inline ec_pdo_entry_info_t ecEasyCat_tpdo_entries[64] = {};

inline ec_pdo_info_t ecEasyCat_rpdos[] = {
    {EASYCAT_RPDO_0x1600_64, ecEasyCat_rpdo_entries},
}; // RPDO1 Mapping

inline ec_pdo_info_t ecEasyCat_tpdos[] = {
    {EASYCAT_TPDO_0x1A00_64, ecEasyCat_tpdo_entries},
}; // TPDO1 Mapping

inline ec_sync_info_t ecEasyCat_syncs[] = {
    // index, dir, n_pdos, *pdos, watchdog_mode
    {0, EC_DIR_OUTPUT, 1, ecEasyCat_rpdos, EC_WD_ENABLE},
    {1, EC_DIR_INPUT, 1, ecEasyCat_tpdos, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

//* Public(Exported) Functions -----------------------------------------------*/

class EcEasyCat final : public EcSlaveBase
{
public:
    EcEasyCat(uint32_t productCode = EASYCAT_PRODUCT_CODE) : EcSlaveBase(EASYCAT_VENDOR_ID, productCode)
    {
        // initialize pdo entries
        for (int iIndex = 0; iIndex < 64; iIndex++)
        {
            ecEasyCat_rpdo_entries[iIndex] = {EASYCAT_BYTE_RX_BASE, (uint8_t)(iIndex + 1), 8};
            ecEasyCat_tpdo_entries[iIndex] = {EASYCAT_BYTE_TX_BASE, (uint8_t)(iIndex + 1), 8};
            rx_data[iIndex] = 0;
        }
    }
    ~EcEasyCat() {}

    int8_t RegisterPdo();

    int ofsRx[64]{};
    int ofsTx[64]{};

public:
    uint8_t rx_data[64];
};

inline int8_t EcEasyCat::RegisterPdo()
{
    for (int iIndex = 0; iIndex < 64; iIndex++)
    {
        if (RegPdoEntry(EASYCAT_BYTE_RX_BASE, iIndex + 1, &ofsRx[iIndex]) == (-1))
        {
            return (-1);
        }

        if (RegPdoEntry(EASYCAT_BYTE_TX_BASE, iIndex + 1, &ofsTx[iIndex]) == (-1))
        {
            return (-1);
        }
    }
    return 0;
}

#endif // DTCORE_ETHERCAT_ECEASYCAT_H_
