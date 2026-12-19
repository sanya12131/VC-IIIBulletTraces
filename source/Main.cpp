#include "plugin.h"
#include "BulletTrails.h"
#include "CPools.h"
#include "CVehicle.h"

using namespace plugin;

plugin::CdeclEvent<plugin::AddressList<0x726AD0, plugin::H_CALL>, plugin::PRIORITY_AFTER, plugin::ArgPickNone, void()> movingThingsEvent;

static void(__cdecl* Original_AddTrace)(CVector* start, CVector* end, float radius, unsigned int time, unsigned char transparency) = nullptr;

bool IsPolmavOrPredatorShot(const CVector* start) {
    if (!start) return false;

    for (CVehicle* veh : CPools::ms_pVehiclePool) {
        if (!veh) continue;

        if (veh->m_nModelIndex == 430 || veh->m_nModelIndex == 497) {
            if (DistanceBetweenPoints(veh->GetPosition(), *start) < 10.0f) {
                return true;
            }
        }
    }
    return false;
}

void __cdecl Hooked_AddTrace(CVector* start, CVector* end, float radius, unsigned int time, unsigned char transparency) {
    if (IsPolmavOrPredatorShot(start)) {
        if (Original_AddTrace) {
            Original_AddTrace(start, end, radius, time, transparency);
        }
        return;
    }

    CBulletTraces::AddTrace(start, end, radius, time, transparency);
}

class VCBulletTraces {
public:
    VCBulletTraces() {
        plugin::Events::initGameEvent += []() {
            CBulletTraces::Init();
        };
        movingThingsEvent += []() {
            CBulletTraces::Render();
        };
        plugin::Events::gameProcessEvent += []() {
            CBulletTraces::Update();
        };
        plugin::Events::shutdownRwEvent += []() {
            CBulletTraces::Shutdown();
        };

        patch::RedirectJump(0x726AF0, CBulletTraces::AddTrace2);
        Original_AddTrace = injector::MakeJMP(0x723750, Hooked_AddTrace).get();
    }
} _VCBulletTraces;

