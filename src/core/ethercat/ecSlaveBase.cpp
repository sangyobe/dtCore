//* Related Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstddef>
#include <stdio.h>
#include <string.h>

//* Other Lib Headers --------------------------------------------------------*/
//* Project Headers ----------------------------------------------------------*/
#include "dtCore/dtLog"
#include "dtCore/src/dtEtherCAT/CiA402Object.h"
#include "dtCore/src/dtEtherCAT/ecMaster.h"
#include "dtCore/src/dtEtherCAT/ecSlaveBase.h"
#include "ecrt.h"

//* Public(Exported) Functions Definition ------------------------------------*/

int8_t EcSlaveBase::Init(EcMaster *master, uint16_t alias,
                         uint16_t slavePos, const ec_sync_info_t *syncs)
{
    m_ctx.master = master->AddrMaster();
    m_ctx.domain = master->AddrDomain();
    m_ctx.slvPos = slavePos;

    return ConfigSlave(alias, syncs);
}

int8_t EcSlaveBase::ConfigDC(uint16_t assignActivate, uint32_t sync0Cycle, int32_t sync0Shift, uint32_t sync1Cycle, int32_t sync1Shift)
{
    if (m_ctx.slaveConfig == NULL)
    {
        LOG(err).printf("Slave(vid: 0x%08X, pid: 0x%08X): Init() must be called before this function call!!!", m_ctx.vid, m_ctx.pid);
        return (-1);
    }

    if (assignActivate != 0)
    {
        m_ctx.dcAssignActivate = assignActivate;
    }

    int rtn = ecrt_slave_config_dc(m_ctx.slaveConfig, m_ctx.dcAssignActivate, sync0Cycle, sync0Shift, sync1Cycle, sync1Shift);
    if (rtn < 0)
    {
        LOG(err).printf("Slave %d: Enable DC ... error: ecrt_slave_config_dc(ret=%d)\n", m_ctx.slvPos, rtn);
        return (-1);
    }
    LOG(info).printf("Slave %d: Enable DC ... ok (sync0 cycle: %d ms, sync0 shift: %d us)", m_ctx.slvPos, sync0Cycle / 1000000, sync0Shift / 1000);

    return 0;
}

uint16_t EcSlaveBase::GetSlavePos()
{
    return (m_ctx.slvPos);
}

ec_slave_config_state_t *EcSlaveBase::GetState()
{
    ecrt_slave_config_state(m_ctx.slaveConfig, &m_ctx.slaveState);
    return (&m_ctx.slaveState);
}

int EcSlaveBase::ReadSdo(uint16_t index, uint8_t subindex, void *data, size_t dataSz)
{
    size_t resultSz;
    uint32_t abortCode;
    int rtn = ecrt_master_sdo_upload(m_ctx.master, m_ctx.slvPos, index, subindex, (uint8_t *)data, dataSz, &resultSz, &abortCode);
    if (rtn)
    {
        LOG(err).printf("error sdo read(0x%X,0x%X): %s(%d), abortCode(0x%X)\n", index, subindex, (const char *)strerror(-rtn), rtn, abortCode);
    }

    return rtn;
}

int EcSlaveBase::WriteSdo(uint16_t index, uint8_t subindex, void *data, size_t dataSz)
{
    uint32_t abortCode;
    int rtn = ecrt_master_sdo_download(m_ctx.master, m_ctx.slvPos, index, subindex, (uint8_t *)data, dataSz, &abortCode);
    if (rtn)
    {
        LOG(err).printf("error sdo write(0x%X,0x%X): %s(%d), abortCode(0x%X)\n", index, subindex, (const char *)strerror(-rtn), rtn, abortCode);
    }

    return rtn;
}

int EcSlaveBase::WriteSdoComplete(uint16_t index, void *data, size_t dataSz)
{
    uint32_t abortCode;
    int rtn = ecrt_master_sdo_download_complete(m_ctx.master, m_ctx.slvPos, index, (uint8_t *)data, dataSz, &abortCode);
    if (rtn)
    {
        LOG(err).printf("error sdo write(0x%X): %s(%d), abortCode(0x%X)\n", index, (const char *)strerror(-rtn), rtn, abortCode);
    }

    return rtn;
}

int EcSlaveBase::RequestSdoRT()
{
    LOG(info).printf("Slave %d: Create SDO Request ... ", m_ctx.slvPos);
    // index will be changeable. but, size is not changeable. so, maximum size must be inputted you will use
    m_ctx.sdoRq = ecrt_slave_config_create_sdo_request(m_ctx.slaveConfig, 0, 0, sizeof(uint64_t));
    if (m_ctx.sdoRq == NULL)
    {
        LOG(err).printf("error: ecrt_slave_config_create_sdo_request(...)");
        return (-1);
    }
    LOG(info).printf("ok\n");
    return 0;
}

int EcSlaveBase::ReadSdoRT(uint16_t index, uint8_t subindex, void *data, size_t dataSz)
{
    // RequestSdoRT() must have succeeded, and the caller's buffer size must fit the request
    // buffer (sizeof(uint64_t)) -- otherwise the memcpy below would read past it.
    // No logging here: this runs in the cyclic (real-time) path.
    if (m_ctx.sdoRq == NULL || data == NULL || dataSz > sizeof(uint64_t))
    {
        return (-1);
    }

    int rtn = ecrt_sdo_request_state(m_ctx.sdoRq);
    switch (rtn)
    {
    case EC_REQUEST_UNUSED:
    case EC_REQUEST_ERROR:
        ecrt_sdo_request_index(m_ctx.sdoRq, index, subindex);
        ecrt_sdo_request_read(m_ctx.sdoRq);
        break;

    case EC_REQUEST_SUCCESS:
        memcpy((uint8_t *)data, ecrt_sdo_request_data(m_ctx.sdoRq), dataSz);
        break;

    case EC_REQUEST_BUSY:
        // wait until operation is completed
        break;
    }

    return rtn;
}

int EcSlaveBase::WriteSdoRT(uint16_t index, uint8_t subindex, void *data, size_t dataSz)
{
    // see ReadSdoRT(): reject a missing request, a null buffer, or a size that would
    // overflow the request buffer (sizeof(uint64_t)) in the memcpy below.
    if (m_ctx.sdoRq == NULL || data == NULL || dataSz > sizeof(uint64_t))
    {
        return (-1);
    }

    int rtn = ecrt_sdo_request_state(m_ctx.sdoRq);
    switch (rtn)
    {
    case EC_REQUEST_UNUSED:
    case EC_REQUEST_ERROR:
        ecrt_sdo_request_index(m_ctx.sdoRq, index, subindex);
        memcpy(ecrt_sdo_request_data(m_ctx.sdoRq), data, dataSz);
        ecrt_sdo_request_write(m_ctx.sdoRq);
        break;

    case EC_REQUEST_SUCCESS:
        // operation is completed
    case EC_REQUEST_BUSY:
        // wait until operation is completed
        break;
    }

    return rtn;
}

int8_t EcSlaveBase::SetProfilePosMode(uint32_t vel_cps, uint32_t accl_cps2,
                                      uint32_t decl_cps2, uint32_t stopDecl_cps2)
{
    uint16_t ctrlWordSdo = 0;
    int8_t mode = MODE_PROFILED_POS;

    LOG(info).printf("Slave %d: Set Profile Pos Mode(velo:%d, accl:%d, decl:%d, stopDecl:%d) ... ",
                     m_ctx.slvPos, vel_cps, accl_cps2, decl_cps2, stopDecl_cps2);

    if (ReadSdo(DC_CWORD, 0, &ctrlWordSdo, sizeof(uint16_t)))
    {
        return (-1);
    }

    ctrlWordSdo = (ctrlWordSdo & 0xFF70) | CTRL_FAULT_RESET;
    if (WriteSdo(DC_CWORD, 0, &ctrlWordSdo, sizeof(uint16_t)))
    {
        return (-1);
    }

    if (WriteSdo(MO_MODE_OP, 0, &mode, sizeof(int8_t)))
    {
        return (-1);
    }

    if (ReadSdo(MO_MODE_OP_DISP, 0, &mode, sizeof(int8_t)))
    {
        return (-1);
    }

    if (mode != MODE_PROFILED_POS)
    {
        LOG(err).printf("fail, mode change\n");
        return (-1);
    }

    if (WriteSdo(PP_PROF_VELO, 0, &vel_cps, sizeof(uint32_t)))
    {
        return (-1);
    }

    if (WriteSdo(PP_PROF_ACCL, 0, &accl_cps2, sizeof(uint32_t)))
    {
        return (-1);
    }

    if (WriteSdo(PP_PROF_DECL, 0, &decl_cps2, sizeof(uint32_t)))
    {
        return (-1);
    }

    if (WriteSdo(PP_QUICK_STOP_DECL, 0, &stopDecl_cps2, sizeof(uint32_t)))
    {
        return (-1);
    }

    LOG(info).printf("ok\n");
    return 0;
}

int8_t EcSlaveBase::SetProfileVelMode(uint32_t accl_cps2, uint32_t decl_cps2,
                                      uint32_t stopDecl_cps2)
{
    uint16_t ctrlWordSdo = 0;
    int8_t mode = MODE_PROFILED_VELO;

    LOG(info).printf("Slave %d: Set Prof Vel Mode(accl:%d, decl:%d, stopDecl:%d) ... ",
                     m_ctx.slvPos, accl_cps2, decl_cps2, stopDecl_cps2);

    if (ReadSdo(DC_CWORD, 0, &ctrlWordSdo, sizeof(uint16_t)))
    {
        return (-1);
    }

    ctrlWordSdo = (ctrlWordSdo & 0xFF70) | CTRL_FAULT_RESET;
    if (WriteSdo(DC_CWORD, 0, &ctrlWordSdo, sizeof(uint16_t)))
    {
        return (-1);
    }

    if (WriteSdo(MO_MODE_OP, 0, &mode, sizeof(int8_t)))
    {
        return (-1);
    }

    if (ReadSdo(MO_MODE_OP_DISP, 0, &mode, sizeof(int8_t)))
    {
        return (-1);
    }

    if (mode != MODE_PROFILED_VELO)
    {
        LOG(err).printf("fail, mode change\n");
        return (-1);
    }

    if (WriteSdo(PP_PROF_ACCL, 0, &accl_cps2, sizeof(uint32_t)))
    {
        return (-1);
    }

    if (WriteSdo(PP_PROF_DECL, 0, &decl_cps2, sizeof(uint32_t)))
    {
        return (-1);
    }

    if (WriteSdo(PP_QUICK_STOP_DECL, 0, &stopDecl_cps2, sizeof(uint32_t)))
    {
        return (-1);
    }

    LOG(info).printf("ok\n");
    return 0;
}

int8_t EcSlaveBase::SetProfileTorqMode(uint32_t torqSlope)
{
    uint16_t ctrlWordSdo = 0;
    int8_t mode = MODE_TORQ_PROFILED;

    LOG(info).printf("Slave %d: Set Prof Torq Mode(torq slope:%d) ... ", m_ctx.slvPos, torqSlope);

    if (ReadSdo(DC_CWORD, 0, &ctrlWordSdo, sizeof(uint16_t)))
    {
        return (-1);
    }

    ctrlWordSdo = (ctrlWordSdo & 0xFF70) | CTRL_FAULT_RESET;
    if (WriteSdo(DC_CWORD, 0, &ctrlWordSdo, sizeof(uint16_t)))
    {
        return (-1);
    }

    if (WriteSdo(MO_MODE_OP, 0, &mode, sizeof(int8_t)))
    {
        return (-1);
    }

    if (ReadSdo(MO_MODE_OP_DISP, 0, &mode, sizeof(int8_t)))
    {
        return (-1);
    }

    if (mode != MODE_TORQ_PROFILED)
    {
        LOG(err).printf("fail, mode change\n");
        return (-1);
    }

    if (torqSlope != 10000000)
    {
        if (WriteSdo(PT_TORQ_SLOPE, 0, &torqSlope, sizeof(uint32_t)))
        {
            return (-1);
        }
    }

    LOG(info).printf("ok\n");
    return 0;
}

int8_t EcSlaveBase::SetCyclicPosMode(int32_t *curPos_cnt,
                                     uint8_t intpTime_ms, uint32_t maxSpeed_cps,
                                     uint32_t stopDecl_cps2)
{
    uint16_t ctrlWordSdo = 0;
    int8_t mode = MODE_CYCLIC_SYNC_POS;
    int32_t pos_cnt;

    LOG(info).printf("Slave %d: Set Cyclic Sync Pos Mode(intpTime[1]:%d, maxSpeed[-1]:%d, stopDecl[1E6]:%d) ... ",
                     m_ctx.slvPos, intpTime_ms, maxSpeed_cps, stopDecl_cps2);

    if (ReadSdo(DC_CWORD, 0, &ctrlWordSdo, sizeof(uint16_t)))
    {
        return (-1);
    }

    ctrlWordSdo = (ctrlWordSdo & 0xFF70) | CTRL_FAULT_RESET;
    if (WriteSdo(DC_CWORD, 0, &ctrlWordSdo, sizeof(uint16_t)))
    {
        return (-1);
    }

    if (WriteSdo(MO_MODE_OP, 0, &mode, sizeof(int8_t)))
    {
        return (-1);
    }

    if (ReadSdo(MO_MODE_OP_DISP, 0, &mode, sizeof(int8_t)))
    {
        return (-1);
    }

    if (mode != MODE_CYCLIC_SYNC_POS)
    {
        LOG(err).printf("fail, mode change\n");
        return (-1);
    }

    if (WriteSdo(PP_QUICK_STOP_DECL, 0, &stopDecl_cps2, sizeof(uint32_t)))
    {
        return (-1);
    }

    if (intpTime_ms != 1)
    {
        if (WriteSdo(IP_TIME_PERIOD, IP_TIME_PERIOD_UNIT, &intpTime_ms, sizeof(uint8_t)))
        {
            return (-1);
        }
    }

    if (maxSpeed_cps != (uint32_t)-1)
    {
        if (WriteSdo(PP_MAX_MOTOR_SPEED, 0, &maxSpeed_cps, sizeof(uint32_t)))
        {
            return (-1);
        }
    }

    if (ReadSdo(PC_POS_ACT, 0x00, &pos_cnt, sizeof(int32_t)))
    {
        return (-1);
    }

    if (WriteSdo(PP_TGT_POS, 0x00, &pos_cnt, sizeof(int32_t)))
    {
        return (-1);
    }

    *curPos_cnt = pos_cnt;

    LOG(info).printf("ok\n");
    return 0;
}

int8_t EcSlaveBase::SetCyclicVelMode(uint8_t intpTime_ms, uint32_t maxSpeed_cps,
                                     uint32_t stopDecl_cps2)
{
    uint16_t ctrlWordSdo = 0;
    int8_t mode = MODE_CYCLIC_SYNC_VELO;

    LOG(info).printf("Slave %d: Set Cyclic Sync Velo Mode(intpTime[1]:%d, maxSpeed[-1]:%d, stopDecl[1E6]:%d) ... ",
                     m_ctx.slvPos, intpTime_ms, maxSpeed_cps, stopDecl_cps2);

    if (ReadSdo(DC_CWORD, 0, &ctrlWordSdo, sizeof(uint16_t)))
    {
        return (-1);
    }

    ctrlWordSdo = (ctrlWordSdo & 0xFF70) | CTRL_FAULT_RESET;
    if (WriteSdo(DC_CWORD, 0, &ctrlWordSdo, sizeof(uint16_t)))
    {
        return (-1);
    }

    if (WriteSdo(MO_MODE_OP, 0, &mode, sizeof(int8_t)))
    {
        return (-1);
    }

    if (ReadSdo(MO_MODE_OP_DISP, 0, &mode, sizeof(int8_t)))
    {
        return (-1);
    }

    if (mode != MODE_CYCLIC_SYNC_VELO)
    {
        LOG(err).printf("fail, mode change\n");
        return (-1);
    }

    if (WriteSdo(PP_QUICK_STOP_DECL, 0, &stopDecl_cps2, sizeof(uint32_t)))
    {
        return (-1);
    }

    if (intpTime_ms != 1)
    {
        if (WriteSdo(IP_TIME_PERIOD, IP_TIME_PERIOD_UNIT, &intpTime_ms, sizeof(uint8_t)))
        {
            return (-1);
        }
    }

    if (maxSpeed_cps != (uint32_t)-1)
    {
        if (WriteSdo(PP_MAX_MOTOR_SPEED, 0, &maxSpeed_cps, sizeof(uint32_t)))
        {
            return (-1);
        }
    }

    LOG(info).printf("ok\n");
    return 0;
}

int8_t EcSlaveBase::SetCyclicTorqMode(uint8_t intpTime_ms, uint32_t maxSpeed_cps)
{
    uint16_t ctrlWordSdo = 0;
    int8_t mode = MODE_CYCLIC_SYNC_TORQ;

    LOG(info).printf("Slave %d: Set Cyclic Sync Torq Mode(intpTime_ms[1]:%d, max speed[-1]:%d) ... ",
                     m_ctx.slvPos, intpTime_ms, maxSpeed_cps);

    if (ReadSdo(DC_CWORD, 0, &ctrlWordSdo, sizeof(uint16_t)))
    {
        return (-1);
    }

    ctrlWordSdo = (ctrlWordSdo & 0xFF70) | CTRL_FAULT_RESET;
    if (WriteSdo(DC_CWORD, 0, &ctrlWordSdo, sizeof(uint16_t)))
    {
        return (-1);
    }

    if (WriteSdo(MO_MODE_OP, 0, &mode, sizeof(int8_t)))
    {
        return (-1);
    }

    if (ReadSdo(MO_MODE_OP_DISP, 0, &mode, sizeof(int8_t)))
    {
        return (-1);
    }

    if (mode != MODE_CYCLIC_SYNC_TORQ)
    {
        LOG(err).printf("fail, mode change\n");
        return (-1);
    }

    if (intpTime_ms != 1)
    {
        if (WriteSdo(IP_TIME_PERIOD, IP_TIME_PERIOD_UNIT, &intpTime_ms, sizeof(uint8_t)))
        {
            return (-1);
        }
    }

    if (maxSpeed_cps != (uint32_t)-1)
    {
        if (WriteSdo(PP_MAX_MOTOR_SPEED, 0, &maxSpeed_cps, sizeof(uint32_t)))
        {
            return (-1);
        }
    }

    LOG(info).printf("ok\n");
    return 0;
}

int8_t EcSlaveBase::ServoOn(uint16_t statWord, uint16_t *ctrlWord)
{
    *ctrlWord = *ctrlWord & 0xFF70;

    switch (statWord & 0x006F)
    {
    case STAT_SW_DISABLED1:
        *ctrlWord |= CTRL_SHUTDOWN;
        return 1;

    case STAT_SW_DISABLED2:
        *ctrlWord |= CTRL_SHUTDOWN;
        return 1;

    case STAT_READY_SW_ON:
        *ctrlWord |= CTRL_ENABLE_OP;
        return 2;

    case STAT_SW_ON:
        *ctrlWord |= CTRL_ENABLE_OP;
        return 3;

    case STAT_OP_ENABLED:
        *ctrlWord |= CTRL_ENABLE_OP;
        return 0;

    case STAT_QSTOP_ACTIVE:
        *ctrlWord |= CTRL_DISABLE_VOLT;
        return (-1);

    case STAT_FAULT_REACT1:
        *ctrlWord |= CTRL_DISABLE_VOLT;
        return (-1);

    case STAT_FAULT_REACT2:
        *ctrlWord |= CTRL_DISABLE_VOLT;
        return (-1);

    case STAT_FAULT1:
        *ctrlWord |= CTRL_FAULT_RESET;
        return (-2);

    case STAT_FAULT2:
        *ctrlWord |= CTRL_FAULT_RESET;
        return (-2);

    default:
        *ctrlWord |= CTRL_DISABLE_VOLT;
        if (statWord & 0x08)
        {
            *ctrlWord |= CTRL_FAULT_RESET;
            return (-1);
        }
        return (-3);
    }
}

int8_t EcSlaveBase::ServoOff(uint16_t statWord, uint16_t *ctrlWord)
{
    switch (statWord & 0x006F)
    {
    case STAT_OP_ENABLED:
        *ctrlWord = CTRL_SHUTDOWN;
        return (-1);

    case STAT_READY_SW_ON:
    default:
        *ctrlWord = CTRL_DISABLE_VOLT;
        return (0);
    }
}

int8_t EcSlaveBase::ServoOn()
{
    return (ServoOn(statWord, &ctrlWord));
}

int8_t EcSlaveBase::ServoOff()
{
    return (ServoOff(statWord, &ctrlWord));
}

int8_t EcSlaveBase::ConfigSlave(uint16_t alias, const ec_sync_info_t *syncs)
{
    ec_slave_info_t slaveInfo;

    LOG(info).printf("Slave %d: Slave match check ... ", m_ctx.slvPos);
    if (ecrt_master_get_slave(m_ctx.master, m_ctx.slvPos, &slaveInfo))
    {
        LOG(err).printf("error: ecrt_master_get_slave(...)\n");
        return (-1);
    }

    if (slaveInfo.vendor_id != m_ctx.vid || slaveInfo.product_code != m_ctx.pid)
    {
        LOG(err).printf("error: slave do not match\n");
        return (-1);
    }

    LOG(info).printf("ok\n");

    LOG(info).printf("Slave %d: Get Slave configuration ... ", m_ctx.slvPos);
    m_ctx.slaveConfig = ecrt_master_slave_config(m_ctx.master, alias, m_ctx.slvPos, m_ctx.vid, m_ctx.pid);
    if (!m_ctx.slaveConfig)
    {
        LOG(err).printf("error: ecrt_master_slave_config(...)\n");
        return (-1);
    }
    LOG(info).printf("ok\n");

    // Some slaves (e.g. pure EtherCAT hubs, or slaves that configure PDOs in a
    // separate later step) have no PDOs to map at all -- skip ecrt_slave_config_pdos
    // in that case rather than passing a NULL syncs array to it.
    if (syncs)
    {
        LOG(info).printf("Slave %d: Configure PDOs ... ", m_ctx.slvPos);
        if (ecrt_slave_config_pdos(m_ctx.slaveConfig, EC_END, syncs))
        {
            LOG(err).printf("error: ecrt_slave_config_pdos(...)\n");
            return (-1);
        }
        LOG(info).printf("ok\n");
    }

    return 0;
}

int8_t EcSlaveBase::RegPdoEntry(uint16_t index, uint8_t subindex, int *offset)
{
    int rtn = ecrt_slave_config_reg_pdo_entry(m_ctx.slaveConfig, index, subindex, m_ctx.domain, NULL);
    if (rtn < 0)
    {
        LOG(err).printf("Slave %d: Register PDO Entry to Domain ... error: ecrt_slave_config_reg_pdo_entry(...)\n", m_ctx.slvPos);
        return (-1);
    }

    if (offset)
    {
        *offset = rtn;
    }

    return 0;
}

int8_t EcSlaveBase::RegPdoEntryBit(uint16_t index, uint8_t subindex, int *offset, unsigned int *bit_position)
{
    int rtn = ecrt_slave_config_reg_pdo_entry(m_ctx.slaveConfig, index, subindex, m_ctx.domain, bit_position);
    if (rtn < 0)
    {
        LOG(err).printf("Slave %d: Register PDO Entry to Domain ... error: ecrt_slave_config_reg_pdo_entry(...)\n", m_ctx.slvPos);
        return (-1);
    }

    if (offset)
    {
        *offset = rtn;
    }

    return 0;
}
