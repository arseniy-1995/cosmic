//
// Created by Арсений Юрченко on 29.10.2022.
//

#ifndef COSMIC_GENBOSCLASS_HH
#define COSMIC_GENBOSCLASS_HH

// #include "../GENBOS/include/GenbosClass.hh"
#include <G4Event.hh>
#include <G4ParticleGun.hh>
#include "../GENBOS/include/GenbosExtern.hh"
// #include "../GENBOS/src/GenbosExtern.cc"

#include <G4LorentzVector.hh>


#include "G4SystemOfUnits.hh"
#include "globals.hh"

#include "Constants.hh"

#include <iostream>
#include <vector>

namespace
{
    G4Mutex aMutex = G4MUTEX_INITIALIZER;
}




// #define GENBOSCLASSON

namespace Cosmic {

    constexpr G4int MAX_THRED_ID = 20;


    class ClassGeneratorActionTaggSys;

    // #ifdef GENBOSCLASSON
    class GenbosClass {


    public:
        GenbosClass(G4int *RN);

        ~GenbosClass();

        void GenbosGenerator(G4Event *event, G4LorentzVector &electron_initial_4vec,
                             G4LorentzVector &electron_final_4vec);

        void SetRndmFlag(G4String val) { rndmFlag = val; }

        void SetCountFlag(G4String val) { countFlag = val; }

        void SetVertexFlag(G4String val) { vertexFlag = val; }

        G4bool GetCountFlag() { return (countFlag == "on"); };

        G4bool GetVertexFlag() { return (vertexFlag == "on"); };

        void SetCStep(G4int val) { cstep = val; }

        G4int GetCStep() { return cstep; }

        void SetGenbosBool(G4int val)
        {
            GenbosBool = val;
            //    genbos_start_(&FileNum);
            //   PrepareNames();
        }

        void SetTargetType(G4int val)
        {

            // G4AutoLock lock(&aMutex);

            target_type[threadID] = val;
            genbos_targ(&target_type[threadID]);
        }

        void SetBeamSpectrum(G4int val)
        {

            // G4AutoLock lock(&aMutex);

            beam_spectrum[threadID] = val;
            G4float EgMean = (EgMax + EgMin) / 2.;
            G4float EgWidht = (EgMax - EgMin) / 2.;
            genbos_beam(&beam_spectrum[threadID], &EgMean, &EgWidht);
        }

        G4int GetGenbosBool() { return GenbosBool; }

        void SetEgMin(G4double val_min) {

            // G4AutoLock lock(&aMutex);

            G4float EgMin = val_min / GeV;
            G4int n = beam_spectrum[threadID];

            // n = 2;
            // genbos_beam_(&n, &EgMin, &few);
            fbe[threadID] = n;
            feg[threadID] = EgMin;

#ifdef GENBOS
            // genbos_beam_(&n, &EgMin, &EgMax);

            G4float EgMean = (EgMax + EgMin) / 2.;
            G4float EgWidht = (EgMax - EgMin) / 2.;

            // genbos_start_(&FileNum);
            //  genbos_start_(&FileNum);
            // genbos_targ_(&target_type);
            genbos_start(&FileNum[threadID]);
            genbos_targ(&target_type[threadID]);
            genbos_beam(&n, &EgMean, &EgWidht);

            //  genbos_targ_(&target_type);


            //  genbos_reactions_(&fnreac, fireac);


#endif // GENBOS
        }

        void SetEgMax(G4double val_max) {

            // G4AutoLock lock(&aMutex);

            G4float EgMax = val_max / GeV;
            G4int n = beam_spectrum[threadID];

            //  n = 2;
            // genbos_beam_(&n, &feg, &EgMax);

            fbe[threadID] = n;
            few[threadID] = EgMax;
#ifdef GENBOS
            // genbos_beam_(&n, &EgMin, &EgMax);

            G4float EgMean = (EgMax + EgMin) / 2.;
            G4float EgWidht = (EgMax - EgMin) / 2.;

            genbos_start(&FileNum[threadID]);
            genbos_targ(&target_type[threadID]);
            genbos_beam(&n, &EgMean, &EgWidht);

#endif // GENBOS
        }

        void SetEgMinMax(G4double val_min, G4double val_max) {

            //   G4AutoLock lock(&aMutex);

            EgMin = val_min / GeV;
            EgMax = val_max / GeV;
            G4int n = beam_spectrum[threadID];

            // n = 2;

            // genbos_beam_(&n, &EgMin, &EgMax);
            fbe[threadID] = n;
            feg[threadID] = EgMin;
            few[threadID] = EgMax;

#ifdef GENBOS

            // genbos_beam_(&n, &EgMin, &EgMax);

            G4float EgMean = (EgMax + EgMin) / 2.;
            G4float EgWidht = (EgMax - EgMin) / 2.;

            genbos_start(&FileNum[threadID]);
            genbos_targ(&target_type[threadID]);
            genbos_beam(&n, &EgMean, &EgWidht);


#endif // GENBOS
        }

        void DoRandomize();
        void SetRandom(G4int ix) {
            // G4AutoLock lock(&aMutex);
            genbos_rand(&ix);
            fix[threadID] = ix;
        }

        void SetMode(G4int val_mode);

        G4float GetEfot()
        {
            G4AutoLock lock(&aMutex);
            return fefot[threadID];
        }
        G4float GetEgamma()
        {
            G4AutoLock lock(&aMutex);
            return Egamma;
        };

        G4double GetXXCell()
        {
            G4AutoLock lock(&aMutex);
            return xx_cell;
        }
        G4double GetYYCell()
        {
            G4AutoLock lock(&aMutex);
            return yy_cell;
        }
        G4double GetZZCell()
        {
            G4AutoLock lock(&aMutex);
            return zz_cell;
        }

        G4int GetNreac()
        {
            G4AutoLock lock(&aMutex);
            return fnreac[threadID];
        }

        G4String Getpart_name(G4int i)
        {
            G4AutoLock lock(&aMutex);
            return part_name[threadID][i];
        }

        G4int GetNp()
        {
            G4AutoLock lock(&aMutex);
            return fnp[threadID];
        }
        // std::vector<G4int> GetId()
        G4int *GetId()
        {
            G4AutoLock lock(&aMutex);
            return fid[threadID].data();
            // return fid[threadID];
        }
        // std::vector<G4float> GetPx()
        G4float *GetPx()
        {
            G4AutoLock lock(&aMutex);
            return fpx[threadID].data();
            // return fpx[threadID];
        }
        // std::vector<G4float> GetPy()
        G4float *GetPy()
        {
            G4AutoLock lock(&aMutex);
            return fpy[threadID].data();
            //  return fpy[threadID];
        }
        // std::vector<G4float> GetPz()
        G4float *GetPz()
        {
            G4AutoLock lock(&aMutex);
            return fpz[threadID].data();
            // return fpz[threadID];
        }

        G4int GetIx()
        {
            G4AutoLock lock(&aMutex);
            return fix[threadID];
        }

        G4int GetBe()
        {
            G4AutoLock lock(&aMutex);
            return fbe[threadID];
        }

        G4int GetRN()
        {
            G4AutoLock lock(&aMutex);
            return fRN;
        }


    private:
        // for extern


        void genbos_reactions(int *nreac, int *ireac);

        void genbos_targ(int *tg);

        void genbos_beam(int *be, float *eg, float *ew);

        void genbos_start(int *RN);

        void genbos_stop();

        void genbos_event(float *efot, int *nreac, int *np, int *id, float *px, float *py, float *pz);

        void genbos_rand(int *ix);


        G4int GenbosBool;

        G4LorentzVector particle_genbos_4vec = G4LorentzVector(G4ThreeVector(0., 0., 0.), 0.); // для одной частицы
        G4LorentzVector particle_all_genbos_4vec = G4LorentzVector(G4ThreeVector(0., 0., 0.), 0.); // для всех частиц
        G4LorentzVector deuteron_initial_4vec = G4LorentzVector(G4ThreeVector(0., 0., 0.), 0.);
        G4LorentzVector proton_initial_4vec = G4LorentzVector(G4ThreeVector(0., 0., 0.), 0.);
        G4LorentzVector neutron_initial_4vec = G4LorentzVector(G4ThreeVector(0., 0., 0.), 0.);

        G4ParticleGun *fParticleGun = nullptr; // G4 particle gun

        ClassGeneratorActionTaggSys *fGeneratorActionTaggSys = nullptr;

        // for genbos_reactions_(int* nreac, int *ireac)
        // G4int fnreac; //	nreac -- number of considered reactions
        // G4int *fireac[MAX_THRED_ID]; //	ireac[nreac] -- list of considered reactions
        std::vector<G4int> fireac = std::vector<G4int>(MAX_THRED_ID, 0);

        // for genbos_targ_(int* tg)
        // G4int ftg[MAX_THRED_ID]; //	tg -- target nucleus:  0-neutron 1-proton 2-deuteron
        std::vector<G4int> ftg = std::vector<G4int>(MAX_THRED_ID, 2);

        // for genbos_beam_(int* be, float* eg, float* ew)
        //  G4int fbe[MAX_THRED_ID]; //	be -- photon beam spectrum: 0-gaussian, 2-bremsstrahlung, 3-uniform
        // G4float feg[MAX_THRED_ID]; //	eg -- Egamma mean //     -->  emin = eg - ew
        // G4float few[MAX_THRED_ID]; //	emax = eg + ew //	ew -- Egamma width/2

        std::vector<G4int> fbe = std::vector<G4int>(MAX_THRED_ID, 2);
        std::vector<G4float> feg = std::vector<G4float>(MAX_THRED_ID, 0.450);
        std::vector<G4float> few = std::vector<G4float>(MAX_THRED_ID, 0.349);

        // genbos_start_(int *RN)
        G4int fRN;

        G4int threadID = 0;

        // for genbos_stop_()


        G4int cstep;
        G4String countFlag;
        G4String rndmFlag;
        G4String vertexFlag;
        G4int Mode;
        //  G4int FileNum[MAX_THRED_ID];
        std::vector<G4int> FileNum = std::vector<G4int>(MAX_THRED_ID, 0); // 0-neutron 1-proton 2-deuteron
        G4float Egamma;
        G4float EgMin;
        G4float EgMax;
        // G4int target_type[MAX_THRED_ID] = {2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
        //                          2, 2, 2, 2, 2, 2, 2, 2, 2, 2}; // 0-neutron 1-proton 2-deuteron
        // G4int beam_spectrum[MAX_THRED_ID] = {2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
        //                            2, 2, 2, 2, 2, 2, 2, 2, 2, 2}; // 0-gaussian, 2-bremsstrahlung, 3-uniform

        std::vector<G4int> target_type = std::vector<G4int>(MAX_THRED_ID, 2); // 0-neutron 1-proton 2-deuteron
        std::vector<G4int> beam_spectrum =
            std::vector<G4int>(MAX_THRED_ID, 2); // 0-gaussian, 2-bremsstrahlung, 3-uniform


        G4String part_name[MAX_THRED_ID][64];

        G4double xx_cell = 0.;
        G4double yy_cell = 0.;
        G4double zz_cell = 0.;

        void PrepareNames();

        // for genbos_event_(float* efot, int* nreac, int* np, int *id, float *px, float* py, float* pz)

        //   G4float fefot[MAX_THRED_ID]; //	efot - photon energy, GeV
        // G4int fnreac[MAX_THRED_ID]; //	nreac - reaction index
        // G4float vx[MAX_THRED_ID];
        // G4float vy[MAX_THRED_ID];
        // G4float vz[MAX_THRED_ID];
        // G4int fnp[MAX_THRED_ID]; //	np - number of generated particles

        std::vector<G4float> fefot = std::vector<G4float>(MAX_THRED_ID, 0);
        std::vector<G4int> fnreac = std::vector<G4int>(MAX_THRED_ID, 0);
        std::vector<G4float> vx = std::vector<G4float>(MAX_THRED_ID, 0);
        std::vector<G4float> vy = std::vector<G4float>(MAX_THRED_ID, 0);
        std::vector<G4float> vz = std::vector<G4float>(MAX_THRED_ID, 0);
        std::vector<G4int> fnp = std::vector<G4int>(MAX_THRED_ID, 0);

        // G4int *fid = new G4int[11]; //	id[np] - list of particle's indexes
        // G4float *fpx = new G4float[11]; //	px[np],py[np],pz[np] - lists of momentum components
        // G4float *fpy = new G4float[11];
        // G4float *fpz = new G4float[11];

        // G4int **fid; //	id[np] - list of particle's indexes
        //  G4float **fpx; //	px[np],py[np],pz[np] - lists of momentum components
        //  G4float **fpy;
        //  G4float **fpz;

        std::vector<std::vector<G4int>> fid = std::vector<std::vector<G4int>>(MAX_THRED_ID, std::vector<G4int>(11, 0));
        std::vector<std::vector<G4float>> fpx =
            std::vector<std::vector<G4float>>(MAX_THRED_ID, std::vector<G4float>(11, 0));
        std::vector<std::vector<G4float>> fpy =
            std::vector<std::vector<G4float>>(MAX_THRED_ID, std::vector<G4float>(11, 0));
        std::vector<std::vector<G4float>> fpz =
            std::vector<std::vector<G4float>>(MAX_THRED_ID, std::vector<G4float>(11, 0));


        // for genbos_rand_(int *ix)

        //  G4int fix[MAX_THRED_ID]; //	ix -- random seed
        std::vector<G4int> fix = std::vector<G4int>(MAX_THRED_ID, 0);
    };
// #endif // GENBOSCLASSON

} // namespace Cosmic

#endif //COSMIC_GENBOSCLASS_HH
