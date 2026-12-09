//
// Created by Арсений Юрченко on 19.10.2022.
//



#ifndef CosmicGenbosExtern_h
#define CosmicGenbosExtern_h 1

#include "../GENBOS/include/GenbosClass.hh"


namespace Cosmic
{

    // class GenbosClass;

    // void GenbosClass::genbos_reactions(int* nreac, int *ireac);


    // void genbos_reactions_(int* nreac, int *ireac);
    //
    // void genbos_targ_(int* tg);
    //
    // void genbos_beam_(int* be, float* eg, float* ew);
    //
    // void genbos_start_(int *RN);
    //
    // void genbos_stop_();
    //
    // void genbos_event_(float* efot, int* nreac, int* np, int *id, float *px, float* py, float* pz);
    //
    // void genbos_rand_(int *ix);

    extern "C" {


    void genbos_reactions_(int *nreac, int *ireac);
    //	nreac -- number of considered reactions
    //	ireac[nreac] -- list of considered reactions

    void genbos_targ_(int *tg);
    //	tg -- target nucleus:  0-neutron 1-proton 2-deuteron

    void genbos_beam_(int *be, float *eg, float *ew);
    //	be -- photon beam spectrum: 0-gaussian, 2-bremsstrahlung, 3-uniform
    //	eg -- Egamma mean
    //	ew -- Egamma width/2
    //  -->  egmin = eg - ew  ;   egmax = eg + ew


    void genbos_start_(int *RN);

    void genbos_stop_();

    void genbos_event_(float *efot, int *nreac, int *np, int *id, float *px, float *py, float *pz);
    //	efot - photon energy, GeV
    //	nreac - reaction index
    //	np - number of generated particles
    //	id[np] - list of particle's indexes
    //	px[np],py[np],pz[np] - lists of momentum components

    void genbos_rand_(int *ix);
    //	ix -- random seed
    }

    // extern"C" {
    //
    // class GenbosClass;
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


} // namespace Cosmic

#endif // CosmicGenbosExtern_h
