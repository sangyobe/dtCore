#ifndef DTCORE_ETHERCAT_ECSLAVEBASE_H_
#define DTCORE_ETHERCAT_ECSLAVEBASE_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <cstdint>
#include <stdint.h>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/

class EcMaster;

class EcSlaveBase
{
public:
    typedef struct _EcSlaveCtx
    {
        ec_master_t *master = nullptr;
        ec_domain_t *domain = nullptr;
        ec_slave_config_t *slaveConfig = nullptr;
        ec_sdo_request_t *sdoRq = nullptr;
        ec_slave_config_state_t slaveState{};
        uint32_t vid = 0;
        uint32_t pid = 0;
        uint16_t slvPos = 0;
        uint16_t dcAssignActivate = 0;
    } EcSlaveCtx, *LPEcSlaveCtx;

public:
    EcSlaveBase(uint32_t vid, uint32_t pid, uint16_t dcAssignActivate = 0)
    {
        m_ctx.vid = vid;
        m_ctx.pid = pid;
        m_ctx.dcAssignActivate = dcAssignActivate;
    }
    virtual ~EcSlaveBase() = default;

    int8_t Init(EcMaster *master, uint16_t alias, uint16_t slavePos, const ec_sync_info_t *syncs);
    int8_t ConfigDC(uint16_t assignActivate = 0, uint32_t sync0Cycle = 1000000, int32_t sync0Shift = 440000, uint32_t sync1Cycle = 0, int32_t sync1Shift = 0);
    uint16_t GetSlavePos();
    ec_slave_config_state_t *GetState();

    // SDO operation
    int ReadSdo(uint16_t index, uint8_t subindex, void *data, size_t dataSz);
    int WriteSdo(uint16_t index, uint8_t subindex, void *data, size_t dataSz);
    int WriteSdoComplete(uint16_t index, void *data, size_t dataSz);
    int RequestSdoRT();
    int ReadSdoRT(uint16_t index, uint8_t subindex, void *data, size_t dataSz);
    int WriteSdoRT(uint16_t index, uint8_t subindex, void *data, size_t dataSz);

    // CiA402 operation
    int8_t SetProfilePosMode(uint32_t vel_cps, uint32_t accl_cps2, uint32_t decl_cps2, uint32_t stopDecl_cps2);
    int8_t SetProfileVelMode(uint32_t accl_cps2, uint32_t decl_cps2, uint32_t stopDecl_cps2);
    int8_t SetProfileTorqMode(uint32_t torqSlope);
    int8_t SetCyclicPosMode(int32_t *curPos_cnt, uint8_t intpTime_ms, uint32_t maxSpeed_cps, uint32_t stopDecl_cps2);
    int8_t SetCyclicVelMode(uint8_t intpTime_ms, uint32_t maxSpeed_cps, uint32_t stopDecl_cps2);
    int8_t SetCyclicTorqMode(uint8_t intpTime_ms, uint32_t maxSpeed_cps);
    int8_t ServoOn(uint16_t statWord, uint16_t *ctrlWord);
    int8_t ServoOff(uint16_t statWord, uint16_t *ctrlWord);
    int8_t ServoOn();
    int8_t ServoOff();

protected:
    int8_t ConfigSlave(uint16_t alias, const ec_sync_info_t *syncs);
    int8_t RegPdoEntry(uint16_t index, uint8_t subindex, int *offset);
    int8_t RegPdoEntryBit(uint16_t index, uint8_t subindex, int *offset, unsigned int *bit_position);

public:
    uint16_t statWord = 0;
    uint16_t ctrlWord = 0;

private:
    EcSlaveCtx m_ctx;
};

#endif // DTCORE_ETHERCAT_ECSLAVEBASE_H_
