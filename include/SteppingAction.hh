//
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
//
/// \file optical/OpNovice2/include/SteppingAction.hh
/// \brief Definition of the SteppingAction class
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#ifndef SteppingAction_h
#define SteppingAction_h 1

#include "EventAction.hh"
#include "G4OpBoundaryProcess.hh"
#include "G4UserSteppingAction.hh"
#include "globals.hh"


namespace Cosmic
{

    class EventAction;
    class TrackingAction;
    class SteppingMessenger;
    class DetectorConstruction;
    class PrimaryGeneratorAction;

    class SteppingAction : public G4UserSteppingAction
    {
    public:
        //  SteppingAction();
        SteppingAction(DetectorConstruction *, EventAction *, PrimaryGeneratorAction *);
        // virtual ~SteppingAction();

        ~SteppingAction();

        PrimaryGeneratorAction *fPrimary = nullptr;

        // method from the base class
        void UserSteppingAction(const G4Step *) override;


        void SetOneStepPrimaries(G4bool b) { fOneStepPrimaries = b; }
        G4bool GetOneStepPrimaries() { return fOneStepPrimaries; }

        // for WLS

        // Set the bounce limit, 0 for no limit
        void SetBounceLimit(G4int);

        G4int GetNumberOfBounces();
        G4int GetNumberOfClad1Bounces();
        G4int GetNumberOfClad2Bounces();
        G4int GetNumberOfWLSBounces();
        // return number of successful events and reset the counter
        G4int ResetSuccessCounter();

        ///

        // PMT

        // std::vector<G4float> &GetPMTSpectrum(G4int regime) {
        //     if (regime == 1) return fPMT_spectrum_ev_forStepAct;
        //     if (regime == 2) return fPMT_spectrum_nm_forStepAct;
        //     return fPMT_spectrum_ev_forStepAct;
        // }
        // std::vector<G4float> &GetPMTTimeforStepAct(G4int regime) {
        //     if (regime == 1) return fPMT_photon_TOF_after_scint_forStepAct;
        //     if (regime == 2) return fPMT_photon_TOF_after_ioniz_forStepAct;
        //     if (regime == 3) return fPMT_photon_TOF_forStepAct;
        //     return fPMT_photon_TOF_forStepAct;
        // }
        // std::vector<G4float> &GetPMTLengthforStepAct() {
        //     return fPMT_photon_length_forStepAct;
        // }
        // // SiPM
        //
        // std::vector<G4float> &GetSiPMSpectrum(G4int regime) {
        //     if (regime == 1) return fSiPM_spectrum_ev_forStepAct;
        //     if (regime == 2) return fSiPM_spectrum_nm_forStepAct;
        //     return fSiPM_spectrum_ev_forStepAct;
        // }
        // std::vector<G4float> &GetSiPMTimeforStepAct(G4int regime) {
        //     if (regime == 1) return fSiPM_photon_TOF_after_scint_forStepAct;
        //     if (regime == 2) return fSiPM_photon_TOF_after_ioniz_forStepAct;
        //     if (regime == 3) return fSiPM_photon_TOF_forStepAct;
        //     return fSiPM_photon_TOF_forStepAct;
        // }
        // std::vector<G4float> &GetSiPMLengthforStepAct() {
        //     return fSiPM_photon_length_forStepAct;
        // }

    private:
        // Artificially kill the photon after it has bounced more than this number
        // G4int fBounceLimit = 100000;
        G4int fBounceLimit = 500000;
        // G4int fBounceLimit = 1000000;
        // G4int fBounceLimit = 1000;
        //  number of photons that reach the end
        G4int fCounterEnd = 0;
        // number of photons that didn't make it to the end
        G4int fCounterMid = 0;
        // total number of bounces that a photon been through
        G4int fCounterBounce = 0;
        // number of bounces that a photon been through within the fibre
        G4int fCounterWLSBounce = 0;
        // number of bounces that a photon been through from Cladding 1 to 2
        G4int fCounterClad1Bounce = 0;
        // number of bounces that a photon been through from Cladding 2 to World
        G4int fCounterClad2Bounce = 0;

        // initial gamma of the photon
        G4double fInitGamma = -1.;
        // initial theta of the photon
        G4double fInitTheta = -1.;

        G4bool fin_cell_one = true;

        DetectorConstruction *fDetector = nullptr;
        EventAction *fEventAction = nullptr;

        G4int fVerbose;

        G4bool fOneStepPrimaries;
        SteppingMessenger *fSteppingMessenger;

        G4OpBoundaryProcess *fOpProcess = nullptr;
        G4OpBoundaryProcess *fBoundary = nullptr;
        G4OpBoundaryProcess *fBoundaryWLS = nullptr;

        inline void ResetCounters()
        {
            fCounterBounce = 0;
            fCounterWLSBounce = 0;
            fCounterClad1Bounce = 0;
            fCounterClad2Bounce = 0;
            fInitGamma = -1;
            fInitTheta = -1;
        }

        G4OpBoundaryProcessStatus fExpectedNextStatus;

        G4double time_before_ioniz = 0.; // время пролета до сцинтилляци
        G4double time_before_scint = 0.; // время пролета до сцинтилляции
        G4double lenght_before_scint = 0.;
        // G4bool flaq_accept_scint = true;

        // G4int fNof_PMT = 5;

        // PMT

        // std::vector<G4float> fPMT_spectrum_ev_forStepAct{std::vector<G4float>(fNof_PMT + 1, 0.)};
        // std::vector<G4float> fPMT_spectrum_nm_forStepAct{std::vector<G4float>(fNof_PMT + 1, 0.)};
        // std::vector<G4float> fPMT_photon_TOF_after_scint_forStepAct{std::vector<G4float>(fNof_PMT + 1, 0.)};
        // std::vector<G4float> fPMT_photon_TOF_after_ioniz_forStepAct{std::vector<G4float>(fNof_PMT + 1, 0.)};
        // std::vector<G4float> fPMT_photon_TOF_forStepAct{std::vector<G4float>(fNof_PMT + 1, 0.)};
        // std::vector<G4float> fPMT_photon_length_forStepAct{std::vector<G4float>(fNof_PMT + 1, 0.)};

        // SiPM
        // std::vector<G4float> fSiPM_spectrum_ev_forStepAct{std::vector<G4float>(fNof_SiPM + 1, 0.)};
        // std::vector<G4float> fSiPM_spectrum_nm_forStepAct{std::vector<G4float>(fNof_SiPM + 1, 0.)};
        // std::vector<G4float> fSiPM_photon_TOF_after_scint_forStepAct{std::vector<G4float>(fNof_SiPM + 1, 0.)};
        // std::vector<G4float> fSiPM_photon_TOF_after_ioniz_forStepAct{std::vector<G4float>(fNof_SiPM + 1, 0.)};
        // std::vector<G4float> fSiPM_photon_TOF_forStepAct{std::vector<G4float>(fNof_SiPM + 1, 0.)};
        // std::vector<G4float> fSiPM_photon_length_forStepAct{std::vector<G4float>(fNof_SiPM + 1, 0.)};
    };

} // namespace Cosmic

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif
