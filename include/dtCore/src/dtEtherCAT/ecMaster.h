/*!
\file       ecMaster.hpp
\brief      igh EtherCAT master wrapper class
\author     Dong-hyun Lee, phenom8305@gamil.com
\date       2021. 02. 05
\version    1.0.0
*/

#ifndef DTCORE_ETHERCAT_ECMASTER_H_
#define DTCORE_ETHERCAT_ECMASTER_H_

//* C/C++ System Headers -----------------------------------------------------*/
#include <stdint.h>
#include <stdio.h>
#include <string.h>

//* Other Lib Headers --------------------------------------------------------*/
#include <ecrt.h>

//* Project Headers ----------------------------------------------------------*/
//* System-Specific Headers --------------------------------------------------*/

// 예: ns 단위로 제한 (환경에 맞게 조정)
#define I_LIMIT_NS (200000) // 적분항 제한: ±200us
#define ADJ_LIMIT_NS (2000) // 보정량 제한: ±2000ns (±2us)

class EcMaster
{
public:
    EcMaster() {}
    ~EcMaster() {}

    int8_t Init(int ecmIdx);
    int8_t SetSlavePdoMapping(uint16_t alias, uint16_t slavePos, uint32_t vid, uint32_t pid, const ec_sync_info_t syncs[]);
    int8_t Start();
    void Stop();

    // Resolves a PDO offset (as registered via RegDomainPdoEntry) to its process-data
    // address. Trivial enough to be inlined by the compiler into a single pointer add, so
    // callers can resolve on demand in the cyclic loop instead of caching pdoAddr* pointers.
    inline uint8_t *Addr(int offset) { return pPdoList + offset; }

    // Typed cyclic process-data accessors. Thin inline wrappers around EC_READ_*/EC_WRITE_*
    // (ecrt.h) applied to Addr(offset) -- same zero-cost inlining as Addr() itself, just
    // shorter at call sites (e.g. ecMaster[0].ReadU32(ofs.x) instead of
    // EC_READ_U32(ecMaster[0].Addr(ofs.x))).
    inline uint8_t ReadU8(int offset) { return EC_READ_U8(Addr(offset)); }
    inline int8_t ReadS8(int offset) { return EC_READ_S8(Addr(offset)); }
    inline uint16_t ReadU16(int offset) { return EC_READ_U16(Addr(offset)); }
    inline int16_t ReadS16(int offset) { return EC_READ_S16(Addr(offset)); }
    inline uint32_t ReadU32(int offset) { return EC_READ_U32(Addr(offset)); }
    inline int32_t ReadS32(int offset) { return EC_READ_S32(Addr(offset)); }
    inline uint64_t ReadU64(int offset) { return EC_READ_U64(Addr(offset)); }
    inline int64_t ReadS64(int offset) { return EC_READ_S64(Addr(offset)); }
    inline float ReadReal(int offset) { return EC_READ_REAL(Addr(offset)); }

    inline void WriteU8(int offset, uint8_t val) { EC_WRITE_U8(Addr(offset), val); }
    inline void WriteS8(int offset, int8_t val) { EC_WRITE_S8(Addr(offset), val); }
    inline void WriteU16(int offset, uint16_t val) { EC_WRITE_U16(Addr(offset), val); }
    inline void WriteS16(int offset, int16_t val) { EC_WRITE_S16(Addr(offset), val); }
    inline void WriteU32(int offset, uint32_t val) { EC_WRITE_U32(Addr(offset), val); }
    inline void WriteS32(int offset, int32_t val) { EC_WRITE_S32(Addr(offset), val); }
    inline void WriteU64(int offset, uint64_t val) { EC_WRITE_U64(Addr(offset), val); }
    inline void WriteS64(int offset, int64_t val) { EC_WRITE_S64(Addr(offset), val); }
    inline void WriteReal(int offset, float val) { EC_WRITE_REAL(Addr(offset), val); }

    // Bit-level accessors (single byte at offset, bit position 0-7).
    inline uint8_t ReadBit(int offset, unsigned int pos) { return EC_READ_BIT(Addr(offset), pos); }
    inline void WriteBit(int offset, unsigned int pos, bool val) { EC_WRITE_BIT(Addr(offset), pos, val); }

    const ec_domain_state_t *RxFrame();
    void TxFrame();

    const ec_master_state_t *ReadMasterState();
    const ec_domain_state_t *ReadDomainState();

    int ReadSdo(uint16_t slavePos, uint16_t index, uint8_t subindex, void *data, size_t dataSz);
    int WriteSdo(uint16_t slavePos, uint16_t index, uint8_t subindex, void *data, size_t dataSz);
    int WriteSdo(uint16_t slavePos, uint16_t index, void *data, size_t dataSz);
    int64_t SyncDistributedClocks(uint64_t systemNowNs);
    void UpdateMasterClock(uint64_t CurTime);

    ec_master_t *AddrMaster() { return m_master; }
    ec_domain_t *AddrDomain() { return m_domain; }
    const ec_master_state_t *AddrMasterState() { return &m_masterState; }
    const ec_domain_state_t *AddrDomainState() { return &m_domainState; }
    ec_master_state_t GetMasterState() { return m_masterState; }
    ec_domain_state_t GetDomainState() { return m_domainState; }
    uint32_t IsLinkUp() { return m_masterState.link_up; }
    uint32_t SlaveNum() { return m_masterState.slaves_responding; }

private:
    static inline int64_t clamp_i64(int64_t v, int64_t lo, int64_t hi)
    {
        return (v < lo) ? lo : (v > hi) ? hi
                                        : v;
    }

    inline int64_t unwrap_u32_to_i64(uint32_t now32)
    {
        if (!refInit)
        {
            refInit = 1;
            lastRef32 = now32;
            ref64 = (int64_t)(uint64_t)now32;
            return ref64;
        }

        // 32-bit 차이를 signed로 해석하면 wrap을 자동으로 ±범위로 해석 가능
        int32_t diff = (int32_t)(now32 - lastRef32);
        ref64 += (int64_t)diff;
        lastRef32 = now32;
        return ref64;
    }

private:
    ec_master_t *m_master = nullptr;
    ec_domain_t *m_domain = nullptr;
    uint8_t *pPdoList = NULL; // Pointer to the domain's process data memory
    int64_t ref64 = 0;
    int64_t integral = 0; // PI integrator of SyncDistributedClocks() (per master, not shared between masters)
    int64_t timeError = 0;
    int64_t systemToDcOffset = 0;
    ec_master_state_t m_masterState{};
    ec_domain_state_t m_domainState{};

    // Enable DC
    uint32_t cycleNs = 1000000; /* 1 ms */
    int shiftTime = 440000;     // 기본값, 1ms 기준 절반정도를 임의로 설정
    uint32_t lastRef32 = 0;
    int refInit = 0;
    float pGain = 0.01;
    float iGain = 0.001;
    int offsetInitialized = 0;
    int m_debugCount = 0;
};

#endif // DTCORE_ETHERCAT_ECMASTER_H_
