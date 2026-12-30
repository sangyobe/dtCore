/*!
\file       ecBMRLedCtrl.hpp
\brief      EtherCAT Slave for control LED of the BMR using igh EtherCAT master (header-only)
\author     myungjin.kim, myungjin.kim@hyundai.com
\date       2026. 10. 20
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECBMRLEDCTRL_H_
#define DTCORE_ETHERCAT_ECBMRLEDCTRL_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* Public(Exported) Macro ---------------------------------------------------*/
#define BMR_LED_CTRL_VENDOR_ID 0xE0000002
#define BMR_LED_CTRL_PRODUCT_CODE 0x10000006

#define BMR_LED_CTRL_RGB 0x6000
#define BMR_LED_CTRL_BRIGHTNESS 0x6001
#define BMR_LED_CTRL_EVENT 0x6002

#define BMR_LED_CTRL_RPDO_0x1600_64 0x1600, 3
#define BMR_LED_CTRL_RPDO_0x1600_ENTRY0 BMR_LED_CTRL_RGB, 0x00, 32       // R, G, B, unused
#define BMR_LED_CTRL_RPDO_0x1600_ENTRY1 BMR_LED_CTRL_BRIGHTNESS, 0x00, 8 // Brightness
#define BMR_LED_CTRL_RPDO_0x1600_ENTRY2 BMR_LED_CTRL_EVENT, 0x00, 8      // Event

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t ecBMRLedCtrl_rpdo_entries[] = {
    {BMR_LED_CTRL_RPDO_0x1600_ENTRY0},
    {BMR_LED_CTRL_RPDO_0x1600_ENTRY1},
    {BMR_LED_CTRL_RPDO_0x1600_ENTRY2},
};

inline ec_pdo_info_t ecBMRLedCtrl_rpdos[] = {
    {BMR_LED_CTRL_RPDO_0x1600_64, ecBMRLedCtrl_rpdo_entries},
}; // RPDO1 Mapping

inline ec_sync_info_t ecBMRLedCtrl_syncs[] = {
    // index, dir, n_pdos, *pdos, watchdog_mode
    {0, EC_DIR_OUTPUT, 0, nullptr, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, nullptr, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecBMRLedCtrl_rpdos, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 0, nullptr, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

//* Public(Exported) Functions -----------------------------------------------*/

class EcBMRLedCtrl final : public EcSlaveBase
{
public:
    struct PdoOfs
    {
        int rgbControl;
        int brightness;
        int event;
    };

    typedef struct
    {
        uint8_t rgbControl[4]; // 0: r, 1: g, 2: b, 3: unused
        uint8_t brightness;
        uint8_t event;
    } LEDCONTROL, *LPLEDCONTROL;

public:
    EcBMRLedCtrl(uint32_t productCode = BMR_LED_CTRL_PRODUCT_CODE) : EcSlaveBase(BMR_LED_CTRL_VENDOR_ID, productCode)
    {
    }
    ~EcBMRLedCtrl() {}

    int8_t RegisterPdo();

public:
    PdoOfs ofs{};
    LEDCONTROL data{};
};

inline int8_t EcBMRLedCtrl::RegisterPdo()
{
    if (RegPdoEntry(BMR_LED_CTRL_RGB, 0, &ofs.rgbControl) == (-1))
    {
        return (-1);
    }

    if (RegPdoEntry(BMR_LED_CTRL_BRIGHTNESS, 0, &ofs.brightness) == (-1))
    {
        return (-1);
    }

    if (RegPdoEntry(BMR_LED_CTRL_EVENT, 0, &ofs.event) == (-1))
    {
        return (-1);
    }

    return 0;
}

#endif // DTCORE_ETHERCAT_ECBMRLEDCTRL_H_
