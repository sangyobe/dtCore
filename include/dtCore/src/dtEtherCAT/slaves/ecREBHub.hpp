/*!
\file       ecREBHub.hpp
\brief      EtherCAT REB_Hub (pure EtherCAT hub, no PDOs) Slave Class using igh EtherCAT master (header-only)
\author     Dong-hyun Lee, phenom8305@gamil.com
\date       2025. 07. 30
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECREBHUB_H_
#define DTCORE_ETHERCAT_ECREBHUB_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* Public(Exported) Macro ---------------------------------------------------*/
#define REB_HUB_VENDOR_ID 0xe0000002
#define REB_HUB_PRODUCT_CODE_PORT_A 0x10000001
#define REB_HUB_PRODUCT_CODE_PORT_B 0x10000002
#define REB_HUB_PRODUCT_CODE_PORT_C 0x10000003
#define REB_HUB_PRODUCT_CODE_PORT_D 0x10000004

//* Public(Exported) Types ---------------------------------------------------*/
enum class EcREBPort : uint32_t
{
    PORT_A = REB_HUB_PRODUCT_CODE_PORT_A,
    PORT_B = REB_HUB_PRODUCT_CODE_PORT_B,
    PORT_C = REB_HUB_PRODUCT_CODE_PORT_C,
    PORT_D = REB_HUB_PRODUCT_CODE_PORT_D
};

//* Public(Exported) Functions -----------------------------------------------*/

// Pure EtherCAT hub: no process data, no RegisterPdo()/ReadSdo -- only slave
// match/config and state query are supported (matches the original ponytal
// EcREBHub, which never calls ecrt_slave_config_pdos at all).
class EcREBHub final : public EcSlaveBase
{
public:
    EcREBHub(EcREBPort ver = EcREBPort::PORT_A) : EcSlaveBase(REB_HUB_VENDOR_ID, static_cast<uint32_t>(ver)) {}
    ~EcREBHub() {}
};

#endif // DTCORE_ETHERCAT_ECREBHUB_H_
