//* Related Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecMaster.h"

//* C/C++ System Headers -----------------------------------------------------*/
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h> // llabs

//* Other Lib Headers --------------------------------------------------------*/
#include <dtCore/dtLog>

//* Project Headers ----------------------------------------------------------*/
//* System-Specific Headers --------------------------------------------------*/

int8_t EcMaster::Init(int ecmIdx)
{
    /* 1. Requesting ethercat master */
    LOG(info).printf("Requesting EtherCAT master ... ");
    m_master = ecrt_request_master(ecmIdx);
    if (!m_master)
    {
        LOG(err).printf("error: ecrt_request_master(...)");
        return (-1);
    }
    else
    {
        LOG(info).printf("ok");
    }

    /* 2. Create PDO Domain */
    LOG(info).printf("Create process data domain ... ");
    m_domain = ecrt_master_create_domain(m_master);
    if (!m_domain)
    {
        LOG(err).printf("error: ecrt_master_create_domain(...)");
        // do not leak the master: a later ecrt_request_master() on the same index would fail with EBUSY
        ecrt_release_master(m_master);
        m_master = nullptr;
        return (-1);
    }
    else
    {
        LOG(info).printf("ok");
    }

    ReadMasterState();

    return 0;
}

int8_t EcMaster::SetSlavePdoMapping(uint16_t alias, uint16_t slavePos, uint32_t vid, uint32_t pid, const ec_sync_info_t syncs[])
{
    /* 3. Get Slave Configuration */
    ec_slave_config_t *sc;
    LOG(info).printf("Slave %d: Get slave configuration ... ", slavePos);
    sc = ecrt_master_slave_config(m_master, alias, slavePos, vid, pid);
    if (!sc)
    {
        LOG(err).printf("error: ecrt_master_slave_config(...)");
        return (-1);
    }

    LOG(info).printf("ok");

    /* 4. Configure Slave PDOs */
    if (syncs != NULL)
    {
        LOG(err).printf("Slave %d: Configure PDOs ... ", slavePos);
        if (ecrt_slave_config_pdos(sc, EC_END, syncs))
        {
            LOG(err).printf("error: ecrt_slave_config_pdos(...)");
            return (-1);
        }

        LOG(info).printf("ok");
    }

    return 0;
}

int8_t EcMaster::Start()
{
    /* 6. Activating EtherCAT Master */
    LOG(info).printf("Activating EtherCAT Master ... ");
    if (ecrt_master_activate(m_master))
    {
        LOG(err).printf("error: ecrt_master_activate(...)");
        return (-1);
    }
    LOG(info).printf("ok");

    /* 7. Get the domain data pointer */
    LOG(info).printf("Get the domain process data pointer ... ");
    pPdoList = ecrt_domain_data(m_domain);
    if (!pPdoList)
    {
        LOG(err).printf("error: ecrt_domain_data(...)");
        return (-1);
    }
    LOG(info).printf("ok");

    return 0;
}

void EcMaster::Stop()
{
    LOG(info).printf("Release the EtherCAT Master ... ");
    if (m_master != nullptr)
    {
        ecrt_release_master(m_master);
        m_master = nullptr;
    }
    LOG(info).printf("ok");
}

const ec_domain_state_t *EcMaster::RxFrame()
{
    // Fetches received frames from the hardware and processes the datagrams
    ecrt_master_receive(m_master);

    // Determines the states of the domain's datagrams.
    ecrt_domain_process(m_domain);

    // Get DomainState
    ecrt_domain_state(m_domain, &m_domainState);

    return &m_domainState;
}

void EcMaster::TxFrame()
{
    //(Re-)queues all domain datagrams in the master's datagram queue.
    ecrt_domain_queue(m_domain);

    // Sends all datagrams in the queue.
    ecrt_master_send(m_master);
}

const ec_master_state_t *EcMaster::ReadMasterState()
{
    ecrt_master_state(m_master, &m_masterState);
    return &m_masterState;
}

const ec_domain_state_t *EcMaster::ReadDomainState()
{
    ecrt_domain_state(m_domain, &m_domainState);
    return &m_domainState;
}

int EcMaster::ReadSdo(uint16_t slavePos, uint16_t index, uint8_t subindex, void *data, size_t dataSz)
{
    size_t resultSz;
    uint32_t abortCode;

    int rtn = ecrt_master_sdo_upload(m_master, slavePos, index, subindex, (uint8_t *)data, dataSz, &resultSz, &abortCode);
    if (rtn)
    {
        LOG(err).printf("sdo read error: %s(%d), abortCode(0x%X)\n", (const char *)strerror(-rtn), rtn, abortCode);
    }

    return rtn;
}

int EcMaster::WriteSdo(uint16_t slavePos, uint16_t index, uint8_t subindex, void *data, size_t dataSz)
{
    uint32_t abortCode;

    int rtn = ecrt_master_sdo_download(m_master, slavePos, index, subindex, (uint8_t *)data, dataSz, &abortCode);
    if (rtn)
    {
        LOG(err).printf("sdo write error: %s(%d), abortCode(0x%X)\n", (const char *)strerror(-rtn), rtn, abortCode);
    }

    return rtn;
}

int EcMaster::WriteSdo(uint16_t slavePos, uint16_t index, void *data, size_t dataSz)
{
    uint32_t abortCode;

    int rtn = ecrt_master_sdo_download_complete(m_master, slavePos, index, (uint8_t *)data, dataSz, &abortCode);
    if (rtn)
    {
        LOG(err).printf("sdo write error: %s(%d), abortCode(0x%X)\n", (const char *)strerror(-rtn), rtn, abortCode);
    }

    return rtn;
}

int64_t EcMaster::SyncDistributedClocks(uint64_t systemNowNs)
{
    int64_t adj = 0;

    uint32_t ref32 = 0;
    int ret;

    // 1. 마스터의 레퍼런스 클럭 시간 읽기
    ret = ecrt_master_reference_clock_time(m_master, &ref32);

    // [중요] DC 시간이 0이거나 읽기 실패하면 동기화 하지 않음
    if (ret < 0 || ref32 == 0)
    {
        adj = 0;
        ecrt_master_sync_slave_clocks(m_master);
        return adj;
    }

    // 32bit -> 64bit 언랩
    int64_t dcTimeNs = unwrap_u32_to_i64(ref32);

    // 2. 시스템 시간과 DC 시간의 현재 차이 계산
    int64_t currentDiff = (int64_t)systemNowNs - dcTimeNs;

    // 3. 초기화 로직 강화
    // (1) 처음 실행이거나
    // (2) 오차가 너무 커서(> 50ms) 제어 불가능한 경우 오프셋 재설정 (Safety Reset)
    if (!offsetInitialized)
    {
        systemToDcOffset = currentDiff;
        offsetInitialized = 1;
        integral = 0;
        timeError = 0;
        // printf("DC Sync Initialized/Reset. Offset: %ld ns, DC: %ld\n", systemToDcOffset, dcTimeNs);
        adj = 0;
        return adj;
    }

    // 4. 에러 계산 (목표: Drift를 0으로 만듦)
    timeError = (currentDiff - systemToDcOffset) + shiftTime;

    // [Safety] 에러가 너무 크면(예: 100ms 이상 튐) 강제로 오프셋 재조정
    // DC 클럭이 갑자기 튀거나 통신이 끊겼다 붙었을 때를 대비
    if (llabs(timeError) > 100000000)
    { // 100ms
        // printf("Large Sync Error detected (%ld ns). Resetting Offset.\n", timeerror);
        systemToDcOffset = currentDiff;
        timeError = 0;
        integral = 0;
        adj = 0;
        return adj;
    }

    // 5. PI 제어
    int64_t newIntegral = integral + timeError;
    newIntegral = clamp_i64(newIntegral, -I_LIMIT_NS, I_LIMIT_NS);

    // 게인 튜닝 (상황에 따라 조절 필요)
    // pgain = 0.001, igain = 0.00001 정도로 낮춰서 시작해보는 것도 좋음
    double out = (double)timeError * pGain + (double)newIntegral * iGain;

    int64_t outNs = (int64_t)out;
    int64_t outClamped = clamp_i64(outNs, -ADJ_LIMIT_NS, ADJ_LIMIT_NS);

    if (outClamped == outNs)
    {
        integral = newIntegral;
    }

    adj = outClamped;

    // 슬레이브 클럭 동기화 명령
    ecrt_master_sync_slave_clocks(m_master);

#ifdef DEBUG_DC
    m_debugCount++;
    if (m_debugCount % 1000 == 0)
    {
        timespec ts_real, ts_mono;

        // 1. 현재 시점의 Realtime과 Monotonic 시간 가져오기
        clock_gettime(CLOCK_REALTIME, &ts_real);
        clock_gettime(CLOCK_MONOTONIC, &ts_mono);

        // 2. 두 시계의 차이(Offset) 계산 (초 단위)
        time_t offset_sec = ts_real.tv_sec - ts_mono.tv_sec;

        // 3. system_now_ns를 초(sec)와 나노초(nsec)로 분리
        time_t sys_sec = systemNowNs / 1000000000ULL;
        long sys_nsec = systemNowNs % 1000000000ULL;

        // 4. Monotonic 시간을 Realtime으로 변환
        time_t real_sec = sys_sec + offset_sec;
        int ms = sys_nsec / 1000000; // 나노초 -> 밀리초

        // 5. 시/분/초 구조체로 변환 (Thread-safe한 localtime_r 사용 권장)
        tm tm_info;
        localtime_r(&real_sec, &tm_info);

        // 6. 출력 (포맷: HH:MM:SS.ms)
        printf("\n[%02d:%02d:%02d.%03d] Err: %lld, Adj: %lld, Sys: %llu, DC: %lld\n",
               tm_info.tm_hour, tm_info.tm_min, tm_info.tm_sec, ms,
               timeError, adj, systemNowNs, dcTimeNs);
    }
#endif

    return adj;
}

void EcMaster::UpdateMasterClock(uint64_t CurTime)
{
    ecrt_master_application_time(m_master, CurTime);
}
