//* Related Headers ----------------------------------------------------------*/
#include "dtCore/src/dtEtherCAT/ecDriveParam.h"

//* C/C++ System Headers -----------------------------------------------------*/
#include <stdint.h>

//* Private Macro ------------------------------------------------------------*/
//* Private Types ------------------------------------------------------------*/

EcDriveParam::EcDriveParam()
{
    gearRatio = 1.0;
    posDir = 1;
    auxDir = 1;
    posRes_cpr = 0;
    auxRes_cpr = 0;
    auxResHalf_cpr = 0;
    torqCst_NmA = 0.0;
    rateCurr_A = 0.0;
    maxTpu = 2000;
    Nm2tpu = 0.0;
    tpu2Nm = 0.0;
    posCnt2Rad = 0.0;
    posRad2Cnt = 0.0;
    auxCnt2Rad = 0.0;
    auxRad2Cnt = 0.0;
}

EcDriveParam::~EcDriveParam()
{
}

int8_t EcDriveParam::SetMotorParam(double gearRatio_, double torqCst_NmA_, double rateCurr_A_,
                                   int16_t posDir_, int32_t posRes_cpr_, int16_t auxDir_,
                                   int32_t auxRes_cpr_)
{
    if (gearRatio_ == 0)
    {
        return (-1);
    }
    if (posRes_cpr_ == 0)
    {
        return (-1);
    }
    if (torqCst_NmA_ == 0)
    {
        return (-1);
    }
    if (rateCurr_A_ == 0)
    {
        return (-1);
    }

    gearRatio = gearRatio_;
    torqCst_NmA = torqCst_NmA_;
    rateCurr_A = rateCurr_A_;
    posDir = posDir_;
    auxDir = auxDir_;
    posRes_cpr = posRes_cpr_;
    auxRes_cpr = auxRes_cpr_;
    auxResHalf_cpr = auxRes_cpr >> 1;
    Nm2tpu = 1000.0 / (torqCst_NmA * gearRatio * rateCurr_A);
    tpu2Nm = (torqCst_NmA * gearRatio * rateCurr_A) / 1000.0;
    posCnt2Rad = k_2PI / posRes_cpr;
    posRad2Cnt = posRes_cpr / k_2PI;

    if (auxRes_cpr != 0)
    {
        auxCnt2Rad = k_2PI / auxRes_cpr;
        auxRad2Cnt = auxRes_cpr / k_2PI;
    }
    else
    {
        auxCnt2Rad = 0;
        auxRad2Cnt = 0;
    }

    return 0;
}

int8_t EcDriveParam::SetMaxTPU(int16_t maxTpu_)
{
    // a non-positive limit (or INT16_MIN, whose negation overflows int16_t) is invalid
    if (maxTpu_ <= 0)
    {
        return (-1);
    }

    maxTpu = maxTpu_;

    return 0;
}

int16_t EcDriveParam::TorqNm2Tpu(double Nm)
{
    // clamp in double BEFORE converting: casting an out-of-range double to int16_t is
    // undefined behaviour and wraps to the opposite sign in practice.
    double tpu = Nm * Nm2tpu;

    if (tpu != tpu) // NaN -> no torque
    {
        return 0;
    }
    if (tpu > maxTpu)
    {
        return maxTpu;
    }
    if (tpu < -static_cast<double>(maxTpu))
    {
        return static_cast<int16_t>(-maxTpu);
    }

    return static_cast<int16_t>(tpu);
}

double EcDriveParam::TorqTpu2Nm(int16_t tpu)
{
    return (tpu * tpu2Nm);
}
