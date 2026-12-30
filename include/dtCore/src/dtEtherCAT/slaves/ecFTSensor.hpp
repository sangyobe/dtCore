/*!
\file       ecFTSensor.hpp
\brief      EtherCAT FTSensor Slave Class using igh EtherCAT master (header-only)
\author     myungjin.kim, myungjin.kim@hyundai.com
\date       2026. 01. 27
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECFTSENSOR_H_
#define DTCORE_ETHERCAT_ECFTSENSOR_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>
#include <sstream>
#include <string>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* System-Specific Headers --------------------------------------------------*/
#include "dtCore/dtLog"

//* Public(Exported) Macro ---------------------------------------------------*/
#define FTSENSOR_VENDOR_ID 0x00000732
#define FTSENSOR_PRODUCT_CODE 0x26483053

#define FTSENSOR_CCODE 0x7010        // Control Code
#define FTSENSOR_FORCE_TORQUE 0x6000 // Force Torque index
#define FTSENSOR_FORCE_X 0x1         //  F_X [N]
#define FTSENSOR_FORCE_Y 0x2         //  F_Y [N]
#define FTSENSOR_FORCE_Z 0x3         //  F_Z [N]
#define FTSENSOR_TORQUE_X 0x4        //  T_X [Nm]
#define FTSENSOR_TORQUE_Y 0x5        //  T_Y [Nm]
#define FTSENSOR_TORQUE_Z 0x6        //  T_Z [Nm]
#define FTSENSOR_STATUS 0x6010       // Status Code
#define FTSENSOR_SAMPLE_CNT 0x6020   // Sample Counter

#define FTSENSOR_RPDO_0x1601_1 0x1601, 2
#define FTSENSOR_RPDO_0x1601_ENTRY0 FTSENSOR_CCODE, 0x01, 32 // Control Code 1
#define FTSENSOR_RPDO_0x1601_ENTRY1 FTSENSOR_CCODE, 0x02, 32 // Control Code 2

#define FTSENSOR_TPDO_0x1A00_8 0x1A00, 8
#define FTSENSOR_TPDO_0x1A00_ENTRY0 FTSENSOR_FORCE_TORQUE, 0x01, 32 // Fx
#define FTSENSOR_TPDO_0x1A00_ENTRY1 FTSENSOR_FORCE_TORQUE, 0x02, 32 // Fy
#define FTSENSOR_TPDO_0x1A00_ENTRY2 FTSENSOR_FORCE_TORQUE, 0x03, 32 // Fz
#define FTSENSOR_TPDO_0x1A00_ENTRY3 FTSENSOR_FORCE_TORQUE, 0x04, 32 // Tx
#define FTSENSOR_TPDO_0x1A00_ENTRY4 FTSENSOR_FORCE_TORQUE, 0x05, 32 // Ty
#define FTSENSOR_TPDO_0x1A00_ENTRY5 FTSENSOR_FORCE_TORQUE, 0x06, 32 // Tz
#define FTSENSOR_TPDO_0x1A00_ENTRY6 FTSENSOR_STATUS, 0x00, 32       // Status Code
#define FTSENSOR_TPDO_0x1A00_ENTRY7 FTSENSOR_SAMPLE_CNT, 0x00, 32   // Sample Counter

//* Public(Exported) Types ---------------------------------------------------*/

//* Public(Exported) Variables -----------------------------------------------*/
inline ec_pdo_entry_info_t ecFTSensor_rpdo_entries[] = {
    {FTSENSOR_RPDO_0x1601_ENTRY0},
    {FTSENSOR_RPDO_0x1601_ENTRY1},
};

inline ec_pdo_entry_info_t ecFTSensor_tpdo_entries[] = {
    {FTSENSOR_TPDO_0x1A00_ENTRY0},
    {FTSENSOR_TPDO_0x1A00_ENTRY1},
    {FTSENSOR_TPDO_0x1A00_ENTRY2},
    {FTSENSOR_TPDO_0x1A00_ENTRY3},
    {FTSENSOR_TPDO_0x1A00_ENTRY4},
    {FTSENSOR_TPDO_0x1A00_ENTRY5},
    {FTSENSOR_TPDO_0x1A00_ENTRY6},
    {FTSENSOR_TPDO_0x1A00_ENTRY7},
};

inline ec_pdo_info_t ecFTSensor_rpdos[] = {
    {FTSENSOR_RPDO_0x1601_1, ecFTSensor_rpdo_entries},
}; // RPDO1 Mapping

inline ec_pdo_info_t ecFTSensor_tpdos[] = {
    {FTSENSOR_TPDO_0x1A00_8, ecFTSensor_tpdo_entries},
}; // TPDO1 Mapping

inline ec_sync_info_t ecFTSensor_syncs[] = {
    // index, dir, n_pdos, *pdos, watchdog_mode
    {0, EC_DIR_OUTPUT, 0, NULL, EC_WD_DISABLE},
    {1, EC_DIR_INPUT, 0, NULL, EC_WD_DISABLE},
    {2, EC_DIR_OUTPUT, 1, ecFTSensor_rpdos, EC_WD_ENABLE},
    {3, EC_DIR_INPUT, 1, ecFTSensor_tpdos, EC_WD_DISABLE},
    {0xff, EC_DIR_INVALID, 0, nullptr, EC_WD_DEFAULT},
};

//* Public(Exported) Functions -----------------------------------------------*/

class EcFTSensor final : public EcSlaveBase
{
public:
    typedef struct
    {
        union
        {
            struct
            {
                uint32_t set_bias : 1;
                uint32_t reserved_1 : 1;
                uint32_t clear_bias : 1;
                uint32_t reserved_2 : 1;
                uint32_t select_low_pass_filter : 4;
                uint32_t activate_calibration : 4;
                uint32_t select_sample_rate : 4;
                uint32_t reserved_3 : 16;
            };

            uint32_t control;
        };
    } FTSensorControl, *LPFTSensorControl;

    typedef struct
    {
        union
        {
            struct
            {
                uint32_t temperature_error : 1;
                uint32_t voltage_error : 1;
                uint32_t broken_gage : 1;
                uint32_t busy_bit : 1;
                uint32_t reserved_1 : 1;
                uint32_t hw_error : 1;
                uint32_t reserved_2 : 20;
                uint32_t gage_out_of_range_warning : 1;
                uint32_t gage_out_of_range : 1;
                uint32_t simulated_error : 1;
                uint32_t calibration_checksum_error : 1;
                uint32_t sensing_range_exceeded : 1;
                uint32_t error_bit : 1;
            };

            uint32_t status;
        };
    } FTSensorStatus, *LPFTSensorStatus;

    struct PdoOfs
    {
        int ctrlCode1, ctrlCode2;
        int fx, fy, fz, tx, ty, tz;
        int statCode, sampleCnt;
    };

public:
    EcFTSensor(uint32_t productCode = FTSENSOR_PRODUCT_CODE) : EcSlaveBase(FTSENSOR_VENDOR_ID, productCode) {}
    ~EcFTSensor() {}

    int8_t RegisterPdo();
    void set_bias(uint32_t setting)
    {
        if (setting <= 1)
        {
            m_ftsensor_control.set_bias = setting;
        }
    }

    void clear_bias(uint32_t setting)
    {
        if (setting <= 1)
        {
            m_ftsensor_control.clear_bias = setting;
        }
    }

    void select_lowpass_filter(uint32_t filter_num);
    void select_sample_rate(uint32_t sample_rate);
    uint32_t get_busy_bit();
    void select_range(uint32_t set);
    uint32_t get_control();
    std::string CheckStatus();
    void print_status();
    void set_status(uint32_t status);

public:
    PdoOfs ofs{};

private:
    FTSensorControl m_ftsensor_control{};
    FTSensorStatus m_ftsensor_status{};

    // last logged values: per instance (these used to be function-local statics shared by every sensor)
    uint32_t m_previous_control = 0;
    uint32_t m_previous_status = 0;
};

inline int8_t EcFTSensor::RegisterPdo()
{
    if (RegPdoEntry(FTSENSOR_CCODE, 0x01, &ofs.ctrlCode1) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(FTSENSOR_CCODE, 0x02, &ofs.ctrlCode2) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(FTSENSOR_FORCE_TORQUE, 0x01, &ofs.fx) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(FTSENSOR_FORCE_TORQUE, 0x02, &ofs.fy) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(FTSENSOR_FORCE_TORQUE, 0x03, &ofs.fz) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(FTSENSOR_FORCE_TORQUE, 0x04, &ofs.tx) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(FTSENSOR_FORCE_TORQUE, 0x05, &ofs.ty) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(FTSENSOR_FORCE_TORQUE, 0x06, &ofs.tz) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(FTSENSOR_STATUS, 0x00, &ofs.statCode) == (-1))
    {
        return (-1);
    }
    if (RegPdoEntry(FTSENSOR_SAMPLE_CNT, 0x00, &ofs.sampleCnt) == (-1))
    {
        return (-1);
    }
    return 0;
}

inline std::string EcFTSensor::CheckStatus()
{
    if (m_ftsensor_status.status == 0)
    {
        return "OK";
    }

    std::string status_code_desc;
    std::ostringstream oss;
    bool start_flag = true;

    auto append = [&](bool flag, const char *name)
    {
        if (flag)
        {
            if (!start_flag)
            {
                oss << " | ";
            }
            oss << name;
            start_flag = false;
        }
    };

    append(m_ftsensor_status.temperature_error, "TEMP_ERR");
    append(m_ftsensor_status.voltage_error, "VOLTAGE_ERR");
    append(m_ftsensor_status.broken_gage, "BROKEN_GAGE");
    append(m_ftsensor_status.busy_bit, "BUSY_BIT");
    append(m_ftsensor_status.hw_error, "HW_ERR");
    append(m_ftsensor_status.gage_out_of_range, "GAGE_ERR");
    append(m_ftsensor_status.simulated_error, "SIM_ERR");
    append(m_ftsensor_status.error_bit, "ERR_BIT");
    append(m_ftsensor_status.gage_out_of_range_warning, "GAGE_WARN");
    append(m_ftsensor_status.calibration_checksum_error, "CALIB_ERR");
    append(m_ftsensor_status.sensing_range_exceeded, "RANGE_ERR");

    return (oss.str());
}

inline void EcFTSensor::print_status()
{
    LOG(info).printf("FT Sensor Status Changed [%u]", m_ftsensor_status.status);
    if (m_ftsensor_status.error_bit)
    {
        if (m_ftsensor_status.temperature_error)
        {
            LOG(err) << "  Temperature ERROR";
        }
        else if (m_ftsensor_status.voltage_error)
        {
            LOG(err) << "  Supply Voltage ERROR";
        }
        else if (m_ftsensor_status.busy_bit)
        {
            LOG(err) << "  Busy bit ERROR";
        }
        else if (m_ftsensor_status.hw_error)
        {
            LOG(err) << "  HW or Stack ERROR";
        }
        else if (m_ftsensor_status.gage_out_of_range_warning)
        {
            LOG(err) << "  Exceed Strain Gage Warnging Range";
        }
        else if (m_ftsensor_status.gage_out_of_range)
        {
            LOG(err) << "  Exceed out of Strain Gage Operating Range";
        }
        else if (m_ftsensor_status.sensing_range_exceeded)
        {
            LOG(err) << "  Exceed Calibrated Range";
        }
    }
    else
    {
        LOG(info) << "  No Error";
    }
}

inline void EcFTSensor::select_lowpass_filter(uint32_t filter_num)
{
    if (filter_num < 9)
    {
        m_ftsensor_control.select_low_pass_filter = filter_num;
        LOG(info).printf("[FTSensor] Select Low Pass Filter [%d]", filter_num);
    }
    else
    {
        LOG(err).printf("[FTSensor] Wrong Low Pass Filter [%d]", filter_num);
    }
}

inline void EcFTSensor::select_sample_rate(uint32_t sample_rate)
{
    if (sample_rate < 5)
    {
        m_ftsensor_control.select_sample_rate = sample_rate;
        LOG(info).printf("[FTSensor] Select Sample Rate [%d]", sample_rate);
    }
    else
    {
        LOG(err).printf("[FTSensor] Wrong Sample Rate [%d]", sample_rate);
    }
}

inline void EcFTSensor::select_range(uint32_t set)
{
    if (set < 2)
    {
        m_ftsensor_control.activate_calibration = set;
        LOG(info).printf("[FTSensor] Select Calibration Range [%d]", set);
    }
    else
    {
        LOG(err).printf("[FTSensor] Wrong Calibration Range [%d]", set);
    }
}

inline uint32_t EcFTSensor::get_control()
{
    if (m_previous_control != m_ftsensor_control.control)
    {
        LOG(info).printf("Change FT Sensor Control: [0x%x(%d)]->[0x%x(%d)]",
                         m_previous_control, m_previous_control, m_ftsensor_control.control, m_ftsensor_control.control);
        m_previous_control = m_ftsensor_control.control;
    }
    return (m_ftsensor_control.control);
}

inline uint32_t EcFTSensor::get_busy_bit()
{
    return m_ftsensor_status.busy_bit;
}

inline void EcFTSensor::set_status(uint32_t status)
{
    m_ftsensor_status.status = status;
    if (m_previous_status != m_ftsensor_status.status)
    {
        m_previous_status = m_ftsensor_status.status;
        print_status();
    }
}

#endif // DTCORE_ETHERCAT_ECFTSENSOR_H_
