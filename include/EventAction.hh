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
/// \file EventAction.hh
/// \brief Definition of the Cosmic::EventAction class

#ifndef CosmicEventAction_h
#define CosmicEventAction_h 1

#include "Constants.hh"
#include "G4UserEventAction.hh"
#include "TaggingSystem/ConstantsTaggSys.hh"

#include "ChamberHit.hh"
#include "HadronCalorimeterHit.hh"
#include "PlasticHit.hh"
#include "TaggingSystem/GEMHit.hh"

#include "../../start_time_detector/include/StartTimeDetector/PMTHit.hh"
#include "../../start_time_detector/include/StartTimeDetector/ScintHit.hh"
#include "../../start_time_detector/include/StartTimeDetector/SiPMHit.hh"


#include "globals.hh"

#include <vector>
#include <array>

const G4int NofLayers_plastic_fat_nsys1 = 6;
const G4int NofLayers_plastic_fat_nsys2 = 8;
const G4int NofLayers_plastic_thin_nsys1 = 2;
const G4int NofLayers_plastic_thin_nsys2 = 2;

#ifdef RUN21
const G4int NofLayers_plastic_LQ_nsys1 = 2;
const G4int NofLayers_plastic_LQ_nsys2 = 2;
#endif

#ifdef RUN23
const G4int NofLayers_plastic_LQ_nsys1 = 1;
const G4int NofLayers_plastic_LQ_nsys2 = 1;
#endif


namespace Cosmic {

/// Event action class
///
/// In EndOfEventAction(), it prints the accumulated quantities of the energy
/// deposit and track lengths of charged particles in Absober and Gap layers
/// stored in the hits collections.

    class EventAction : public G4UserEventAction {
    public:
        EventAction();

        ~EventAction() override;

        void BeginOfEventAction(const G4Event *event) override;

        void EndOfEventAction(const G4Event *event) override;

        ///////// ТОЛСТЫЕ ПЛАСТИКИ


        std::vector<G4int> &GetTrackIDPlasticFat(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_fatTrackID[1];
            return fPlastic_fatTrackID[0];
        }

        std::vector<G4float> &GetPlasticFatEdep(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_fatEdep[1];
            return fPlastic_fatEdep[0];
        }

        std::vector<G4float> &GetPlasticFatLO(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_fatLO[1];
            return fPlastic_fatLO[0];
        }

        std::vector<G4float> &GetPlasticFatA1(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_fatA1[1];
            return fPlastic_fatA1[0];
        }

        std::vector<G4float> &GetPlasticFatA2(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_fatA2[1];
            return fPlastic_fatA2[0];
        }

        std::vector<G4float> &GetPlasticFatT1(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_fatT1[1];
            return fPlastic_fatT1[0];
        }

        std::vector<G4float> &GetPlasticFatT2(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_fatT2[1];
            return fPlastic_fatT2[0];
        }

        std::vector<G4float> &GetPlasticFatTrackLength(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_fatTrackLength[1];
            return fPlastic_fatTrackLength[0];
        }

        std::vector<G4float> &GetPlasticFatToF(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_fatToF[1];
            return fPlastic_fatToF[0];
        }

        std::vector<G4float> &GetPlasticFatPos(G4int nsys = 1, G4int index = 1) {
            if (nsys == 1) {
                if (index == 1) return fPlastic_fatXPos[0];
                if (index == 2) return fPlastic_fatYPos[0];
                if (index == 3) return fPlastic_fatZPos[0];
            }
            if (nsys == 2) {
                if (index == 1) return fPlastic_fatXPos[1];
                if (index == 2) return fPlastic_fatYPos[1];
                if (index == 3) return fPlastic_fatZPos[1];
            }
            return fPlastic_fatXPos[0];
        }

        std::vector<G4float> &GetPlasticFatGlobalPos(G4int nsys = 1, G4int index = 1) {
            if (nsys == 1) {
                if (index == 1) return fPlastic_fat_global_XPos[0];
                if (index == 2) return fPlastic_fat_global_YPos[0];
                if (index == 3) return fPlastic_fat_global_ZPos[0];
            }
            if (nsys == 2) {
                if (index == 1) return fPlastic_fat_global_XPos[1];
                if (index == 2) return fPlastic_fat_global_YPos[1];
                if (index == 3) return fPlastic_fat_global_ZPos[1];
            }
            return fPlastic_fat_global_XPos[0];
        }


        std::vector<G4float> &GetPlasticFatAngle(G4int nsys = 1, G4int index = 1) {
            if (nsys == 1) {
                if (index == 1) return fPlastic_fatTheta[0];
                if (index == 2) return fPlastic_fatPhi[0];
            }
            if (nsys == 2) {
                if (index == 1) return fPlastic_fatTheta[1];
                if (index == 2) return fPlastic_fatPhi[1];

            }
            return fPlastic_fatTheta[0];
        }

        std::vector<G4float>& GetPlasticFatAngleGlob(G4int nsys = 1, G4int index = 1)
        {
            if (nsys == 1)
            {
                if (index == 1) return fPlastic_fatThetaGlob[0];
                if (index == 2) return fPlastic_fatPhiGlob[0];
            }
            if (nsys == 2)
            {
                if (index == 1) return fPlastic_fatThetaGlob[1];
                if (index == 2) return fPlastic_fatPhiGlob[1];
            }
            return fPlastic_fatThetaGlob[0];
        }

        /////////////// ТОНКИЕ ПЛАСТИКИ

        std::vector<G4int> &GetTrackIDPlasticThin(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_thinTrackID[1];
            return fPlastic_thinTrackID[0];
        }

        std::vector<G4float> &GetPlasticThinEdep(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_thinEdep[1];
            return fPlastic_thinEdep[0];
        }

        std::vector<G4float> &GetPlasticThinLO(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_thinLO[1];
            return fPlastic_thinLO[0];
        }

        std::vector<G4float> &GetPlasticThinA1(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_thinA1[1];
            return fPlastic_thinA1[0];
        }

        std::vector<G4float> &GetPlasticThinA2(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_thinA2[1];
            return fPlastic_thinA2[0];
        }

        std::vector<G4float> &GetPlasticThinT1(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_thinT1[1];
            return fPlastic_thinT1[0];
        }

        std::vector<G4float> &GetPlasticThinT2(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_thinT2[1];
            return fPlastic_thinT2[0];
        }

        std::vector<G4float> &GetPlasticThinTrackLength(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_thinTrackLength[1];
            return fPlastic_thinTrackLength[0];
        }

        std::vector<G4float> &GetPlasticThinToF(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_thinToF[1];
            return fPlastic_thinToF[0];
        }

        std::vector<G4float> &GetPlasticThinPos(G4int nsys = 1, G4int index = 1) {
            if (nsys == 1) {
                if (index == 1) return fPlastic_thinXPos[0];
                if (index == 2) return fPlastic_thinYPos[0];
                if (index == 3) return fPlastic_thinZPos[0];
            }
            if (nsys == 2) {
                if (index == 1) return fPlastic_thinXPos[1];
                if (index == 2) return fPlastic_thinYPos[1];
                if (index == 3) return fPlastic_thinZPos[1];
            }
            return fPlastic_thinXPos[0];
        }


        std::vector<G4float> &GetPlasticThinGlobalPos(G4int nsys = 1, G4int index = 1) {
            if (nsys == 1) {
                if (index == 1) return fPlastic_thin_global_XPos[0];
                if (index == 2) return fPlastic_thin_global_YPos[0];
                if (index == 3) return fPlastic_thin_global_ZPos[0];
            }
            if (nsys == 2) {
                if (index == 1) return fPlastic_thin_global_XPos[1];
                if (index == 2) return fPlastic_thin_global_YPos[1];
                if (index == 3) return fPlastic_thin_global_ZPos[1];
            }
            return fPlastic_thin_global_XPos[0];
        }


        std::vector<G4float> &GetPlasticThinAngle(G4int nsys = 1, G4int index = 1) {
            if (nsys == 1) {
                if (index == 1) return fPlastic_thinTheta[0];
                if (index == 2) return fPlastic_thinPhi[0];
            }
            if (nsys == 2) {
                if (index == 1) return fPlastic_thinTheta[1];
                if (index == 2) return fPlastic_thinPhi[1];

            }
            return fPlastic_thinTheta[0];
        }


        std::vector<G4float>& GetPlasticThinAngleGlob(G4int nsys = 1, G4int index = 1)
        {
            if (nsys == 1)
            {
                if (index == 1) return fPlastic_thinThetaGlob[0];
                if (index == 2) return fPlastic_thinPhiGlob[0];
            }
            if (nsys == 2)
            {
                if (index == 1) return fPlastic_thinThetaGlob[1];
                if (index == 2) return fPlastic_thinPhiGlob[1];
            }
            return fPlastic_thinThetaGlob[0];
        }

        ///////////////

        std::vector<G4int> &GetTrackIDPlasticLQ(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_LQTrackID[1];
            return fPlastic_LQTrackID[0];
        }

        std::vector<G4float> &GetPlasticLQEdep(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_LQ_Edep[1];
            return fPlastic_LQ_Edep[0];
        }

        std::vector<G4float> &GetPlasticLQLO(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_LQ_LO[1];
            return fPlastic_LQ_LO[0];
        }


        std::vector<G4float> &GetPlasticLQA1(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_LQ_A1[1];
            return fPlastic_LQ_A1[0];
        }

        std::vector<G4float> &GetPlasticLQA2(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_LQ_A2[1];
            return fPlastic_LQ_A2[0];
        }

        std::vector<G4float> &GetPlasticLQT1(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_LQ_T1[1];
            return fPlastic_LQ_T1[0];
        }

        std::vector<G4float> &GetPlasticLQT2(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_LQ_T2[1];
            return fPlastic_LQ_T2[0];
        }

        std::vector<G4float> &GetPlasticLQTrackLength(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_LQ_TrackLength[1];
            return fPlastic_LQ_TrackLength[0];
        }

        std::vector<G4float> &GetPlasticLQToF(G4int nsys = 1) {
            if (nsys == 2) return fPlastic_LQ_ToF[1];
            return fPlastic_LQ_ToF[0];
        }

        std::vector<G4float> &GetPlasticLQPos(G4int nsys = 1, G4int index = 1) {
            if (nsys == 1) {
                if (index == 1) return fPlastic_LQ_XPos[0];
                if (index == 2) return fPlastic_LQ_YPos[0];
                if (index == 3) return fPlastic_LQ_ZPos[0];
            }
            if (nsys == 2) {
                if (index == 1) return fPlastic_LQ_XPos[1];
                if (index == 2) return fPlastic_LQ_YPos[1];
                if (index == 3) return fPlastic_LQ_ZPos[1];
            }

            return fPlastic_LQ_XPos[0];
        }


        std::vector<G4float> &GetPlasticLQGlobalPos(G4int nsys = 1, G4int index = 1) {
            if (nsys == 1) {
                if (index == 1) return fPlastic_LQ_global_XPos[0];
                if (index == 2) return fPlastic_LQ_global_YPos[0];
                if (index == 3) return fPlastic_LQ_global_ZPos[0];
            }
            if (nsys == 2) {
                if (index == 1) return fPlastic_LQ_global_XPos[1];
                if (index == 2) return fPlastic_LQ_global_YPos[1];
                if (index == 3) return fPlastic_LQ_global_ZPos[1];
            }

            return fPlastic_LQ_global_XPos[0];
        }

        std::vector<G4float> &GetPlasticLQAngle(G4int nsys = 1, G4int index = 1) {
            if (nsys == 1) {
                if (index == 1) return fPlastic_LQ_Theta[0];
                if (index == 2) return fPlastic_LQ_Phi[0];
            }
            if (nsys == 2) {
                if (index == 1) return fPlastic_LQ_Theta[1];
                if (index == 2) return fPlastic_LQ_Phi[1];

            }
            return fPlastic_LQ_Theta[0];
        }


        std::vector<G4float>& GetPlasticLQAngleGlob(G4int nsys = 1, G4int index = 1)
        {
            if (nsys == 1)
            {
                if (index == 1) return fPlastic_LQ_ThetaGlob[0];
                if (index == 2) return fPlastic_LQ_PhiGlob[0];
            }
            if (nsys == 2)
            {
                if (index == 1) return fPlastic_LQ_ThetaGlob[1];
                if (index == 2) return fPlastic_LQ_PhiGlob[1];
            }
            return fPlastic_LQ_ThetaGlob[0];
        }

        ////////////////////

        // Методы для Адронного Калориметра

        std::vector<G4int> &Get_HCX_N(G4int nsys = 1) {
            if (nsys == 2) return fHCX_N[1];
            return fHCX_N[0];
        }

        std::vector<G4int>& Get_HCX_NSum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCX_NSum[1];
            return fHCX_NSum[0];
        }

        std::vector<G4int>& Get_HCX_NSum2(G4int nsys = 1)
        {
            if (nsys == 2) return fHCX_NSum2[1];
            return fHCX_NSum2[0];
        }

        std::vector<G4int> &Get_HCX_AL(G4int nsys = 1) {
            if (nsys == 2) return fHCX_AL[1];
            return fHCX_AL[0];
        }

        std::vector<G4float> &Get_HCX_Edep(G4int nsys = 1) {
            if (nsys == 2) return fHCX_Edep[1];
            return fHCX_Edep[0];
        }

        std::vector<G4float> &Get_HCX_LO(G4int nsys = 1) {
            if (nsys == 2) return fHCX_LO[1];
            return fHCX_LO[0];
        }

        // std::vector<G4float> &Get_HCX_A(G4int nsys = 1) {
        //     if (nsys == 2) return fHCX_A[1];
        //     return fHCX_A[0];
        // }

        std::vector<G4float> &Get_HCX_A1(G4int nsys = 1) {
            if (nsys == 2) return fHCX_A1[1];
            return fHCX_A1[0];
        }

        std::vector<G4float> &Get_HCX_A2(G4int nsys = 1) {
            if (nsys == 2) return fHCX_A2[1];
            return fHCX_A2[0];
        }

        std::vector<G4float> &Get_HCX_T1(G4int nsys = 1) {
            if (nsys == 2) return fHCX_T1[1];
            return fHCX_T1[0];
        }

        std::vector<G4float> &Get_HCX_T2(G4int nsys = 1) {
            if (nsys == 2) return fHCX_T2[1];
            return fHCX_T2[0];
        }

        std::vector<G4float> &Get_HCX_TrackLength(G4int nsys = 1) {
            if (nsys == 2) return fHCX_TrackLength[1];
            return fHCX_TrackLength[0];
        }

        std::vector<G4float> &Get_HCX_ToF(G4int nsys = 1) {
            if (nsys == 2) return fHCX_ToF[1];
            return fHCX_ToF[0];
        }

        ///

        std::vector<G4float>& Get_HCX_EdepSum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCX_EdepSum[1];
            return fHCX_EdepSum[0];
        }

        std::vector<G4float>& Get_HCX_LOSum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCX_LOSum[1];
            return fHCX_LOSum[0];
        }


        std::vector<G4float>& Get_HCX_A1Sum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCX_A1Sum[1];
            return fHCX_A1Sum[0];
        }

        std::vector<G4float>& Get_HCX_A2Sum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCX_A2Sum[1];
            return fHCX_A2Sum[0];
        }

        std::vector<G4float>& Get_HCX_T1Sum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCX_T1Sum[1];
            return fHCX_T1Sum[0];
        }

        std::vector<G4float>& Get_HCX_T2Sum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCX_T2Sum[1];
            return fHCX_T2Sum[0];
        }

        std::vector<G4float>& Get_HCX_TrackLengthSum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCX_TrackLengthSum[1];
            return fHCX_TrackLengthSum[0];
        }

        std::vector<G4float>& Get_HCX_ToFSum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCX_ToFSum[1];
            return fHCX_ToFSum[0];
        }

        ///
        std::vector<G4float> &Get_HCX_Pos(G4int nsys = 1, G4int index = 1) {

            if (nsys == 1) {
                if (index == 1) return fHCX_XPos[0];
                if (index == 2) return fHCX_YPos[0];
                if (index == 3) return fHCX_ZPos[0];
            }
            if (nsys == 2) {
                if (index == 1) return fHCX_XPos[1];
                if (index == 2) return fHCX_YPos[1];
                if (index == 3) return fHCX_ZPos[1];
            }
            return fHCX_XPos[0];
        }


        std::vector<G4float>& Get_HCX_GlobalPos(G4int nsys = 1, G4int index = 1)
        {
            if (nsys == 1)
            {
                if (index == 1) return fHCX_global_XPos[0];
                if (index == 2) return fHCX_global_YPos[0];
                if (index == 3) return fHCX_global_ZPos[0];
            }
            if (nsys == 2)
            {
                if (index == 1) return fHCX_global_XPos[1];
                if (index == 2) return fHCX_global_YPos[1];
                if (index == 3) return fHCX_global_ZPos[1];
            }
            return fHCX_global_XPos[0];
        }

        ///////


        std::vector<G4int>& Get_HCX_TrackID(G4int nsys = 1)
        {
            if (nsys == 1)
            {
                return fHCX_TrackID[0];
            }
            if (nsys == 2)
            {
                return fHCX_TrackID[1];
            }

            return fHCX_TrackID[0];
        }

        std::vector<G4int>& Get_HCZ_TrackID(G4int nsys = 1)
        {
            if (nsys == 1)
            {
                return fHCZ_TrackID[0];
            }
            if (nsys == 2)
            {
                return fHCZ_TrackID[1];
            }

            return fHCZ_TrackID[0];
        }

        std::vector<G4int>& Get_HCZ_N(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_N[1];
            return fHCZ_N[0];
        }

        std::vector<G4int>& Get_HCZ_NSum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_NSum[1];
            return fHCZ_NSum[0];
        }

        std::vector<G4int>& Get_HCZ_NSum2(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_NSum2[1];
            return fHCZ_NSum2[0];
        }

        std::vector<G4int> &Get_HCZ_AL(G4int nsys = 1) {
            if (nsys == 2) return fHCZ_AL[1];
            return fHCZ_AL[0];
        }

        std::vector<G4float> &Get_HCZ_Edep(G4int nsys = 1) {
            if (nsys == 2) return fHCZ_Edep[1];
            return fHCZ_Edep[0];
        }

        std::vector<G4float>& Get_HCZ_LO(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_LO[1];
            return fHCZ_LO[0];
        }

        // std::vector<G4float> &Get_HCZ_A(G4int nsys = 1) {
        //     if (nsys == 2) return fHCZ_A[1];
        //     return fHCZ_A[0];
        // }

        std::vector<G4float> &Get_HCZ_A1(G4int nsys = 1) {
            if (nsys == 2) return fHCZ_A1[1];
            return fHCZ_A1[0];
        }

        std::vector<G4float> &Get_HCZ_A2(G4int nsys = 1) {
            if (nsys == 2) return fHCZ_A2[1];
            return fHCZ_A2[0];
        }

        std::vector<G4float> &Get_HCZ_T1(G4int nsys = 1) {
            if (nsys == 2) return fHCZ_T1[1];
            return fHCZ_T1[0];
        }

        std::vector<G4float> &Get_HCZ_T2(G4int nsys = 1) {
            if (nsys == 2) return fHCZ_T2[1];
            return fHCZ_T2[0];
        }

        std::vector<G4float> &Get_HCZ_TrackLength(G4int nsys = 1) {
            if (nsys == 2) return fHCZ_TrackLength[1];
            return fHCZ_TrackLength[0];
        }

        std::vector<G4float>& Get_HCZ_ToF(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_ToF[1];
            return fHCZ_ToF[0];
        }


        ///

        std::vector<G4float>& Get_HCZ_EdepSum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_EdepSum[1];
            return fHCZ_EdepSum[0];
        }

        std::vector<G4float>& Get_HCZ_LOSum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_LOSum[1];
            return fHCZ_LOSum[0];
        }


        std::vector<G4float>& Get_HCZ_A1Sum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_A1Sum[1];
            return fHCZ_A1Sum[0];
        }

        std::vector<G4float>& Get_HCZ_A2Sum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_A2Sum[1];
            return fHCZ_A2Sum[0];
        }

        std::vector<G4float>& Get_HCZ_T1Sum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_T1Sum[1];
            return fHCZ_T1Sum[0];
        }

        std::vector<G4float>& Get_HCZ_T2Sum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_T2Sum[1];
            return fHCZ_T2Sum[0];
        }

        std::vector<G4float>& Get_HCZ_TrackLengthSum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_TrackLengthSum[1];
            return fHCZ_TrackLengthSum[0];
        }

        std::vector<G4float>& Get_HCZ_ToFSum(G4int nsys = 1)
        {
            if (nsys == 2) return fHCZ_ToFSum[1];
            return fHCZ_ToFSum[0];
        }


        ///

        std::vector<G4float> &Get_HCZ_Pos(G4int nsys = 1, G4int index = 1) {

            if (nsys == 1) {
                if (index == 1) return fHCZ_XPos[0];
                if (index == 2) return fHCZ_YPos[0];
                if (index == 3) return fHCZ_ZPos[0];
            }
            if (nsys == 2) {
                if (index == 1) return fHCZ_XPos[1];
                if (index == 2) return fHCZ_YPos[1];
                if (index == 3) return fHCZ_ZPos[1];
            }
            return fHCZ_XPos[0];
        }

        std::vector<G4float>& Get_HCZ_GlobalPos(G4int nsys = 1, G4int index = 1)
        {
            if (nsys == 1)
            {
                if (index == 1) return fHCZ_global_XPos[0];
                if (index == 2) return fHCZ_global_YPos[0];
                if (index == 3) return fHCZ_global_ZPos[0];
            }
            if (nsys == 2)
            {
                if (index == 1) return fHCZ_global_XPos[1];
                if (index == 2) return fHCZ_global_YPos[1];
                if (index == 3) return fHCZ_global_ZPos[1];
            }
            return fHCZ_global_XPos[0];

        }


        ///////// Методы для камер
        std::vector<G4int> &Get_W_N(G4int nsys = 1, G4int type_chamber = 1) {

            if (type_chamber == 1) // a
            {
                if (nsys == 1) return fWa_N[0];
                if (nsys == 2) return fWa_N[1];
            }
            if (type_chamber == 2) // b
            {
                if (nsys == 1) return fWb_N[0];
                if (nsys == 2) return fWb_N[1];
            }
            if (type_chamber == 3) // c
            {
                if (nsys == 1) return fWc_N[0];
                if (nsys == 2) return fWc_N[1];
            }
            return fWa_N[0];
        }

        std::vector<G4float>& Get_W_Edep(G4int nsys = 1, G4int type_chamber = 1)
        {
            if (nsys == 1)
            {
                if (type_chamber == 1) return fWa_Edep[0]; //a
                if (type_chamber == 2) return fWb_Edep[0]; //b
                if (type_chamber == 3) return fWc_Edep[0]; //c
            }
            if (nsys == 2)
            {
                if (type_chamber == 1) return fWa_Edep[1]; //a
                if (type_chamber == 2) return fWb_Edep[1]; //b
                if (type_chamber == 3) return fWc_Edep[1]; //c
            }


            return fWa_Edep[0];
        }

        std::vector<G4float> &Get_W_Pos(G4int nsys = 1, G4int index = 1, G4int type_chamber = 1) {

            if (type_chamber == 1) // a
            {
                if (nsys == 1) {
                    if (index == 1) return fWa_XPos[0];
                    if (index == 2) return fWa_YPos[0];
                    if (index == 3) return fWa_ZPos[0];
                    if (index == 4) return fWa_RPos[0];
                }
                if (nsys == 2) {
                    if (index == 1) return fWa_XPos[1];
                    if (index == 2) return fWa_YPos[1];
                    if (index == 3) return fWa_ZPos[1];
                    if (index == 4) return fWa_RPos[1];
                }
            }
            if (type_chamber == 2) // b
            {
                if (nsys == 1) {
                    if (index == 1) return fWb_XPos[0];
                    if (index == 2) return fWb_YPos[0];
                    if (index == 3) return fWb_ZPos[0];
                    if (index == 4) return fWb_RPos[0];
                }
                if (nsys == 2) {
                    if (index == 1) return fWb_XPos[1];
                    if (index == 2) return fWb_YPos[1];
                    if (index == 3) return fWb_ZPos[1];
                    if (index == 4) return fWb_RPos[1];
                }
            }
            if (type_chamber == 3) // c
            {
                if (nsys == 1) {
                    if (index == 1) return fWc_XPos[0];
                    if (index == 2) return fWc_YPos[0];
                    if (index == 3) return fWc_ZPos[0];
                    if (index == 4) return fWc_RPos[0];
                }
                if (nsys == 2) {
                    if (index == 1) return fWc_XPos[1];
                    if (index == 2) return fWc_YPos[1];
                    if (index == 3) return fWc_ZPos[1];
                    if (index == 4) return fWc_RPos[1];
                }
            }
            return fWa_XPos[0];

        }

        std::vector<G4float>& Get_W_GlobalPos(G4int nsys = 1, G4int index = 1, G4int type_chamber = 1)
        {
            if (type_chamber == 1) // a
            {
                if (nsys == 1)
                {
                    if (index == 1) return fWa_global_XPos[0];
                    if (index == 2) return fWa_global_YPos[0];
                    if (index == 3) return fWa_global_ZPos[0];
                }
                if (nsys == 2)
                {
                    if (index == 1) return fWa_global_XPos[1];
                    if (index == 2) return fWa_global_YPos[1];
                    if (index == 3) return fWa_global_ZPos[1];
                }
            }
            if (type_chamber == 2) // b
            {
                if (nsys == 1)
                {
                    if (index == 1) return fWb_global_XPos[0];
                    if (index == 2) return fWb_global_YPos[0];
                    if (index == 3) return fWb_global_ZPos[0];
                }
                if (nsys == 2)
                {
                    if (index == 1) return fWb_global_XPos[1];
                    if (index == 2) return fWb_global_YPos[1];
                    if (index == 3) return fWb_global_ZPos[1];
                }
            }
            if (type_chamber == 3) // c
            {
                if (nsys == 1)
                {
                    if (index == 1) return fWc_global_XPos[0];
                    if (index == 2) return fWc_global_YPos[0];
                    if (index == 3) return fWc_global_ZPos[0];
                }
                if (nsys == 2)
                {
                    if (index == 1) return fWc_global_XPos[1];
                    if (index == 2) return fWc_global_YPos[1];
                    if (index == 3) return fWc_global_ZPos[1];
                }
            }
            return fWa_global_XPos[0];
        }

        std::vector<G4int>& Get_W_TrackID(G4int nsys = 1, G4int type_chamber = 1)
        {
            if (type_chamber == 1) // a
            {
                if (nsys == 1)
                {
                    return fWa_TrackID[0];
                }
                if (nsys == 2)
                {
                    return fWa_TrackID[1];
                }
            }
            if (type_chamber == 2) // b
            {
                if (nsys == 1)
                {
                    return fWb_TrackID[0];
                }
                if (nsys == 2)
                {
                    return fWb_TrackID[1];
                }
            }
            if (type_chamber == 3) // c
            {
                if (nsys == 1)
                {
                    return fWc_TrackID[0];
                }
                if (nsys == 2)
                {
                    return fWc_TrackID[1];
                }
            }
            return fWa_TrackID[0];
        }

        ///

        std::vector<G4int> &Get_VC_N(G4int nsys = 1) {
            if (nsys == 2) return fVC_N[1];
            return fVC_N[0];
        }

        std::vector<G4float> &Get_VC_Pos(G4int nsys = 1, G4int index = 1) {
            if (nsys == 1) {
                if (index == 1) return fVC_XPos[0];
                if (index == 2) return fVC_YPos[0];
                if (index == 3) return fVC_ZPos[0];
                if (index == 4) return fVC_RPos[0];
            }
            if (nsys == 2) {
                if (index == 1) return fVC_XPos[1];
                if (index == 2) return fVC_YPos[1];
                if (index == 3) return fVC_ZPos[1];
                if (index == 4) return fVC_RPos[1];
            }
            return fVC_XPos[0];
        }

        std::vector<G4float>& Get_VC_GlobalPos(G4int nsys = 1, G4int index = 1)
        {
            if (nsys == 1)
            {
                if (index == 1) return fVC_global_XPos[0];
                if (index == 2) return fVC_global_YPos[0];
                if (index == 3) return fVC_global_ZPos[0];
            }
            if (nsys == 2)
            {
                if (index == 1) return fVC_global_XPos[1];
                if (index == 2) return fVC_global_YPos[1];
                if (index == 3) return fVC_global_ZPos[1];
            }
            return fVC_global_XPos[0];
        }

        std::vector<G4int>& Get_VC_TrackID(G4int nsys = 1)
        {
            if (nsys == 1) {
                return fVC_TrackID[0];
            }
            if (nsys == 2) {
               return fVC_TrackID[1];
            }
            return fVC_TrackID[0];
        }

        std::vector<G4float> &Get_VC_Mass(G4int nsys = 1) {
            if (nsys == 2) return fVC_Mass[1];
            return fVC_Mass[0];
        }

        std::vector<G4float> &Get_VC_KineticEnergy(G4int nsys = 1) {
            if (nsys == 2) return fVC_KineticEnergy[1];
            return fVC_KineticEnergy[0];
        }

        std::vector<G4float> &Get_VC_Theta(G4int nsys = 1) {
            if (nsys == 2) return fVC_Theta[1];
            return fVC_Theta[0];
        }

        std::vector<G4float> &Get_VC_Phi(G4int nsys = 1) {
            if (nsys == 2) return fVC_Phi[1];
            return fVC_Phi[0];
        }

        ///// МЕТОДЫ ДЛЯ GEM

        std::vector<G4int> &Get_GEM_N() { return fGEM_N; }

        std::vector<G4float> &Get_GEM_Edep() { return fGEM_Edep; }

        std::vector<G4float> &Get_GEM_Pos(G4int index = 1)
        {

            if (index == 1)
                return fGEM_XPos;
            if (index == 2)
                return fGEM_YPos;
            if (index == 3)
                return fGEM_ZPos;

            return fGEM_XPos;
        }

        std::vector<G4float> &Get_GEM_GlobalPos(G4int index = 1)
        {

            if (index == 1)
                return fGEM_global_XPos;
            if (index == 2)
                return fGEM_global_YPos;
            if (index == 3)
                return fGEM_global_ZPos;

            return fGEM_global_XPos;
        }

        std::vector<G4int> &Get_GEM_TrackID() { return fGEM_TrackID; }

        std::vector<G4float> &Get_GEM_Mass() { return fGEM_Mass; }

        std::vector<G4float> &Get_GEM_KineticEnergy() { return fGEM_KineticEnergy; }

        std::vector<G4float> &Get_GEM_Theta() { return fGEM_Theta; }

        std::vector<G4float> &Get_GEM_Phi() { return fGEM_Phi; }


        ///////// СТАРТОВЫЙ ДЕТЕКТОР (ОПТИЧЕСКИЙ) СЦИНТИЛЛЯТОР

        std::vector<G4int> &GetTrackIDPlasticSCINT() { return fPlastic_SCINTTrackID; }

        std::vector<G4float> &GetPlasticSCINTEdep() { return fPlastic_SCINT_Edep; }

        std::vector<G4float> &GetPlasticSCINTLO() { return fPlastic_SCINT_LO; }

        std::vector<G4float> &GetPlasticSCINTA1() { return fPlastic_SCINT_A1; }

        std::vector<G4float> &GetPlasticSCINTA2() { return fPlastic_SCINT_A2; }

        std::vector<G4float> &GetPlasticSCINTT1() { return fPlastic_SCINT_T1; }

        std::vector<G4float> &GetPlasticSCINTT2(G4int nsys = 1) { return fPlastic_SCINT_T2; }

        std::vector<G4float> &GetPlasticSCINTTrackLength() { return fPlastic_SCINT_TrackLength; }

        std::vector<G4float> &GetPlasticSCINTToF() { return fPlastic_SCINT_ToF; }

        std::vector<G4float> &GetPlasticSCINTPos(G4int index = 1)
        {
            if (index == 1)
                return fPlastic_SCINT_XPos;
            if (index == 2)
                return fPlastic_SCINT_YPos;
            if (index == 3)
                return fPlastic_SCINT_ZPos;
            return fPlastic_SCINT_XPos;
        }

        std::vector<G4float> &GetPlasticSCINTGlobalPos(G4int index = 1)
        {
            if (index == 1)
                return fPlastic_SCINT_global_XPos;
            if (index == 2)
                return fPlastic_SCINT_global_YPos;
            if (index == 3)
                return fPlastic_SCINT_global_ZPos;
            return fPlastic_SCINT_global_XPos;
        }

        std::vector<G4float> &GetPlasticSCINTAngle(G4int index = 1)
        {
            if (index == 1)
                return fPlastic_SCINT_Theta;
            if (index == 2)
                return fPlastic_SCINT_Phi;
            return fPlastic_SCINT_Theta;
        }

        std::vector<G4float> &GetPlasticSCINTAngleGlob(G4int index = 1)
        {
            if (index == 1)
                return fPlastic_SCINT_ThetaGlob;
            if (index == 2)
                return fPlastic_SCINT_PhiGlob;
            return fPlastic_SCINT_ThetaGlob;
        }

        std::vector<G4int> &GetPlasticSCINTPhotonNumber() { return fPlastic_SCINT_PhotonNumber; }

        std::vector<G4int> &GetPlasticSCINTPhotonNumberScintil() { return fPlastic_SCINT_PhotonNumberScintil; }

        std::vector<G4int> &GetPlasticSCINTPhotonNumberCherenkov() { return fPlastic_SCINT_PhotonNumberCherenkov; }


        // void AddLightGuidePhotonNumberCherenkov(G4int id) {
        //      fLight_Guide_PhotonNumberCherenkov.at(id) +=1;
        //  }

        ////////////////

        // PMT

        std::vector<G4float> &GetPMTToF() { return fPMT_ToF; }
        std::vector<G4float> &GetPMTToFN(G4int i)
        {
            if (i == 1)
                return fPMT_ToF1N;
            if (i == 2)
                return fPMT_ToF2N;
            if (i == 3)
                return fPMT_ToF3N;
            if (i == 4)
                return fPMT_ToF4N;
            if (i == 5)
                return fPMT_ToF5N;
            //  return fPMT_ToF1N;
            //  return fPMT_ToFN.at(i);
            // return fPMT_ToFN[i];

            return fPMT_ToF1N;
        } // по N-фотоэлектрону

        std::vector<G4float> &GetPMTLength() { return fPMT_TrackLength; }

        std::vector<G4int> &GetPMTNPhoton() { return fPMT_PhotonNumber; }
        std::vector<G4int> &GetPMTNPhotonScintil() { return fPMT_PhotonNumberScintil; }
        std::vector<G4int> &GetPMTNPhotonCherenkov() { return fPMT_PhotonNumberCherenkov; }

        std::vector<G4int> &GetLightGuidePhotonNumberCherenkov() { return fLight_Guide_PhotonNumberCherenkov; }

        // PMT TRIG

        // std::vector<G4float> &GetPMT_TRIG_ToF() { return fPMT_TRIG_ToF; }
        // std::vector<G4float> &GetPMT_TRIG_ToFN(G4int i) {
        //     if (i==1) return fPMT_TRIG_ToF1N;
        //     if (i==2) return fPMT_TRIG_ToF2N;
        //
        //     //  return fPMT_TRIG_ToF1N;
        //     //  return fPMT_TRIG_ToFN.at(i);
        //     // return fPMT_TRIG_ToFN[i];
        //
        //     return fPMT_TRIG_ToF1N;
        // } // по N-фотоэлектрону
        //
        // std::vector<G4float> &GetPMT_TRIG_Length() { return fPMT_TRIG_TrackLength; }
        //
        // std::vector<G4int> &GetPMT_TRIG_NPhoton() { return fPMT_TRIG_PhotonNumber; }
        // std::vector<G4int> &GetPMT_TRIG_NPhotonScintil() { return fPMT_TRIG_PhotonNumberScintil; }
        // std::vector<G4int> &GetPMT_TRIG_NPhotonCherenkov() { return fPMT_TRIG_PhotonNumberCherenkov; }


        // SiPM

        std::vector<G4float> &GetSiPMToF() { return fSiPM_ToF; }
        std::vector<G4float> &GetSiPMToFN(G4int i)
        {
            if (i == 1)
                return fSiPM_ToF1N;
            if (i == 2)
                return fSiPM_ToF2N;
            if (i == 3)
                return fSiPM_ToF3N;
            if (i == 4)
                return fSiPM_ToF4N;
            if (i == 5)
                return fSiPM_ToF5N;
            if (i == 6)
                return fSiPM_ToF6N;
            return fSiPM_ToF1N;
            // return fSiPM_ToFN.at(i);
        } // по N-фотоэлектрону

        std::vector<G4float> &GetSiPMLength() { return fSiPM_TrackLength; }

        std::vector<G4int> &GetSiPMNPhoton() { return fSiPM_PhotonNumber; }
        std::vector<G4int> &GetSiPMNPhotonScintil() { return fSiPM_PhotonNumberScintil; }
        std::vector<G4int> &GetSiPMNPhotonCherenkov() { return fSiPM_PhotonNumberCherenkov; }

        // SiPM group

        std::vector<G4float> &GetSiPMgroupToF() { return fSiPMgroup_ToF; }
        std::vector<G4float> &GetSiPMgroupToFN(G4int i)
        {
            if (i == 1)
                return fSiPMgroup_ToF1N;
            if (i == 2)
                return fSiPMgroup_ToF2N;
            if (i == 3)
                return fSiPMgroup_ToF3N;
            if (i == 4)
                return fSiPMgroup_ToF4N;
            if (i == 5)
                return fSiPMgroup_ToF5N;
            if (i == 6)
                return fSiPMgroup_ToF6N;
            return fSiPMgroup_ToF1N;
            //  return fSiPMgroup_ToFN.at(i);
        } // по N-фотоэлектрону

        std::vector<G4float> &GetSiPMgroupLength() { return fSiPMgroup_TrackLength; }

        std::vector<G4int> &GetSiPMgroupNPhoton() { return fSiPMgroup_PhotonNumber; }
        std::vector<G4int> &GetSiPMgroupNPhotonScintil() { return fSiPMgroup_PhotonNumberScintil; }
        std::vector<G4int> &GetSiPMgroupNPhotonCherenkov() { return fSiPMgroup_PhotonNumberCherenkov; }


        ////////////////


        ///

        std::vector<G4float> &GetVertexXYZ(G4int index = 1) {
            if (index == 1) return vertex_x_vector;
            if (index == 2) return vertex_y_vector;
            if (index == 3) return vertex_z_vector;
            return vertex_x_vector;
        }

        std::vector<G4float> &GetVertexIndex() { return vertex_index_vector; }

        std::vector<G4float> &GetVertexEnergy() { return vertex_energy_vector; }

        std::vector<G4float> &GetVertexMomentum() { return vertex_momentum_vector; }
        std::vector<G4float> &GetVertexMass() { return vertex_mass_vector; }
        std::vector<G4float> &GetVertexTheta() { return vertex_theta_vector; }
        std::vector<G4float> &GetVertexPhi() { return vertex_phi_vector; }


    private:
        G4int fEventID = 0;

        GEMHitsCollection *GetHitsCollection_GEM(G4int hcID, const G4Event *event) const;

        StartTimeDetector::ScintHitsCollection *GetHitsCollection_Scint(G4int hcID, const G4Event *event) const;
        StartTimeDetector::PMTHitsCollection *GetHitsCollection_PMT(G4int hcID, const G4Event *event) const;
        StartTimeDetector::PMTHitsCollection *GetHitsCollection_PMT_TRIG(G4int hcID, const G4Event *event) const;
        StartTimeDetector::SiPMHitsCollection *GetHitsCollection_SiPM(G4int hcID, const G4Event *event) const;

        G4bool flaq_is_trig_tof_fat1[6 + 1] = {true, true, true, true, true, true, true};
        G4bool flaq_is_trig_tof_fat2[8 + 1] = {true, true, true, true, true, true, true, true, true};

        G4bool flaq_is_trig_tof_thin1[2 + 1] = {true, true, true};
        G4bool flaq_is_trig_tof_thin2[2 + 1] = {true, true, true};

        G4bool flaq_is_trig_tof_LQ1[2 + 1] = {true, true, true};
        G4bool flaq_is_trig_tof_LQ2[2 + 1] = {true, true, true};

        G4bool flaq_is_trig_tof_HC1_X[22 + 1] = {true, true, true, true, true, true, true, true, true, true, true, true,
                                                 true, true, true, true, true, true, true, true, true, true, true};
        G4bool flaq_is_trig_tof_HC2_X[22 + 1] = {true, true, true, true, true, true, true, true, true, true, true, true,
                                                 true, true, true, true, true, true, true, true, true, true, true};

        G4bool flaq_is_trig_tof_HC1_Z[22 + 1] = {true, true, true, true, true, true, true, true, true, true, true, true,
                                                 true, true, true, true, true, true, true, true, true, true, true};
        G4bool flaq_is_trig_tof_HC2_Z[22 + 1] = {true, true, true, true, true, true, true, true, true, true, true, true,
                                                 true, true, true, true, true, true, true, true, true, true, true};


        G4bool flaq_is_trig_tof_GEM[fNof_GEM + 1] = {true, true, true, true};


        //   G4bool flaq_is_trig_tof_TRIG[2 + 1] = {true, true, true};
        //   G4bool flaq_is_trig_tof_TRIG_and_PMT[2 + 1] = {true, true, true}; // это для триггерных счетчиков и расчет
        //   фотонов
        G4bool flaq_is_trig_tof_SCINT_START_TIME_DETECTOR[StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR +
                                                          1] = {true, true};
        G4bool flaq_is_trig_tof_PMT[StartTimeDetector::fNof_PMT_START_TIME_DETECTOR + 1] = {true, true};
        G4bool flaq_is_trig_tof_SiPM[StartTimeDetector::fNof_SiPM_START_TIME_DETECTOR + 1] = {true, true, true, true,
                                                                                              true};

        G4double vertex_x, vertex_y, vertex_z;    // vertex position
        G4int vertex_index, vertex_number_event;// number of vertexes (particles)
        G4double vertex_energy, vertex_momentum, vertex_mass;
        G4double vertex_theta, vertex_phi;
        G4double vertex_Pzz;

        G4float Egamma = 0.;
        G4float xx_cell = 0.;
        G4float yy_cell = 0.;
        G4float zz_cell = 0.;

        G4String drawFlag;
        G4int base_code;

        G4bool fForcedrawphotons = false;
        G4bool fForcenophotons = false;

        // FOR GENBOS (нексколько частиц сгенерировано в вершине)
        G4double vertex_Energy_gamma;
        G4int vertex_number_reaction;	// reaction type
        G4int vertex_number_vertex; // number of vertexes (particles)
        G4double X_vertex[VMAX], Y_vertex[VMAX], Z_vertex[VMAX];
        G4double index_vertex[VMAX], energy_vertex[VMAX], theta_vertex[VMAX], phi_vertex[VMAX];

        // methods
        PlasticHitsCollection* GetHitsCollection_Plastic(G4int hcID, const G4Event* event) const;

        HadronCalorimeterHitsCollection* GetHitsCollection_HadronCalorimeter(G4int hcID, const G4Event* event) const;

        void PrintEventStatistics(G4double aplasticEdep, G4double plasticTrackLength) const;

        // energy deposit in calorimeters cells

        // здесь нулевой инедекс [0]  - первая система, первый индекс [1] - вторая система

        // Раньше было так
        //     std::vector<G4double> fPlastic_fat_nsys1Edep{std::vector<G4double>(fNofLayers_plastic_thin_nsys1 + 1, 0.0)};
        //        std::vector<G4double> fPlastic_fat_nsys2Edep{std::vector<G4double>(fNofLayers_plastic_thin_nsys2 + 1, 0.0)};



        std::array<std::vector<G4int>, 2> fPlastic_fatTrackID{
                {std::vector<G4int>(fNofLayers_plastic_fat_nsys1 + 1, -5),
                 std::vector<G4int>(fNofLayers_plastic_fat_nsys2 + 1, -5)}};

        std::array<std::vector<G4float>, 2> fPlastic_fatEdep{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fatLO{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fatA1{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fatA2{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fatT1{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fatT2{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fatTrackLength{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fatToF{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fatXPos{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fatYPos{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fatZPos{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fat_global_XPos{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fat_global_YPos{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fat_global_ZPos{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};

        std::array<std::vector<G4float>, 2> fPlastic_fatTheta{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_fatPhi{
                {std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                    std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)
                }
        };
        std::array<std::vector<G4float>, 2> fPlastic_fatThetaGlob{
            {
                std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)
            }
        };
        std::array<std::vector<G4float>, 2> fPlastic_fatPhiGlob{
            {
                std::vector<G4float>(fNofLayers_plastic_fat_nsys1 + 1, NAN),
                std::vector<G4float>(fNofLayers_plastic_fat_nsys2 + 1, NAN)
            }
        };

        //////////////
        std::array<std::vector<G4int>, 2> fPlastic_thinTrackID{
                {std::vector<G4int>(fNofLayers_plastic_thin_nsys1 + 1, -5),
                 std::vector<G4int>(fNofLayers_plastic_thin_nsys2 + 1, -5)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinEdep{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinLO{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinA1{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinA2{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinT1{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinT2{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinTrackLength{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinToF{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinXPos{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinYPos{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinZPos{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thin_global_XPos{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thin_global_YPos{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thin_global_ZPos{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinTheta{
                {std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_thinPhi{
            {
                std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)
            }
        };
        std::array<std::vector<G4float>, 2> fPlastic_thinThetaGlob{
            {
                std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)
            }
        };
        std::array<std::vector<G4float>, 2> fPlastic_thinPhiGlob{
            {
                std::vector<G4float>(fNofLayers_plastic_thin_nsys1 + 1, NAN),
                std::vector<G4float>(fNofLayers_plastic_thin_nsys2 + 1, NAN)
            }
        };


        //////////////
        std::array<std::vector<G4int>, 2> fPlastic_LQTrackID{
                {std::vector<G4int>(fNofLayers_plastic_LQ_nsys1 + 1, -5),
                 std::vector<G4int>(fNofLayers_plastic_LQ_nsys2 + 1, -5)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_Edep{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_LO{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_A1{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_A2{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_T1{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_T2{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_TrackLength{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_ToF{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_XPos{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_YPos{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_ZPos{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_global_XPos{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_global_YPos{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_global_ZPos{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                 std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_Theta{
                {std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                    std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)
                }
        };
        std::array<std::vector<G4float>, 2> fPlastic_LQ_Phi{
            {
                std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)
            }
        };
        std::array<std::vector<G4float>, 2> fPlastic_LQ_ThetaGlob{
            {
                std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fPlastic_LQ_PhiGlob{
            {
                std::vector<G4float>(fNofLayers_plastic_LQ_nsys1 + 1, NAN),
                std::vector<G4float>(fNofLayers_plastic_LQ_nsys2 + 1, NAN)
            }
        };
        ////// Для Адронного Калориметра

         std::array<std::vector<G4int>, 2> fHCX_TrackID{
            {std::vector<G4int>(N_HCX + 1, -5), std::vector<G4int>(N_HCX + 1, -5)}
        };
        std::array<std::vector<G4int>, 2> fHCX_N{
            // число сработавших стрипов [число срабатываний] [0] - по всем
            {std::vector<G4int>(N_HCX + 1, 0), std::vector<G4int>(N_HCX + 1, 0)}
        };
        std::array<std::vector<G4int>, 2> fHCX_NSum{
            // число сработавших стрипов в колнне [номер колонны] [0] - по всем
            {std::vector<G4int>(NX_BARS + 1, 0), std::vector<G4int>(NX_BARS + 1, 0)}
        };

        std::array<std::vector<G4int>, 2> fHCX_NSum2{
            // число сработавших колонн
            std::vector<G4int>(1, 0), std::vector<G4int>(1, 0)
        };

        std::array<std::vector<G4int>, 2> fHCX_AL{
            {std::vector<G4int>(N_HCX + 1, -5), std::vector<G4int>(N_HCX + 1, -5)}
        };

        std::array<std::vector<G4float>, 2> fHCX_Edep{
                {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCX_LO{
                {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCX_A1{
                {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCX_A2{
                {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCX_T1{
                {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCX_T2{
                {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCX_TrackLength{
            {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fHCX_ToF{
            {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}
        };


        std::array<std::vector<G4float>, 2> fHCX_EdepSum{
            {std::vector<G4float>(NX_BARS + 1, 0.0), std::vector<G4float>(NX_BARS + 1, 0.0)}
        };
        std::array<std::vector<G4float>, 2> fHCX_LOSum{
            {std::vector<G4float>(NX_BARS + 1, 0.0), std::vector<G4float>(NX_BARS + 1, 0.0)}
        }; // здесь нужно заполнять нулями
        std::array<std::vector<G4float>, 2> fHCX_A1Sum{
            {std::vector<G4float>(NX_BARS + 1, 0.0), std::vector<G4float>(NX_BARS + 1, 0.0)}
        };
        std::array<std::vector<G4float>, 2> fHCX_A2Sum{
            {std::vector<G4float>(NX_BARS + 1, 0.0), std::vector<G4float>(NX_BARS + 1, 0.0)}
        };
        std::array<std::vector<G4float>, 2> fHCX_T1Sum{
            {std::vector<G4float>(NX_BARS + 1, 0.0), std::vector<G4float>(NX_BARS + 1, 0.0)}
        };
        std::array<std::vector<G4float>, 2> fHCX_T2Sum{
            {std::vector<G4float>(NX_BARS + 1, 0.0), std::vector<G4float>(NX_BARS + 1, 0.0)}
        };
        std::array<std::vector<G4float>, 2> fHCX_TrackLengthSum{
            {std::vector<G4float>(NX_BARS + 1, 0.0), std::vector<G4float>(NX_BARS + 1, 0.0)}
        };
        std::array<std::vector<G4float>, 2> fHCX_ToFSum{
            {std::vector<G4float>(NX_BARS + 1, 0.0), std::vector<G4float>(NX_BARS + 1, 0.0)}};


        std::array<std::vector<G4float>, 2> fHCX_XPos{
                {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCX_YPos{
            {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fHCX_ZPos{
            {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fHCX_global_XPos{
            {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fHCX_global_YPos{
            {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fHCX_global_ZPos{
            {std::vector<G4float>(N_HCX + 1, NAN), std::vector<G4float>(N_HCX + 1, NAN)}
        };


         std::array<std::vector<G4int>, 2> fHCZ_TrackID{
            {std::vector<G4int>(N_HCX + 1, -5), std::vector<G4int>(N_HCX + 1, -5)}
        };
        std::array<std::vector<G4int>, 2> fHCZ_N{
            {std::vector<G4int>(N_HCZ + 1, NAN), std::vector<G4int>(N_HCZ + 1, NAN)}
        };
        std::array<std::vector<G4int>, 2> fHCZ_NSum{
            {std::vector<G4int>(NZ_BARS + 1, NAN), std::vector<G4int>(NZ_BARS + 1, NAN)}
        };

        std::array<std::vector<G4int>, 2> fHCZ_NSum2{
            // число сработавших колонн
            std::vector<G4int>(1,NAN), std::vector<G4int>(1,NAN)
        };

        std::array<std::vector<G4int>, 2> fHCZ_AL{
            {std::vector<G4int>(N_HCZ + 1, -5), std::vector<G4int>(N_HCZ + 1, -5)}};

        std::array<std::vector<G4float>, 2> fHCZ_Edep{
                {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCZ_LO{
                {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCZ_A1{
                {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCZ_A2{
                {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCZ_T1{
                {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCZ_T2{
                {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fHCZ_TrackLength{
            {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fHCZ_ToF{
            {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}
        };

        std::array<std::vector<G4float>, 2> fHCZ_EdepSum{
            {std::vector<G4float>(NZ_BARS + 1, 0.0), std::vector<G4float>(NZ_BARS + 1, 0.0)}
        };
        std::array<std::vector<G4float>, 2> fHCZ_LOSum{
            {std::vector<G4float>(NZ_BARS + 1, 0.0), std::vector<G4float>(NZ_BARS + 1, 0.0)}
        }; // здесь нужно заполнять нулями
        std::array<std::vector<G4float>, 2> fHCZ_A1Sum{
            {std::vector<G4float>(NZ_BARS + 1, 0.0), std::vector<G4float>(NZ_BARS + 1, 0.0)}
        };
        std::array<std::vector<G4float>, 2> fHCZ_A2Sum{
            {std::vector<G4float>(NZ_BARS + 1, 0.0), std::vector<G4float>(NZ_BARS + 1, 0.0)}
        };
        std::array<std::vector<G4float>, 2> fHCZ_T1Sum{
            {std::vector<G4float>(NZ_BARS + 1, 0.0), std::vector<G4float>(NZ_BARS + 1, 0.0)}
        };
        std::array<std::vector<G4float>, 2> fHCZ_T2Sum{
            {std::vector<G4float>(NZ_BARS + 1, 0.0), std::vector<G4float>(NZ_BARS + 1, 0.0)}
        };
        std::array<std::vector<G4float>, 2> fHCZ_TrackLengthSum{
            {std::vector<G4float>(NZ_BARS + 1, 0.0), std::vector<G4float>(NZ_BARS + 1, 0.0)}
        };
        std::array<std::vector<G4float>, 2> fHCZ_ToFSum{
            {std::vector<G4float>(NZ_BARS + 1, 0.0), std::vector<G4float>(NZ_BARS + 1, 0.0)}};

        std::array<std::vector<G4float>, 2> fHCZ_XPos{
            {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fHCZ_YPos{
            {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fHCZ_ZPos{
            {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fHCZ_global_XPos{
            {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fHCZ_global_YPos{
            {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fHCZ_global_ZPos{
            {std::vector<G4float>(N_HCZ + 1, NAN), std::vector<G4float>(N_HCZ + 1, NAN)}
        };

        ///////

        // Для дрейфовых (трековых) камер

         std::array<std::vector<G4int>, 2> fWa_TrackID{
            {std::vector<G4int>(NW1_WRS + 1, -5), std::vector<G4int>(NW1_WRS + 1, -5)}
        };
        std::array<std::vector<G4int>, 2> fWa_N{
            {std::vector<G4int>(NW1_WRS + 1, NAN), std::vector<G4int>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWa_Edep{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWa_Mass{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWa_KineticEnergy{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWa_Theta{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWa_Phi{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWa_XPos{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWa_YPos{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWa_ZPos{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWa_RPos{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWa_global_XPos{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWa_global_YPos{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWa_global_ZPos{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        //////

        std::array<std::vector<G4int>, 2> fWb_TrackID{
            {std::vector<G4int>(NW2_WRS + 1, -5), std::vector<G4int>(NW2_WRS + 1, -5)}
        };
        std::array<std::vector<G4int>, 2> fWb_N{
            {std::vector<G4int>(NW2_WRS + 1, NAN), std::vector<G4int>(NW2_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWb_Edep{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWb_Mass{
            {std::vector<G4float>(NW2_WRS + 1, NAN), std::vector<G4float>(NW2_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWb_KineticEnergy{
            {std::vector<G4float>(NW2_WRS + 1, NAN), std::vector<G4float>(NW2_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWb_Theta{
            {std::vector<G4float>(NW2_WRS + 1, NAN), std::vector<G4float>(NW2_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWb_Phi{
            {std::vector<G4float>(NW2_WRS + 1, NAN), std::vector<G4float>(NW2_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWb_XPos{
            {std::vector<G4float>(NW2_WRS + 1, NAN), std::vector<G4float>(NW2_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWb_YPos{
            {std::vector<G4float>(NW2_WRS + 1, NAN), std::vector<G4float>(NW2_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWb_ZPos{
            {std::vector<G4float>(NW2_WRS + 1, NAN), std::vector<G4float>(NW2_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWb_RPos{
            {std::vector<G4float>(NW2_WRS + 1, NAN), std::vector<G4float>(NW2_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWb_global_XPos{
            {std::vector<G4float>(NW2_WRS + 1, NAN), std::vector<G4float>(NW2_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWb_global_YPos{
            {std::vector<G4float>(NW2_WRS + 1, NAN), std::vector<G4float>(NW2_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWb_global_ZPos{
            {std::vector<G4float>(NW2_WRS + 1, NAN), std::vector<G4float>(NW2_WRS + 1, NAN)}
        };
        /////
        std::array<std::vector<G4int>, 2> fWc_TrackID{
            {std::vector<G4int>(NW3_WRS + 1, -5), std::vector<G4int>(NW3_WRS + 1, -5)}
        };
        std::array<std::vector<G4int>, 2> fWc_N{
            {std::vector<G4int>(NW3_WRS + 1, NAN), std::vector<G4int>(NW3_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWc_Edep{
            {std::vector<G4float>(NW1_WRS + 1, NAN), std::vector<G4float>(NW1_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWc_Mass{
            {std::vector<G4float>(NW3_WRS + 1, NAN), std::vector<G4float>(NW3_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWc_KineticEnergy{
            {std::vector<G4float>(NW3_WRS + 1, NAN), std::vector<G4float>(NW3_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWc_Theta{
            {std::vector<G4float>(NW3_WRS + 1, NAN), std::vector<G4float>(NW3_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWc_Phi{
            {std::vector<G4float>(NW3_WRS + 1, NAN), std::vector<G4float>(NW3_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWc_XPos{
            {std::vector<G4float>(NW3_WRS + 1, NAN), std::vector<G4float>(NW3_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWc_YPos{
            {std::vector<G4float>(NW3_WRS + 1, NAN), std::vector<G4float>(NW3_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWc_ZPos{
            {std::vector<G4float>(NW3_WRS + 1, NAN), std::vector<G4float>(NW3_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWc_RPos{
            {std::vector<G4float>(NW3_WRS + 1, NAN), std::vector<G4float>(NW3_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWc_global_XPos{
            {std::vector<G4float>(NW3_WRS + 1, NAN), std::vector<G4float>(NW3_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWc_global_YPos{
            {std::vector<G4float>(NW3_WRS + 1, NAN), std::vector<G4float>(NW3_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fWc_global_ZPos{
            {std::vector<G4float>(NW3_WRS + 1, NAN), std::vector<G4float>(NW3_WRS + 1, NAN)}
        };

        // Для вершинных камер

        std::array<std::vector<G4int>, 2> fVC_TrackID{
            {std::vector<G4int>(NVC_WRS + 1, -5), std::vector<G4int>(NVC_WRS + 1, -5)}
        };
        std::array<std::vector<G4int>, 2> fVC_N{
            {std::vector<G4int>(NVC_WRS + 1, 0), std::vector<G4int>(NVC_WRS + 1, 0)}};
        std::array<std::vector<G4float>, 2> fVC_Mass{
                {std::vector<G4float>(NVC_WRS + 1, NAN), std::vector<G4float>(NVC_WRS + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fVC_KineticEnergy{
                {std::vector<G4float>(NVC_WRS + 1, NAN), std::vector<G4float>(NVC_WRS + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fVC_Theta{
                {std::vector<G4float>(NVC_WRS + 1, NAN), std::vector<G4float>(NVC_WRS + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fVC_Phi{
                {std::vector<G4float>(NVC_WRS + 1, NAN), std::vector<G4float>(NVC_WRS + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fVC_XPos{
                {std::vector<G4float>(NVC_WRS + 1, NAN), std::vector<G4float>(NVC_WRS + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fVC_YPos{
                {std::vector<G4float>(NVC_WRS + 1, NAN), std::vector<G4float>(NVC_WRS + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fVC_ZPos{
            {std::vector<G4float>(NVC_WRS + 1, NAN), std::vector<G4float>(NVC_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fVC_RPos{
            {std::vector<G4float>(NVC_WRS + 1, NAN), std::vector<G4float>(NVC_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fVC_global_XPos{
            {std::vector<G4float>(NVC_WRS + 1, NAN), std::vector<G4float>(NVC_WRS + 1, NAN)}
        };
        std::array<std::vector<G4float>, 2> fVC_global_YPos{
            {std::vector<G4float>(NVC_WRS + 1, NAN), std::vector<G4float>(NVC_WRS + 1, NAN)}};
        std::array<std::vector<G4float>, 2> fVC_global_ZPos{
                {std::vector<G4float>(NVC_WRS + 1, NAN), std::vector<G4float>(NVC_WRS + 1, NAN)}};

        // для GEM

        G4int NGEM = fNof_GEM;

        std::vector<G4int> fGEM_TrackID{std::vector<G4int>(NGEM + 1, -5)};
        std::vector<G4int> fGEM_N{std::vector<G4int>(NGEM + 1, 0)};
        std::vector<G4float> fGEM_Edep{std::vector<G4float>(NGEM + 1, 0.)};
        std::vector<G4float> fGEM_Mass{std::vector<G4float>(NGEM + 1, 1e9)};
        std::vector<G4float> fGEM_KineticEnergy{std::vector<G4float>(NGEM + 1, 1e9)};
        std::vector<G4float> fGEM_Theta{std::vector<G4float>(NGEM + 1, 1e9)};
        std::vector<G4float> fGEM_Phi{std::vector<G4float>(NGEM + 1, 1e9)};
        std::vector<G4float> fGEM_XPos{std::vector<G4float>(NGEM + 1, 1e9)};
        std::vector<G4float> fGEM_YPos{std::vector<G4float>(NGEM + 1, 1e9)};
        std::vector<G4float> fGEM_ZPos{std::vector<G4float>(NGEM + 1, 1e9)};
        std::vector<G4float> fGEM_RPos{std::vector<G4float>(NGEM + 1, 1e9)};

        std::vector<G4float> fGEM_global_XPos{std::vector<G4float>(NGEM + 1, 1e9)};
        std::vector<G4float> fGEM_global_YPos{std::vector<G4float>(NGEM + 1, 1e9)};
        std::vector<G4float> fGEM_global_ZPos{std::vector<G4float>(NGEM + 1, 1e9)};

        ////////

        //////////////


        std::vector<G4int> fPlastic_SCINTTrackID{
            std::vector<G4int>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, -5)};
        std::vector<G4float> fPlastic_SCINT_Edep{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 0.)};
        std::vector<G4float> fPlastic_SCINT_LO{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 0.)};
        std::vector<G4float> fPlastic_SCINT_A1{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 0.)};
        std::vector<G4float> fPlastic_SCINT_A2{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 0.)};
        std::vector<G4float> fPlastic_SCINT_T1{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 0.)};
        std::vector<G4float> fPlastic_SCINT_T2{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 0.)};
        std::vector<G4float> fPlastic_SCINT_TrackLength{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 0.)};
        std::vector<G4float> fPlastic_SCINT_ToF{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 0.)};
        std::vector<G4float> fPlastic_SCINT_XPos{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 1e9)};
        std::vector<G4float> fPlastic_SCINT_YPos{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 1e9)};
        std::vector<G4float> fPlastic_SCINT_ZPos{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 1e9)};
        std::vector<G4float> fPlastic_SCINT_global_XPos{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 1e9)};
        std::vector<G4float> fPlastic_SCINT_global_YPos{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 1e9)};
        std::vector<G4float> fPlastic_SCINT_global_ZPos{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 1e9)};
        std::vector<G4float> fPlastic_SCINT_Theta{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 1e9)};
        std::vector<G4float> fPlastic_SCINT_Phi{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 1e9)};
        std::vector<G4float> fPlastic_SCINT_ThetaGlob{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 1e9)};
        std::vector<G4float> fPlastic_SCINT_PhiGlob{
            std::vector<G4float>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 1e9)};
        std::vector<G4int> fPlastic_SCINT_PhotonNumber{
            std::vector<G4int>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 0)};
        std::vector<G4int> fPlastic_SCINT_PhotonNumberScintil{
            std::vector<G4int>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 0)};
        std::vector<G4int> fPlastic_SCINT_PhotonNumberCherenkov{
            std::vector<G4int>(StartTimeDetector::fNof_plastic_SCINT_START_TIME_DETECTOR + 1, 0)};


        /////////////
        // PMT
        const G4int fNof_SiPMgroup_phe = 1000;

        std::vector<G4float> fPMT_ToF{std::vector<G4float>(StartTimeDetector::fNof_PMT_START_TIME_DETECTOR + 1, 0.)};
        // std::vector<std::vector<G4float>> fPMT_ToFN{ fNof_PMT + 1,{std::vector<G4float>(fNof_SiPMgroup_phe + 1,
        // 1e9)}};
        std::vector<G4float> fPMT_ToF1N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fPMT_ToF2N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fPMT_ToF3N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fPMT_ToF4N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fPMT_ToF5N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fPMT_TrackLength{
            std::vector<G4float>(StartTimeDetector::fNof_PMT_START_TIME_DETECTOR + 1, 0.)};
        std::vector<G4int> fPMT_PhotonNumber{
            std::vector<G4int>(StartTimeDetector::fNof_PMT_START_TIME_DETECTOR + 1, 0)};
        std::vector<G4int> fPMT_PhotonNumberScintil{
            std::vector<G4int>(StartTimeDetector::fNof_PMT_START_TIME_DETECTOR + 1, 0)};
        std::vector<G4int> fPMT_PhotonNumberCherenkov{
            std::vector<G4int>(StartTimeDetector::fNof_PMT_START_TIME_DETECTOR + 1, 0)};

        std::vector<G4int> fLight_Guide_PhotonNumberCherenkov{
            std::vector<G4int>(StartTimeDetector::fNof_PMT_START_TIME_DETECTOR + 1, 0)};

        // SiPM


        std::vector<G4float> fSiPM_ToF{std::vector<G4float>(StartTimeDetector::fNof_SiPM_START_TIME_DETECTOR + 1, 0.)};
        // std::vector<G4float> fSiPM_ToFN{std::vector<G4float>(StartTimeDetector::fNof_SiPM_START_TIME_DETECTOR + 1,
        // 0.)};

        std::vector<std::vector<G4float>> fSiPM_ToFN{StartTimeDetector::fNof_SiPM_START_TIME_DETECTOR + 1,
                                                     {std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)}};
        std::vector<G4float> fSiPM_ToF1N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fSiPM_ToF2N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fSiPM_ToF3N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fSiPM_ToF4N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fSiPM_ToF5N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fSiPM_ToF6N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};


        std::vector<G4float> fSiPM_TrackLength{
            std::vector<G4float>(StartTimeDetector::fNof_SiPM_START_TIME_DETECTOR + 1, 0.)};
        std::vector<G4int> fSiPM_PhotonNumber{
            std::vector<G4int>(StartTimeDetector::fNof_SiPM_START_TIME_DETECTOR + 1, 0)};
        std::vector<G4int> fSiPM_PhotonNumberScintil{
            std::vector<G4int>(StartTimeDetector::fNof_SiPM_START_TIME_DETECTOR + 1, 0)};
        std::vector<G4int> fSiPM_PhotonNumberCherenkov{
            std::vector<G4int>(StartTimeDetector::fNof_SiPM_START_TIME_DETECTOR + 1, 0)};

        // SiPM объединение в группы по 4

        //  G4int fNof_SiPMgroup = 8;


        std::vector<G4float> fSiPMgroup_ToF{
            std::vector<G4float>(StartTimeDetector::fNof_SiPMgroup_START_TIME_DETECTOR + 1, 1e9)};
        // std::vector<std::vector<G4float>> fSiPMgroup_ToFN{std::vector<G4float>(fNof_SiPMgroup + 1, 1e9)};
        // std::vector<G4float> fSiPMgroup_ToFN{std::vector<std::vector<G4float>(fNof_SiPMgroup + 1, 1e9)>};
        std::vector<G4float> fSiPMgroup_ToF1N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fSiPMgroup_ToF2N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fSiPMgroup_ToF3N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fSiPMgroup_ToF4N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fSiPMgroup_ToF5N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        std::vector<G4float> fSiPMgroup_ToF6N{std::vector<G4float>(fNof_SiPMgroup_phe + 1, 1e9)};
        //  std::vector<std::vector<G4float>> fSiPMgroup_ToFN{ StartTimeDetector::fNof_SiPMgroup_START_TIME_DETECTOR +
        //  1,{std::vector<G4float>(fNof_SiPMgroup_phe, 1e9)}};
        std::vector<G4float> fSiPMgroup_TrackLength{
            std::vector<G4float>(StartTimeDetector::fNof_SiPMgroup_START_TIME_DETECTOR + 1, 0.)};
        std::vector<G4int> fSiPMgroup_PhotonNumber{
            std::vector<G4int>(StartTimeDetector::fNof_SiPMgroup_START_TIME_DETECTOR + 1, 0)};
        std::vector<G4int> fSiPMgroup_PhotonNumberScintil{
            std::vector<G4int>(StartTimeDetector::fNof_SiPMgroup_START_TIME_DETECTOR + 1, 0)};
        std::vector<G4int> fSiPMgroup_PhotonNumberCherenkov{
            std::vector<G4int>(StartTimeDetector::fNof_SiPMgroup_START_TIME_DETECTOR + 1, 0)};


        // Для GENBOS через индекс вершины

        std::vector<G4float> vertex_x_vector{std::vector<G4float>(VMAX, NAN)};
        std::vector<G4float> vertex_y_vector{std::vector<G4float>(VMAX, NAN)};
        std::vector<G4float> vertex_z_vector{std::vector<G4float>(VMAX, NAN)};
        std::vector<G4float> vertex_index_vector{std::vector<G4float>(VMAX, NAN)};
        std::vector<G4float> vertex_energy_vector{std::vector<G4float>(VMAX, NAN)};
        std::vector<G4float> vertex_momentum_vector{std::vector<G4float>(VMAX, NAN)};
        std::vector<G4float> vertex_mass_vector{std::vector<G4float>(VMAX, NAN)};
        std::vector<G4float> vertex_theta_vector{std::vector<G4float>(VMAX, NAN)};
        std::vector<G4float> vertex_phi_vector{std::vector<G4float>(VMAX, NAN)};

 
        // data members

        G4int fplastic_fat_nsys1HCID = -1;
        G4int fplastic_fat_nsys2HCID = -1;
        G4int fplastic_thin_nsys1HCID = -1;
        G4int fplastic_thin_nsys2HCID = -1;
        G4int fplastic_LQ_nsys1HCID = -1;
        G4int fplastic_LQ_nsys2HCID = -1;


        G4int fHadronCalorimeter_nsys1HCID = -1;
        G4int fHadronCalorimeter_nsys2HCID = -1;

        G4int fW_Chamber_nsys1HCID = -1; // проволочные (трековые) камеры
        G4int fW_Chamber_nsys2HCID = -1;
        G4int fV_Chamber_nsys1HCID = -1; // вершинные камеры
        G4int fV_Chamber_nsys2HCID = -1;


        G4int fSiPMsAboveThreshold = 0;
        G4int fPMTAboveThreshold = 0;

        G4int fGEMCollID = -1;
        //  G4int fTrigCountCollID = -1;
        //  G4int fTrigCount_and_PMTCollID = -1;
        G4int fScintStartTimeDetectorCollID = -1;
        G4int fSiPMCollID = -1;
        G4int fPMTCollID = -1;
        G4int fLightGuideCollID = -1;
        G4int fWLSsipmCollID = -1;

        G4int fVerbose = 0;

        G4int fSiPMThreshold = 1;
        G4int fPMTThreshold = 1;
    };


} // namespace Cosmic

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif


