/*!
\file       ecHandBoard.hpp
\brief      EtherCAT HandBoard Slave Class using igh EtherCAT master (header-only)
\author     myungjin.kim, myungjin.kim@hyundai.com
\date       2026. 01. 27
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECHANDBOARD_H_
#define DTCORE_ETHERCAT_ECHANDBOARD_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>
#include <cstring>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"
#include "dtCore/src/dtEtherCAT/slaves/ecEasyCat.hpp"
#include <dtCore/dtLog>

//* Public(Exported) Macro ---------------------------------------------------*/
#define HANDBOARD_VENDOR_ID 0x0000079A
#define HANDBOARD_PRODUCT_CODE 0xDEFEDE64

//* Public(Exported) Types ---------------------------------------------------*/
namespace ec_hand_board
{
typedef enum
{
    TYPE_TELESCOPIC = 1,
    TYPE_LATCH_LEVER = 2,
    TYPE_TOOL_CHANGER = 3,
    TYPE_LED_LIGHT = 4,
    TYPE_RGB_LED = 5,
    TYPE_CAMERA = 6,
    TYPE_SENSOR = 7,
} SENSOR_TYPE,
    *LPSENSOR_TYPE;

typedef enum
{
    DYNAMIXEL_POSITION = 1,
    DYNAMIXEL_CURRENT = 2,
    DYNAMIXEL_VELOCITY = 3,
    DYNAMIXEL_TEMPERATURE = 4,
    DYNAMIXEL_ERROR = 5,
    MODULE_MODE = 6,
    MODULE_SETTING = 7,
    MODULE_VALUE = 8,
    SENSOR_SENSOR0 = 9,
    SENSOR_SENSOR1 = 10,
    SENSOR_SENSOR2 = 11,
    SENSOR_SENSOR3 = 12,
    SENSOR_BOARD = 13,
    SENSOR_HW = 14,
    SENSOR_SW = 15,
    SENSOR_PATCH = 16,
} SENSOR_FIELD,
    *LPSENSOR_FIELD;

typedef enum
{
    HOMING = 1,
    CW = 2,
    CCW = 3,
    POSITION = 4,
    SETTING = 5,
} TOOL_MODE,
    *LPTOOL_MODE;

typedef enum
{
    VELOCITY = 1,
    CURRENT_LIMIT = 2,
    TEMPERATURE_LIMIT = 3,
    REBOOTING = 4,
} TOOL_SETTING,
    *LPTOOL_SETTING;

#pragma pack(push, 1)
typedef struct
{
    uint8_t mode;
    uint8_t setting;
    uint8_t value;
    uint8_t reserved[7];
} ControlHandItem, *LPControlHandItem;

typedef struct
{
    union
    {
        struct
        {
            ControlHandItem telescopic;
            ControlHandItem latch_lever;
            ControlHandItem tool_changer;
            ControlHandItem led_light;
            ControlHandItem rgb_led;
            ControlHandItem camera;
            uint8_t reserved[4];
        };

        uint8_t control[64];
    };
} ControlHandBoard, *LPControlHandBoard;

typedef struct
{
    uint8_t actual_position;
    uint8_t reserved_0;
    uint8_t actual_current;
    uint8_t reserved_1;
    uint8_t actual_velocity;
    uint8_t temperature;
    uint8_t error_code;
    uint8_t reserved_2[3];
} StatusDynamixel, *LPStatusDynamixel;

typedef struct
{
    uint8_t mode_status;
    uint8_t setting_status;
    uint8_t actual_value;
    uint8_t reserved[7];
} StatusHandLed, *LPStatusHandLed;

typedef struct
{
    uint8_t sensor_0;
    uint8_t sensor_1;
    uint8_t sensor_2;
    uint8_t sensor_3;
    uint8_t reserved;
    uint8_t board;
    uint8_t hw;
    uint8_t sw;
    uint8_t patch;
} StatusSensor, *LPStatusSensor;

typedef struct
{
    union
    {
        struct
        {
            StatusDynamixel telescopic;
            StatusDynamixel latch_lever;
            StatusDynamixel tool_changer;
            StatusHandLed led_light;
            StatusHandLed rgb_led;
            StatusSensor sensor;
            uint8_t all_status_check;
            uint8_t reserved[4];
        };

        uint8_t status[64];
    };
} StatusHandBoard, *LPStatusHandBoard;
#pragma pack(pop)

template <typename SensorType>
struct FieldExtractor
{
    static uint8_t get(SensorType & /*pToolData*/, SENSOR_FIELD /*field*/)
    {
        static_assert(sizeof(SensorType) == 0, "Unsupported SensorType");
        return 0;
    }
};

// StatusDynamixel 특수화
template <>
struct FieldExtractor<StatusDynamixel>
{
    static uint8_t get(StatusDynamixel &p, SENSOR_FIELD field)
    {
        switch (field)
        {
        case SENSOR_FIELD::DYNAMIXEL_POSITION:
            return p.actual_position;
        case SENSOR_FIELD::DYNAMIXEL_CURRENT:
            return p.actual_current;
        case SENSOR_FIELD::DYNAMIXEL_VELOCITY:
            return p.actual_velocity;
        case SENSOR_FIELD::DYNAMIXEL_TEMPERATURE:
            return p.temperature;
        case SENSOR_FIELD::DYNAMIXEL_ERROR:
            return p.error_code;
        default:
            return 0;
        }
    }
};

// StatusHandLed 특수화
template <>
struct FieldExtractor<StatusHandLed>
{
    static uint8_t get(StatusHandLed &p, SENSOR_FIELD field)
    {
        switch (field)
        {
        case SENSOR_FIELD::MODULE_MODE:
            return p.mode_status;
        case SENSOR_FIELD::MODULE_SETTING:
            return p.setting_status;
        case SENSOR_FIELD::MODULE_VALUE:
            return p.actual_value;
        default:
            return 0;
        }
    }
};

// StatusSensor 특수화
template <>
struct FieldExtractor<StatusSensor>
{
    static uint8_t get(StatusSensor &p, SENSOR_FIELD field)
    {
        switch (field)
        {
        case SENSOR_FIELD::SENSOR_SENSOR0:
            return p.sensor_0;
        case SENSOR_FIELD::SENSOR_SENSOR1:
            return p.sensor_1;
        case SENSOR_FIELD::SENSOR_SENSOR2:
            return p.sensor_2;
        case SENSOR_FIELD::SENSOR_SENSOR3:
            return p.sensor_3;
        case SENSOR_FIELD::SENSOR_BOARD:
            return p.board;
        case SENSOR_FIELD::SENSOR_HW:
            return p.hw;
        case SENSOR_FIELD::SENSOR_SW:
            return p.sw;
        case SENSOR_FIELD::SENSOR_PATCH:
            return p.patch;
        default:
            return 0;
        }
    }
};
}; // namespace ec_hand_board

using namespace ec_hand_board;

class EcHandBoard final : public EcSlaveBase
{
public:
    EcHandBoard(uint32_t productCode = HANDBOARD_PRODUCT_CODE) : EcSlaveBase(HANDBOARD_VENDOR_ID, productCode)
    {
        // initialize pdo entries
        for (int iIndex = 0; iIndex < 64; iIndex++)
        {
            ecEasyCat_rpdo_entries[iIndex] = {EASYCAT_BYTE_RX_BASE, (uint8_t)(iIndex + 1), 8};
            ecEasyCat_tpdo_entries[iIndex] = {EASYCAT_BYTE_TX_BASE, (uint8_t)(iIndex + 1), 8};
        }
    }
    ~EcHandBoard() {}

    int8_t RegisterPdo();

    void set_status(uint8_t *pStatus)
    {
        std::memcpy(m_handboard_status.status, pStatus, 64);
    }

    uint8_t *get_status()
    {
        return (m_handboard_status.status);
    }

    uint8_t *get_control()
    {
        return (m_handboard_control.control);
    }

    // The setters return false and change nothing if the tool type has no control item
    // (e.g. TYPE_SENSOR) or is invalid, or if value is not in 0..100.
    bool set_tool_mode(SENSOR_TYPE type, TOOL_MODE mode, bool clear_reserved = false);
    bool set_tool_setting(SENSOR_TYPE type, TOOL_SETTING setting, bool clear_reserved = false);
    bool set_tool_value(SENSOR_TYPE type, uint8_t value, bool clear_reserved = false);
    // all-or-nothing: mode, setting and value are validated first, then applied together
    bool set_tool_all(SENSOR_TYPE type, TOOL_MODE mode, TOOL_SETTING setting, uint8_t value, bool clear_reserved = true);
    uint8_t get_tool_status(SENSOR_TYPE type, SENSOR_FIELD field);

    uint8_t *get_control_raw(SENSOR_TYPE type)
    {
        switch (type)
        {
        case TYPE_TELESCOPIC:
            return (uint8_t *)&(m_handboard_control.telescopic);

        case TYPE_LATCH_LEVER:
            return (uint8_t *)&(m_handboard_control.latch_lever);

        case TYPE_TOOL_CHANGER:
            return (uint8_t *)&(m_handboard_control.tool_changer);

        case TYPE_LED_LIGHT:
            return (uint8_t *)&(m_handboard_control.led_light);

        case TYPE_RGB_LED:
            return (uint8_t *)&(m_handboard_control.rgb_led);

        case TYPE_CAMERA:
            return (uint8_t *)&(m_handboard_control.camera);

        default:
            // TYPE_SENSOR (read-only sensor, no control item) or an invalid value.
            // Never fall back to another tool: that would silently command the wrong actuator.
            return nullptr;
        }
    }

    // returns nullptr if the type has no status item (TYPE_CAMERA) or is invalid
    uint8_t *get_status_raw(SENSOR_TYPE type)
    {
        switch (type)
        {
        case TYPE_TELESCOPIC:
            return (uint8_t *)&(m_handboard_status.telescopic);

        case TYPE_LATCH_LEVER:
            return (uint8_t *)&(m_handboard_status.latch_lever);

        case TYPE_TOOL_CHANGER:
            return (uint8_t *)&(m_handboard_status.tool_changer);

        case TYPE_LED_LIGHT:
            return (uint8_t *)&(m_handboard_status.led_light);

        case TYPE_RGB_LED:
            return (uint8_t *)&(m_handboard_status.rgb_led);

        case TYPE_SENSOR:
            return (uint8_t *)&(m_handboard_status.sensor);

        default:
            return nullptr;
        }
    }

private:
    inline ControlHandItem *get_target(SENSOR_TYPE type)
    {
        switch (type)
        {
        case TYPE_TELESCOPIC:
            return &(m_handboard_control.telescopic);

        case TYPE_LATCH_LEVER:
            return &(m_handboard_control.latch_lever);

        case TYPE_TOOL_CHANGER:
            return &(m_handboard_control.tool_changer);

        case TYPE_LED_LIGHT:
            return &(m_handboard_control.led_light);

        case TYPE_RGB_LED:
            return &(m_handboard_control.rgb_led);

        case TYPE_CAMERA:
            return &(m_handboard_control.camera);

        default:
            // TYPE_SENSOR has no control item; any other value is invalid
            return nullptr;
        }
    }

    // returns false (and changes nothing) if the type has no control item or the value is out of range
    template <typename FieldType, typename ValueType>
    bool set_tool_item(SENSOR_TYPE type, FieldType ControlHandItem::*field, ValueType value, bool clear_reserved = false)
    {
        auto item = get_target(type);
        if (item == nullptr)
        {
            LOG(err) << "set_tool: invalid tool type error!!! [" << static_cast<int>(type) << "]";
            return false;
        }

        // check validate
        if (field == &ControlHandItem::value)
        {
            if (value > 100)
            {
                // value is too big
                LOG(err) << "set_tool: value out of range (0-100) error!!! [" << static_cast<int>(value) << "]";
                return false;
            }
        }

        // call setter
        item->*field = value;

        if (clear_reserved)
        {
            std::memset(item->reserved, 0, sizeof(item->reserved));
        }
        return true;
    }

    template <typename SensorType>
    uint8_t get_status_field(SensorType &pToolData, SENSOR_FIELD field)
    {
        return FieldExtractor<SensorType>::get(pToolData, field);
    }

public:
    int ofsRx[64]{};
    int ofsTx[64]{};

private:
    ControlHandBoard m_handboard_control{};
    StatusHandBoard m_handboard_status{};
};

inline int8_t EcHandBoard::RegisterPdo()
{
    for (int iIndex = 0; iIndex < 64; iIndex++)
    {
        if (RegPdoEntry(EASYCAT_BYTE_RX_BASE, iIndex + 1, &ofsRx[iIndex]) == (-1))
        {
            return -1;
        }
        if (RegPdoEntry(EASYCAT_BYTE_TX_BASE, iIndex + 1, &ofsTx[iIndex]) == (-1))
        {
            return -1;
        }
    }
    return 0;
}

inline bool EcHandBoard::set_tool_mode(SENSOR_TYPE type, TOOL_MODE mode, bool clear_reserved)
{
    return set_tool_item(type, &ControlHandItem::mode, mode, clear_reserved);
}

inline bool EcHandBoard::set_tool_setting(SENSOR_TYPE type, TOOL_SETTING setting, bool clear_reserved)
{
    return set_tool_item(type, &ControlHandItem::setting, setting, clear_reserved);
}

inline bool EcHandBoard::set_tool_value(SENSOR_TYPE type, uint8_t value, bool clear_reserved)
{
    return set_tool_item(type, &ControlHandItem::value, value, clear_reserved);
}

inline bool EcHandBoard::set_tool_all(SENSOR_TYPE type, TOOL_MODE mode, TOOL_SETTING setting, uint8_t value, bool clear_reserved)
{
    // validate everything BEFORE touching the control image, so a rejected value can never leave
    // a new mode/setting combined with the previous value.
    if (get_target(type) == nullptr)
    {
        LOG(err) << "set_tool_all: invalid tool type error!!! [" << static_cast<int>(type) << "]";
        return false;
    }
    if (value > 100)
    {
        LOG(err) << "set_tool_all: value out of range (0-100) error!!! [" << static_cast<int>(value) << "]";
        return false;
    }

    // cannot fail after the checks above
    (void)set_tool_item(type, &ControlHandItem::mode, mode, false);
    (void)set_tool_item(type, &ControlHandItem::setting, setting, false);
    return set_tool_item(type, &ControlHandItem::value, value, clear_reserved);
}

inline uint8_t EcHandBoard::get_tool_status(SENSOR_TYPE type, SENSOR_FIELD field)
{
    uint8_t status = 0;

    switch (type)
    {
    case TYPE_TELESCOPIC:
        status = get_status_field(m_handboard_status.telescopic, field);
        break;

    case TYPE_LATCH_LEVER:
        status = get_status_field(m_handboard_status.latch_lever, field);
        break;

    case TYPE_TOOL_CHANGER:
        status = get_status_field(m_handboard_status.tool_changer, field);
        break;

    case TYPE_LED_LIGHT:
        status = get_status_field(m_handboard_status.led_light, field);
        break;

    case TYPE_RGB_LED:
        status = get_status_field(m_handboard_status.rgb_led, field);
        break;

    case TYPE_SENSOR:
        status = get_status_field(m_handboard_status.sensor, field);
        break;

    default:
        LOG(err) << "get_tool_status: invalid type error!!!";
        break;
    }

    return (status);
}

#endif // DTCORE_ETHERCAT_ECHANDBOARD_H_
