#ifndef DTCORE_ETHERCAT_ECDRIVEPARAM_H_
#define DTCORE_ETHERCAT_ECDRIVEPARAM_H_

#include <stdint.h>

class EcDriveParam
{
public:
    EcDriveParam();
    ~EcDriveParam();

public:
    int8_t SetMotorParam(double gearRatio,
                         double torqCst_NmA, double rateCurr_A,
                         int16_t posDir, int32_t posRes_cpr,
                         int16_t auxDir, int32_t auxRes_cpr);
    int8_t SetMaxTPU(int16_t maxTpu);
    int16_t TorqNm2Tpu(double Nm);
    double TorqTpu2Nm(int16_t tpu);

    double PosCnt2Rad(int32_t cnt) { return cnt * posCnt2Rad; } // cnt * 2PI / posRes_cpr
    double AuxCnt2Rad(int32_t cnt) { return cnt * auxCnt2Rad; } // cnt * 2PI / auxRes_cpr
    double VelCps2Rps(int32_t cps) { return cps * posCnt2Rad; } // cps * 2PI / posRes_cpr

    // The conversions below saturate to the int32_t range and map NaN to 0,
    // so an out-of-range or invalid command never becomes undefined behaviour.
    int32_t PosRad2Cnt(double rad) { return SaturateToI32(rad * posRad2Cnt); } // rad * posRes_cpr / 2PI
    int32_t AuxRad2Cnt(double rad) { return SaturateToI32(rad * auxRad2Cnt); } // rad * auxRes_cpr / 2PI
    int32_t VelRps2Cps(double rps) { return SaturateToI32(rps * posRad2Cnt); } // rps * posRes_cpr / 2PI

    double GetGear() { return gearRatio; }
    int16_t GetPosDir() { return posDir; }
    int16_t GetAuxDir() { return auxDir; }
    int32_t GetPosRes() { return posRes_cpr; }
    int32_t GetAuxRes() { return auxRes_cpr; }
    int32_t GetAuxResHalf() { return auxResHalf_cpr; }
    double GetRateCurr() { return rateCurr_A; }
    double GetRateTorq() { return torqCst_NmA * rateCurr_A; }

private:
    static int32_t SaturateToI32(double v)
    {
        if (v != v) // NaN
        {
            return 0;
        }
        if (v >= 2147483647.0)
        {
            return INT32_MAX;
        }
        if (v <= -2147483648.0)
        {
            return INT32_MIN;
        }
        return static_cast<int32_t>(v);
    }

    double gearRatio;
    int16_t posDir;
    int16_t auxDir;
    int32_t posRes_cpr;
    int32_t auxRes_cpr;
    int32_t auxResHalf_cpr;
    double torqCst_NmA;
    double rateCurr_A;
    int16_t maxTpu;
    double Nm2tpu;
    double tpu2Nm;
    double posCnt2Rad;
    double posRad2Cnt;
    double auxCnt2Rad;
    double auxRad2Cnt;

    const double k_2PI = 6.28318530717958647692528676656;
};

#endif // DTCORE_ETHERCAT_ECDRIVEPARAM_H_
