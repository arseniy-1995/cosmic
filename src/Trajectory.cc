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
/// \file optical//src/Trajectory.cc
/// \brief Implementation of the Trajectory class
//
//
#include "Trajectory.hh"

#include "G4Circle.hh"
#include "G4Colour.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleTypes.hh"
#include "G4Polyline.hh"
#include "G4Polymarker.hh"
#include "G4ThreeVector.hh"
#include "G4Trajectory.hh"
#include "G4TrajectoryPoint.hh"
#include "G4VVisManager.hh"
#include "G4VisAttributes.hh"

#include "Constants.hh"

namespace Cosmic
{
    G4ThreadLocal G4Allocator<Trajectory> *TrajectoryAllocator = nullptr;

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    // Trajectory::Trajectory()
    //         : G4Trajectory(), fWls(false), fDrawit(false), fForceNoDraw(false), fForceDraw(false) {
    //     fParticleDefinition = nullptr;
    // }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    Trajectory::Trajectory(const G4Track *aTrack) : G4Trajectory(aTrack), fWls(false), fDrawit(false)
    {
        fParticleDefinition = aTrack->GetDefinition();
    }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    Trajectory::Trajectory(Trajectory &right) : G4Trajectory(right), fWls(right.fWls), fDrawit(right.fDrawit)
    {
        fParticleDefinition = right.fParticleDefinition;
    }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    // Trajectory::~Trajectory() {}

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    void Trajectory::DrawTrajectory() const
    {
        // Taken from G4VTrajectory and modified to select colours based on particle
        // type and to selectively eliminate drawing of certain trajectories.

        if (!fForceDraw && (!fDrawit || fForceNoDraw))
        {
            return;
        }
        G4VVisManager *pVVisManager = G4VVisManager::GetConcreteInstance();
        if (!pVVisManager)
        {
            return;
        }
        const G4double markerSize = 0.05;
        G4bool lineRequired = true;
        G4bool markersRequired = true;

        G4Polyline trajectoryLine;
        G4Polymarker stepPoints;
        G4Polymarker auxiliaryPoints;

        for (G4int i = 0; i < GetPointEntries(); ++i)
        {
            G4VTrajectoryPoint *aTrajectoryPoint = GetPoint(i);
            const std::vector<G4ThreeVector> *auxiliaries = aTrajectoryPoint->GetAuxiliaryPoints();
            if (auxiliaries)
            {
                for (size_t iAux = 0; iAux < auxiliaries->size(); ++iAux)
                {
                    const G4ThreeVector pos((*auxiliaries)[iAux]);
                    if (lineRequired)
                    {
                        trajectoryLine.push_back(pos);
                    }
                    if (markersRequired)
                    {
                        auxiliaryPoints.push_back(pos);
                    }
                }
            }
            const G4ThreeVector pos(aTrajectoryPoint->GetPosition());
            if (lineRequired)
            {
                trajectoryLine.push_back(pos);
            }
            if (markersRequired)
            {
                stepPoints.push_back(pos);
            }
        }

        if (lineRequired)
        {
            G4Colour colour;

            if (fParticleDefinition == G4OpticalPhoton::OpticalPhotonDefinition())
            {
                if (fWls) // WLS photons are red
                    colour = G4Colour(1., 0., 0.);
                else
                { // Scintillation and Cerenkov photons are green
                    colour = G4Colour(0., 1., 0.);
                    if (fDrawit_noeff)
                        colour = G4Colour(1., 1., 0.); // другой цвет для незарегистрированых
                }
            }
            else // All other particles are blue
            {
                colour = G4Colour(0., 0., 1.);
                if (fParticleDefinition->GetPDGCharge() > 0.)
                {
                    // colour = G4Colour(1., 0., 0.);
                    colour = G4Colour(0.0, 0.0, 1.0);
                }
                if (fParticleDefinition->GetPDGCharge() == 0.)
                {
                    // colour = G4Colour(1., 1., 0.5);
                    // colour = G4Colour(1.0, 0.0, 0.0);
                    colour = G4Colour(0.0, 1.0, 0.0);
                }
                if (fParticleDefinition->GetPDGCharge() < 0.)
                {
                    // colour = G4Colour(0., 0., 1.);
                    // colour = G4Colour(0.0, 1.0, 0.0);
                    colour = G4Colour(1.0, 0.0, 0.0);
                }

                /////
                if (fParticleDefinition->GetParticleName() == "proton")
                {
                    // colour = G4Colour(0., 0., 1.);
                    // colour = G4Colour(0.0, 1.0, 0.0);
                    colour = G4Colour(0.0, 0.0, 1.0);
                }

                if (fParticleDefinition->GetParticleName() == "deuteron")
                {
                    // colour = G4Colour(0., 0., 1.);
                    // colour = G4Colour(0.0, 1.0, 0.0);
                    colour = G4Colour(1.0, 0.0, 1.0);
                }

                if (fParticleDefinition->GetParticleName() == "neutron")
                {
                    // colour = G4Colour(0., 0., 1.);
                    // colour = G4Colour(0.0, 1.0, 0.0);
                    colour = G4Colour(0.0, 1.0, 0.1);
                }
                if (fParticleDefinition->GetParticleName() == "e-")
                {
                    // colour = G4Colour(0., 0., 1.);
                    // colour = G4Colour(0.0, 1.0, 0.0);
                    colour = G4Colour(0.0, 0.0, 1.0);
                }
                if (fParticleDefinition->GetParticleName() == "e-")
                {
                    // colour = G4Colour(0., 0., 1.);
                    // colour = G4Colour(0.0, 1.0, 0.0);
                    colour = G4Colour(0.0, 0.0, 1.0);
                }


#if defined(isGenElectronGEM) // or defined(isGENforTAGG)

                if (fParticleDefinition->GetPDGCharge() > 0.)
                    colour = G4Colour(1., 0., 0.);
                if (fParticleDefinition->GetPDGCharge() == 0.)
                    colour = G4Colour(1., 1., 0.5);
                if (fParticleDefinition->GetPDGCharge() < 0.)
                    colour = G4Colour(0., 0., 1.);


                if (true and (fParticleDefinition->GetPDGCharge() < 0.)) // рисуем только электроны
                {
                    //  pVVisManager->Draw(trajectoryLine);
                }
#else
                pVVisManager->Draw(trajectoryLine);

#endif

                // if (fParticleDefinition->GetPDGCharge() == 0.) colour = G4Colour(0, 0, 0);
            }

            // colour = G4Colour(0., 0., 1.);

            G4VisAttributes trajectoryLineAttribs(colour);
            trajectoryLine.SetVisAttributes(&trajectoryLineAttribs);

#ifdef isGenElectronGEM
            if (true and fParticleDefinition->GetPDGCharge() < 0.) // рисуем только электроны
            {
                pVVisManager->Draw(trajectoryLine);
            }
#endif

#ifndef isGenElectronGEM

            pVVisManager->Draw(trajectoryLine);

#endif

#ifdef isGenGENBOS_plus_ElectronGEM

            pVVisManager->Draw(trajectoryLine);

#endif

#ifdef isGENforTAGG
            if (true and (fParticleDefinition->GetPDGCharge() < 0.)) // рисуем только электроны
            {
                if (fParticleDefinition->GetParticleName() == "e-")
                {
                    colour = G4Colour(0.0, 0.0, 1.0);
                }
                G4VisAttributes trajectoryLineAttribs(colour);
                trajectoryLine.SetVisAttributes(&trajectoryLineAttribs);
                pVVisManager->Draw(trajectoryLine);
            }

#endif
        }
        if (markersRequired)
        {
            auxiliaryPoints.SetMarkerType(G4Polymarker::squares);
            auxiliaryPoints.SetScreenSize(markerSize);
            auxiliaryPoints.SetFillStyle(G4VMarker::filled);
            G4VisAttributes auxiliaryPointsAttribs(G4Colour(0., 1., 1.)); // Magenta
            auxiliaryPoints.SetVisAttributes(&auxiliaryPointsAttribs);
            pVVisManager->Draw(auxiliaryPoints);

            stepPoints.SetMarkerType(G4Polymarker::circles);
            stepPoints.SetScreenSize(markerSize);
            stepPoints.SetFillStyle(G4VMarker::filled);
            G4VisAttributes stepPointsAttribs(G4Colour(1., 1., 0.)); // Yellow
            stepPoints.SetVisAttributes(&stepPointsAttribs);
            pVVisManager->Draw(stepPoints);
        }
    }


} // namespace Cosmic
