//
// Created by Арсений Юрченко on 09.12.2026.
//

#include "../GENBOS/include/GenbosExtern.hh"
#include "../GENBOS/include/GenbosClass.hh"

namespace Cosmic
{


    class GenbosClass;

    // void GenbosClass::genbos_reactions1(int* nreac, int *ireac)
    // {
    //
    // }
    // extern"C" {
    //
    // void GenbosClass::genbos_reactions_(int* nreac, int *ireac);
    //
    // void GenbosClass::genbos_targ_(int* tg);
    //
    // void GenbosClass::genbos_beam_(int* be, float* eg, float* ew);
    //
    // void GenbosClass::genbos_start_(int *RN);
    //
    // void GenbosClass::genbos_stop_();
    //
    // void GenbosClass::genbos_event_(float* efot, int* nreac, int* np, int *id, float *px, float* py, float* pz);
    //
    // void GenbosClass::genbos_rand_(int *ix);
    // }


    void GenbosClass::genbos_reactions(int *nreac, int *ireac) { genbos_reactions_(nreac, ireac); }

    void GenbosClass::genbos_targ(int *tg) { genbos_targ_(tg); }

    void GenbosClass::genbos_beam(int *be, float *eg, float *ew) { genbos_beam_(be, eg, ew); }

    void GenbosClass::genbos_start(int *RN) { genbos_start_(RN); }

    void GenbosClass::genbos_stop() { genbos_stop_(); }

    void GenbosClass::genbos_event(float *efot, int *nreac, int *np, int *id, float *px, float *py, float *pz)
    {
        genbos_event_(efot, nreac, np, id, px, py, pz);
    }

    void GenbosClass::genbos_rand(int *ix) { genbos_rand_(ix); }

} // namespace Cosmic
