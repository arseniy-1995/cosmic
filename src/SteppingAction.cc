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
/// \file optical/OpNovice2/src/SteppingAction.cc
/// \brief Implementation of the SteppingAction class
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "SteppingAction.hh"

// #include <oneapi/tbb/profiling.h>

#include "HistoManager.hh"
#include "Run.hh"
#include "UserTrackInformation.hh"

#include "G4Cerenkov.hh"
#include "G4Event.hh"
#include "G4EventManager.hh"
#include "G4OpBoundaryProcess.hh"
#include "G4OpticalPhoton.hh"
#include "G4ProcessManager.hh"
#include "G4RunManager.hh"
#include "G4Scintillation.hh"
#include "G4Step.hh"
#include "G4SteppingManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4Track.hh"

#include "SteppingMessenger.hh"

#include "G4SDManager.hh"
#include "StartTimeDetector/PMTSD.hh"
#include "StartTimeDetector/SiPMSD.hh"

#include "../GENBOS/include/GenbosClass.hh"
#include "Constants.hh"
#include "DetectorConstruction.hh"
#include "PrimaryGeneratorAction.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

namespace Cosmic
{

    namespace
    {
        G4Mutex aMutex = G4MUTEX_INITIALIZER;

    }

    // SteppingAction::SteppingAction()
    SteppingAction::SteppingAction(DetectorConstruction *detector, EventAction *event,
                                   PrimaryGeneratorAction *primary) :
        G4UserSteppingAction(), fDetector(detector), fOneStepPrimaries(false), fVerbose(0), fEventAction(event),
        fPrimary(primary), time_before_scint(0), lenght_before_scint(0), time_before_ioniz(0)
    {
        fSteppingMessenger = new SteppingMessenger(this);

        fExpectedNextStatus = Undefined;

        time_before_ioniz = 0.;
        time_before_scint = 0.;
    }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
    SteppingAction::~SteppingAction() { delete fSteppingMessenger; }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    void SteppingAction::SetBounceLimit(G4int i) { fBounceLimit = i; }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    G4int SteppingAction::GetNumberOfBounces() { return fCounterBounce; }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    G4int SteppingAction::GetNumberOfClad1Bounces() { return fCounterClad1Bounce; }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    G4int SteppingAction::GetNumberOfClad2Bounces() { return fCounterClad2Bounce; }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    G4int SteppingAction::GetNumberOfWLSBounces() { return fCounterWLSBounce; }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    G4int SteppingAction::ResetSuccessCounter()
    {
        G4int temp = fCounterEnd;
        fCounterEnd = 0;
        return temp;
    }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......


    void SteppingAction::UserSteppingAction(const G4Step *step)
    {

        G4int threadID = G4Threading::G4GetThreadId();

        // получение трека на выходе из магнита D2

        // Получаем начальную и конечную точки шага
        G4StepPoint *preStepPoint = step->GetPreStepPoint();
        G4StepPoint *postStepPoint = step->GetPostStepPoint();

        // 1. Проверяем, что шаг завершился именно на границе объема
        if (postStepPoint->GetStepStatus() != fGeomBoundary)
        {
            // return;
        }

        // Получаем указатели на физические объемы до и после шага
        G4VPhysicalVolume *preVolume = preStepPoint->GetTouchableHandle()->GetVolume();
        G4VPhysicalVolume *postVolume = postStepPoint->GetTouchableHandle()->GetVolume();

        // Защита от выхода за пределы World-объема (где postVolume == nullptr)
        if (!preVolume)
            return;

        // Получаем сам трек и его параметры в точке выхода (из postStepPoint!)
        G4Track *track0 = step->GetTrack();

        G4String particleName = track0->GetDefinition()->GetParticleName();
        G4int trackID = track0->GetTrackID();

        // Проверяем имя объема (физического или логического)
        G4String volName = preVolume->GetName();

        // 2. Проверяем, что частица находилась в интересующем нас объеме (например, "TargetPV")
        // 3. Проверяем, что она действительно покинула его (или вышла за пределы мира)
        if (0)
        {
            // if (preVolume->GetName() == "TargetPV" && (!postVolume || postVolume->GetName() != "TargetPV"))
            // if (preVolume->GetName() == "D2gap" && (!postVolume || postVolume->GetName() != "D2gap"))
            // if (particleName == "e-" && preVolume->GetName() == "D2gap_add2" && (!postVolume || postVolume->GetName()
            // != "D2gap_add2"))
            if (particleName == "e-" && preVolume->GetName() == "D3gap" &&
                (!postVolume || postVolume->GetName() != "D3gap"))
            //   if (particleName == "e-" && preVolume->GetName() == "D1gap" && (!postVolume || postVolume->GetName() !=
            //   "D1gap"))

            {


                // Важно: берем кинематику из postStepPoint, так как это состояние именно на границе
                G4ThreeVector exitPosition = postStepPoint->GetPosition();
                G4ThreeVector exitMomentum = postStepPoint->GetMomentum();
                G4double exitKineticEnergy = postStepPoint->GetKineticEnergy();

                // Вывод или сохранение данных (например, в G4AnalysisManager)
                // G4cerr << "Частица " << particleName << " (ID: " << trackID << ") вышла из TargetPV."
                //        << " Координаты (мм): " << exitPosition / mm
                //        << " Энергия (МэВ): " << exitKineticEnergy / MeV << G4endl;

                G4cerr << G4endl << "Particle " << particleName << " Energy (МэВ): " << exitKineticEnergy / MeV
                       << " Theta (mrad): " << 1000. * (exitMomentum.theta())
                       << " Phi (mrad): " << 1000. * (exitMomentum.phi()) << G4endl << G4endl;

                // Если нужно остановить трек сразу после выхода:
                // track->SetTrackStatus(fStopAndKill);
            }
        }


        /////

        // изменяем траекторию первоначального пучка в ячейке для рассеяния

#ifdef isGENforTAGG

        Double_t zz_cell = 0.;
        // zz_cell = -20.0* cm + 40.0 * cm * G4UniformRand();
        zz_cell = fPrimary->GetZZCell();
        // if (particleName == "e-" && volName == "Cell_in" && (!preVolume || volName != "Cell_in"))
        // if (particleName == "e-" && volName == "Cell_in" && (!preVolume || volName != "Cell_in" ||  volName ==
        // "Cell_in"))
        //   if (volName == "Cell_in" && G4UniformRand() > 0.5)

        // fin_cell_one = true;

        // if (volName != "Cell_in")
        // {
        //     fin_cell_one = true;
        // }

        if (volName == "Cell_in")
        {

            // 3. Получаем сам трек (G4Track)
            G4Track *track = step->GetTrack();

            // Основная информация о треке и частице
            G4int trackID = track->GetTrackID();
            G4int parentID = track->GetParentID();
            G4String particleName = track->GetDefinition()->GetParticleName();

            // Координаты входа (начала шага) и выхода (конца шага)
            G4ThreeVector posIn = preStepPoint->GetPosition();
            G4ThreeVector posOut = postStepPoint->GetPosition();

            // Энергия и энерговыделение на данном шаге
            G4double eKin = preStepPoint->GetKineticEnergy();
            G4double eDep = step->GetTotalEnergyDeposit();

            // Проверка: вошла ли частица в объем только что (первый шаг внутри)
            if (preStepPoint->GetStepStatus() == fGeomBoundary)
            {
                // Частица пересекла границу и вошла в объем
            }

            // Проверка: вышла ли частица из объема на этом шаге
            if (postStepPoint->GetStepStatus() == fGeomBoundary)
            {
                // Частица покинула объем
            }

            // Вывод или сохранение данных (например, в Ntuple/Root)
            // G4cout << "Track ID: " << trackID
            //        << " | Particle: " << particleName
            //        << " | PosIn: " << posIn / mm << " mm"
            //        << " | Edep: " << eDep / keV << " keV" << G4endl;


            // G4cerr << "in cell " << zz_cell / cm <<  " " << postStepPoint->GetPosition().getZ() / cm << G4endl;

            if (true and (fabs(postStepPoint->GetPosition().getZ() - zz_cell) < 0.1 * mm) and fPrimary->fin_cell_one)
            // while (true and (fabs(postStepPoint->GetPosition().getZ() - zz_cell) < 0.1 * mm))
            {

                fPrimary->fin_cell_one = false;

                Double_t Egamma = 0.;

#ifdef isGenGENBOS
                if (true and (fPrimary->GetGenbosBool() == 1))
                {
                    // genbos_start_(&FileNum);


                    //  G4cout<<"!!!"<< std::endl;

                    // lock.unlock();
                    // genbos_start_(&FileNum);
                    //  fGenbosClass = new GenbosClass(&FileNum);

                    // genbos_start_(&FileNum);

                    auto event = G4RunManager::GetRunManager()->GetCurrentEvent();


                    G4SteppingManager *steppingManager =
                        G4EventManager::GetEventManager()->GetTrackingManager()->GetSteppingManager();
                    G4TrackVector *secondaryVector = steppingManager->GetfSecondary();
                    G4TrackVector *fSecondary = const_cast<G4TrackVector *>(step->GetSecondary());


                    G4AutoLock lock(&aMutex);
                    fPrimary->GenerateGenbos((G4Event *)event);


                    // G4AutoLock lock2(&aMutex);

                    Egamma = fPrimary->GetEgamma();

                    // 4. Генерируем, например, 3 вторичных гамма-кванта
                    G4int nSecondaries = 3;
                    G4ParticleTable *particleTable = G4ParticleTable::GetParticleTable();
                    G4ParticleDefinition *particle;

                    nSecondaries = fPrimary->fGenbosClass[threadID]->GetNp();


                    if (nSecondaries < 1)
                        nSecondaries = 0;

                    for (G4int i = 0; i < nSecondaries; ++i)
                    {
                        G4double mass, energy;
                        auto Momentum = G4ParticleMomentum(fPrimary->fGenbosClass[threadID]->GetPx()[i],
                                                           fPrimary->fGenbosClass[threadID]->GetPy()[i],
                                                           fPrimary->fGenbosClass[threadID]->GetPz()[i]);
                        Momentum *= GeV;


                        //  particle = particleTable->FindParticle(part_name[idg[i]]);
                        particle = particleTable->FindParticle(fPrimary->fGenbosClass[threadID]->Getpart_name(
                            fPrimary->fGenbosClass[threadID]->GetId()[i]));
                        // G4ParticleDefinition *secondaryDef =
                        // G4ParticleTable::GetParticleTable()->FindParticle("mu-");
                        G4ParticleDefinition *secondaryDef = G4ParticleTable::GetParticleTable()->FindParticle(
                            fPrimary->fGenbosClass[threadID]->Getpart_name(
                                fPrimary->fGenbosClass[threadID]->GetId()[i]));


                        mass = secondaryDef->GetPDGMass();
                        energy = sqrt(Momentum.mag2() + pow(mass, 2.0)) - mass;


                        G4DynamicParticle *dynParticle = new G4DynamicParticle(secondaryDef, Momentum, energy);
                        // 4. Создаем новый трек в текущей позиции и с текущим временем
                        // G4ThreeVector position = postStepPoint->GetPosition();
                        G4ThreeVector position = preStepPoint->GetPosition();
                        // G4double globalTime = postStepPoint->GetGlobalTime();
                        G4double globalTime = preStepPoint->GetGlobalTime();

                        // G4cerr << nSecondaries << " " << Egamma << " " << fPrimary->fGenbosClass->GetPx()[i] << " "
                        //        << fPrimary->fGenbosClass->GetPy()[i] << " " << fPrimary->fGenbosClass->GetPz()[i] <<
                        //        " "
                        //        << fPrimary->fGenbosClass->Getpart_name(fPrimary->fGenbosClass->GetId()[i]) << " " <<
                        //        position << G4endl;

                        G4Track *parentTrack = step->GetTrack();
                        G4Track *newTrack = newTrack = new G4Track(dynParticle, globalTime, position);

                        // Обязательно указываем ID родительского трека и разрешаем трекинг
                        newTrack->SetParentID(parentTrack->GetTrackID());
                        newTrack->SetTrackStatus(fAlive);
                        newTrack->SetCreatorProcess(nullptr); // или укажите ваш процесс

                        // 5. Добавляем трек в список вторичных частиц текущего шага
                        //  steppingManager->GetfSecondary()->push_back(newTrack);
                        //  G4AutoLock lock(&aMutex);
                        fSecondary->push_back(newTrack);
                    }

                    //  G4cerr << G4endl;


                    // delete fGenbosClass;
                    //   genbos_stop_();
                    // lock.unlock();

                    // G4DynamicParticle* dynParticle =
                    // new G4DynamicParticle(particleDef, momentumDir, kinEnergy);
                }
#endif

                // G4TrackVector* fSecondary = const_cast<G4TrackVector*>(step->GetSecondary());
                // //steppingManager->GetfSecondary();
                //
                // int numberOfParticles = 5; // Сколько частиц нужно создать
                //
                // for (int i = 0; i < numberOfParticles; ++i) {
                //     // Задаем направление (например, изотропное или вдоль оси Z)
                //     G4ThreeVector direction(0., 1., 1.);
                //     G4double kineticEnergy = 500.0 * MeV;
                //     G4ParticleDefinition* secondaryDef =
                //            G4ParticleTable::GetParticleTable()->FindParticle("mu-");
                //     G4ThreeVector position = step->GetPostStepPoint()->GetPosition();
                //     G4double time = step->GetPostStepPoint()->GetGlobalTime();
                //
                //     // Создаем динамическую частицу и трек
                //     G4DynamicParticle* dynParticle =
                //         new G4DynamicParticle(secondaryDef, direction, kineticEnergy);
                //     G4Track* parentTrack = step->GetTrack();
                //     G4Track* newTrack = new G4Track(dynParticle, time, position);
                //
                //     // Обязательно указываем ID родительского трека и состояние
                //     newTrack->SetParentID(parentTrack->GetTrackID());
                //     newTrack->SetTrackStatus(fAlive);
                //     //newTrack->SetCreatorProcess(nullptr); // или укажите ваш процесс
                //
                //     // Добавляем в стек вторичных частиц
                //     fSecondary->push_back(newTrack);
                // }


                // #ifndef isGenGENBOS

                // G4AutoLock lock(&aMutex);

                Egamma = fPrimary->GetEgamma();
                // #endif

                Double_t kinetic_energy;

                kinetic_energy = Ebeam0 * MeV - Egamma;

                // kinetic_energy = (G4UniformRand() > 0.5) ? 0.2 * Ebeam0 * MeV : 0.5 * Ebeam0 * MeV;

                // kinetic_energy = 0.5 * Ebeam0 * MeV;

                G4ThreeVector initial_momentum_direction = G4ThreeVector(preStepPoint->GetMomentumDirection());
                G4ThreeVector initial_momentum_direction_old = G4ThreeVector(0., 0., 1.);
                // размазка тормозным излучением
                G4LorentzVector Electron_4vec_initial(0, 0, 0, 0); // электрон до тормозного изулучения
                G4ThreeVector Electron_3vec_initial(0.0, 0.0, 1.0); // импульс

                G4LorentzVector Electron_4vec_final(0, 0, 0, 0); // электрон после тормозного изулучения
                G4ThreeVector Electron_3vec_final(0.0, 0.0, 1.0); // импульс

                G4LorentzVector PhotonBr_4vec(0, 0, 0, 0); // фотон тормозного излучения
                G4ThreeVector PhotonBr_3vec(0.0, 0.0, 1.0); // импульс

                // электрон до тормозного излучения
                G4double Pe_initial =
                    sqrt(kinetic_energy * (kinetic_energy + 2. * Me * MeV)); // модуль импульс электрона
                // Electron_3vec_initial.setTheta(initial_momentum_direction.getTheta());
                // Electron_3vec_initial.setPhi(initial_momentum_direction.getPhi());
                Electron_3vec_initial = initial_momentum_direction;
                Electron_3vec_initial.setMag(Pe_initial);
                // Electron_4vec_initial.setVect(Pe_vec_initial);
                // Electron_4vec_initial.setE(Eelectron_initial + Me); // полная энергия
                Electron_4vec_initial.setVectMag(Electron_3vec_initial, Me * MeV);

                // тормозной фотон

                G4ThreeVector dir_BR = fPrimary->Getdir_BR();
                PhotonBr_3vec = dir_BR;
                G4double Pgamma_br = fPrimary->GetPgamma_br();
                PhotonBr_3vec.setMag(Pgamma_br);
                // PhotonBr_3vec = G4ThreeVector(0.,0.,0.); // зануление
                PhotonBr_4vec.setVectMag(PhotonBr_3vec, 0.);

                // PhotonBr_4vec.setVectMag(G4ThreeVector(0.,0.,0.),0.); // зануление
                PhotonBr_4vec = G4LorentzVector(PhotonBr_4vec.rotateUz(initial_momentum_direction.unit()));

                // электрон после
                initial_momentum_direction_old = G4ThreeVector(initial_momentum_direction);
                Electron_4vec_final = Electron_4vec_initial - PhotonBr_4vec; // вычетание четырех векторов
                // Electron_4vec_final = Electron_4vec_initial;
                Electron_3vec_final = Electron_4vec_final.getV();
                initial_momentum_direction = Electron_3vec_final.unit(); // нормализуем
                G4double kinetic_energy_initial = kinetic_energy;
                kinetic_energy = Electron_4vec_final.getT() - Me * MeV;

                ///

                track0->SetKineticEnergy(kinetic_energy);

                return;
            }

            return;
        }

#endif


        /*

      G4Track* theTrack = step->GetTrack();
      auto trackInformation = (UserTrackInformation*)theTrack->GetUserInformation();

      G4StepPoint* thePrePoint = step->GetPreStepPoint();
      G4StepPoint* thePostPoint = step->GetPostStepPoint();

      G4VPhysicalVolume* thePrePV = thePrePoint->GetPhysicalVolume();
      G4VPhysicalVolume* thePostPV = thePostPoint->GetPhysicalVolume();

      G4String thePrePVname = " ";
      G4String thePostPVname = " ";

      if (thePostPV) {
        thePrePVname = thePrePV->GetName();
        thePostPVname = thePostPV->GetName();
      }


      // Retrieve the status of the photon
      G4OpBoundaryProcessStatus theStatusWLS = Undefined;

      static G4ThreadLocal G4ProcessManager* OpManager =
        G4OpticalPhoton::OpticalPhoton()->GetProcessManager();

      if (OpManager) {
        G4int nproc = OpManager->GetPostStepProcessVector()->entries();
        G4ProcessVector* fPostStepDoItVector = OpManager->GetPostStepProcessVector(typeDoIt);

        for (G4int i = 0; i < nproc; ++i) {
          G4VProcess* fCurrentProcess = (*fPostStepDoItVector)[i];
          fOpProcess = dynamic_cast<G4OpBoundaryProcess*>(fCurrentProcess);
          if (fOpProcess) {
            theStatusWLS = fOpProcess->GetStatus();
            break;
          }
        }
      }

      // Find the skewness of the ray at first change of boundary
      if (fInitGamma == -1
          && (theStatusWLS == TotalInternalReflection || theStatusWLS == FresnelReflection
              || theStatusWLS == FresnelRefraction)
          && trackInformation->IsStatus(InsideOfFiber))
      {
        G4double px = theTrack->GetVertexMomentumDirection().x();
        G4double py = theTrack->GetVertexMomentumDirection().y();
        G4double x = theTrack->GetPosition().x();
        G4double y = theTrack->GetPosition().y();

        fInitGamma = x * px + y * py;

        fInitGamma = fInitGamma / std::sqrt(px * px + py * py) / std::sqrt(x * x + y * y);

        fInitGamma = std::acos(fInitGamma * rad);

        if (fInitGamma / deg > 90.0) {
          fInitGamma = 180 * deg - fInitGamma;
        }
      }


      static G4ParticleDefinition* opticalphoton =
        G4OpticalPhoton::OpticalPhotonDefinition();

      G4AnalysisManager* analysisMan = G4AnalysisManager::Instance();
      Run* run =
        static_cast<Run*>(G4RunManager::GetRunManager()->GetNonConstCurrentRun());

      //EventAction* event_action =
      // reinterpret_cast<EventAction*>(G4EventManager::GetEventManager()->GetNonconstCurrentEvent());

      // EventAction* event_action =
      //    (EventAction*)(G4EventManager::GetEventManager()->GetNonconstCurrentEvent());

      //auto event_action = (G4EventManager::GetEventManager()->GetNonconstCurrentEvent());

      G4Track* track          = step->GetTrack();
      G4StepPoint* endPoint   = step->GetPostStepPoint();
      G4StepPoint* startPoint = step->GetPreStepPoint();

      const G4DynamicParticle* theParticle = track->GetDynamicParticle();
      const G4ParticleDefinition* particleDef =
        theParticle->GetParticleDefinition();

      UserTrackInformation* trackInfo =
        (UserTrackInformation*) (track->GetUserInformation());


      G4String vol_name = step->GetTrack()->GetVolume()->GetName();

      auto fEventID = fEventAction->GetEventID();

      // G4cerr << "!!! " << fEventID << std::endl;


  #if not defined(disable_secondarytrees)
      G4AnalysisManager::Instance()->FillNtupleIColumn(2,0,  fEventID);
  #endif
      //time_before_ioniz = 0.;
      // time_before_scint = 0.;

      //G4cerr << vol_name.data() << G4endl;
      //G4cerr << proc_name.data() << G4endl;

      if ( vol_name.compare("scintillator") != 0) {

        G4Track* theTrack = step->GetTrack();
        const G4ParticleDefinition* part = theTrack->GetDefinition();
        G4int pdg = part->GetPDGEncoding();

        UserTrackInformation* trackInformation =
                 static_cast<UserTrackInformation*>(theTrack->GetUserInformation());

        G4String proc_name = endPoint->GetProcessDefinedStep()->GetProcessName();

        // find the boundary process only once
        if(nullptr == fBoundaryWLS)
        {
          G4ProcessManager* pm = part->GetProcessManager();
          G4int nprocesses = pm->GetProcessListLength();
          G4ProcessVector* pv = pm->GetProcessList();
          for(G4int i = 0; i < nprocesses; ++i)
          {
            if(nullptr != (*pv)[i] && (*pv)[i]->GetProcessName() == "OpBoundary")
            {
              fBoundaryWLS = dynamic_cast<G4OpBoundaryProcess*>((*pv)[i]);
              break;
            }
          }
        }

        if (particleDef == opticalphoton) {
          const G4VProcess *pds = endPoint->GetProcessDefinedStep();
          G4String procname = pds->GetProcessName();
          G4OpBoundaryProcessStatus boundaryStatus = Undefined;

          if (procname.compare("OpWLS") == 0) {


            if(nullptr != fBoundary)
              boundaryStatus = fBoundary->GetStatus();



            //G4cerr << "vol_name = " << vol_name << G4endl;

            // loop over secondaries, create statistics
            // const std::vector<const G4Track*>* secondaries =
            auto secondaries = step->GetSecondaryInCurrentStep();
            for (auto sec: *secondaries) {

              if (1 || boundaryStatus == Detection) {
  #ifdef isWLSFiber
                G4SDManager* SDman = G4SDManager::GetSDMpointer();
                G4String sdName    = "/WLSSiPMSD"; // "/WLS/SiPMSD";
                SiPMSD* sipmSD    = (SiPMSD*) SDman->FindSensitiveDetector(sdName);
                if(sipmSD) {

                  //G4cerr << "OK!!!" << G4endl;
                  // sipmSD->ProcessHits_boundary(step, nullptr);
                }
                trackInformation->AddTrackStatusFlag(hitSiPM);

                //break;

  #endif
              }
            }

            // G4cerr << "OK WLS " << G4endl;

          }

        }

      }
      if (vol_name.compare("scintillator") == 0) {
        //if (vol_name.compare("World") == 0) {

        // G4cerr << vol_name.data() << G4endl;
        // G4cerr << startPoint->GetProcessDefinedStep()->GetProcessName().data() << G4endl;

        G4String proc_name = endPoint->GetProcessDefinedStep()->GetProcessName();
        if (proc_name.compare("Transportation") == 0) {

          //G4cerr << event_action->GetFlaqAcceptScint() << G4endl;

          //G4cerr << "!!!" << G4endl;

          //if (event_action->GetFlaqAcceptScint()) {
          if (fEventAction->GetFlaqAcceptScint()) {

            time_before_ioniz = step->GetPostStepPoint()->GetGlobalTime();
            //  time_before_scint = step->GetPostStepPoint()->GetGlobalTime();
            // lenght_before_scint = step->GetTrack()->GetTrackLength();
          }
          //event_action->SetFlaqAcceptScint(false);
          // event_action->SetFlaqAcceptScint(false);
          fEventAction->SetFlaqAcceptScint(false);

        }

      }

      if (particleDef == opticalphoton) {
        const G4VProcess *pds = endPoint->GetProcessDefinedStep();
        G4String procname = pds->GetProcessName();
        if (procname.compare("OpAbsorption") == 0) {
          run->AddOpAbsorption();
          if (trackInfo->GetIsFirstTankX()) {
            run->AddOpAbsorptionPrior();
          }
        } else if (procname.compare("OpRayleigh") == 0) {
          run->AddRayleigh();
        } else if (procname.compare("OpWLS") == 0) {
          G4double en = track->GetKineticEnergy();
          run->AddWLSAbsorption();
          run->AddWLSAbsorptionEnergy(en);
  #if not defined(disable_secondarytrees)
          analysisMan->FillH1(4, en / eV); // absorption energy
          analysisMan->FillH1(27, (hbarc*twopi / en) / nm ); // в нМ
  #endif
          // loop over secondaries, create statistics
          // const std::vector<const G4Track*>* secondaries =
          auto secondaries = step->GetSecondaryInCurrentStep();
          for (auto sec: *secondaries) {
            en = sec->GetKineticEnergy();
            run->AddWLSEmission();
            run->AddWLSEmissionEnergy(en);
  #if not defined(disable_secondarytrees)
            analysisMan->FillH1(5, en / eV); // emission energy
            analysisMan->FillH1(28, (hbarc*twopi / en) / nm ); // в нМ
            G4double time = sec->GetGlobalTime();
            analysisMan->FillH1(6, time / ns);
  #endif
          }

          // G4cerr << "OK WLS " << G4endl;

        } else if (procname.compare("OpWLS2") == 0) {
          G4double en = track->GetKineticEnergy();
          run->AddWLS2Absorption();
          run->AddWLS2AbsorptionEnergy(en);
  #if not defined(disable_secondarytrees)
          analysisMan->FillH1(7, en / eV); // absorption energy
  #endif
          // loop over secondaries, create statistics
          // const std::vector<const G4Track*>* secondaries =
          auto secondaries = step->GetSecondaryInCurrentStep();
          for (auto sec: *secondaries) {
            en = sec->GetKineticEnergy();
            run->AddWLS2Emission();
            run->AddWLS2EmissionEnergy(en);
  #if not defined(disable_secondarytrees)
            analysisMan->FillH1(8, en / eV); // emission energy
            G4double time = sec->GetGlobalTime();
            analysisMan->FillH1(9, time / ns);
  #endif
          }

          G4cerr << "OK WLS2 " << G4endl;

        }

        // optical process has endpt on bdry,
        if(endPoint->GetStepStatus() == fGeomBoundary)
        {
          G4ThreeVector m0 = startPoint->GetMomentumDirection();
          G4ThreeVector m1 = endPoint->GetMomentumDirection();

          G4OpBoundaryProcessStatus theStatus = Undefined;

          G4ProcessManager* OpManager = opticalphoton->GetProcessManager();
          G4ProcessVector* postStepDoItVector =
            OpManager->GetPostStepProcessVector(typeDoIt);
          G4int n_proc = postStepDoItVector->entries();

          if(trackInfo->GetIsFirstTankX())
          {
            G4ThreeVector momdir = endPoint->GetMomentumDirection();
            G4double px1         = momdir.x();
            G4double py1         = momdir.y();
            G4double pz1         = momdir.z();
            if(px1 < 0.)
            {
  #if not defined(disable_secondarytrees)
              analysisMan->FillH1(11, px1);
              analysisMan->FillH1(12, py1);
              analysisMan->FillH1(13, pz1);
  #endif
            }
            else
            {
  #if not defined(disable_secondarytrees)
              analysisMan->FillH1(14, px1);
              analysisMan->FillH1(15, py1);
              analysisMan->FillH1(16, pz1);
  #endif
            }

            trackInfo->SetIsFirstTankX(false);
            run->AddTotalSurface();

            for(G4int i = 0; i < n_proc; ++i)
            {
              G4VProcess* currentProcess = (*postStepDoItVector)[i];

              G4OpBoundaryProcess* opProc =
                dynamic_cast<G4OpBoundaryProcess*>(currentProcess);
              if(opProc)
              {
                G4double angle = std::acos(startPoint->GetMomentumDirection().x());
                theStatus      = opProc->GetStatus();
  #if not defined(disable_secondarytrees)
                analysisMan->FillH1(10, theStatus);
  #endif
                switch(theStatus)
                {
                case Transmission:
                  run->AddTransmission();
                  break;
                case FresnelRefraction:
                  run->AddFresnelRefraction();
  #if not defined(disable_secondarytrees)
                  analysisMan->FillH1(17, px1);
                  analysisMan->FillH1(18, py1);
                  analysisMan->FillH1(19, pz1);

                  // transmission
                  analysisMan->FillH1(20, angle / deg);
  #endif
                  break;
                case FresnelReflection:
                  run->AddFresnelReflection();
  #if not defined(disable_secondarytrees)
                  analysisMan->FillH1(21, angle / deg);
  #endif
                  break;
                case TotalInternalReflection:
                  run->AddTotalInternalReflection();
  #if not defined(disable_secondarytrees)
                  analysisMan->FillH1(21, angle / deg);
  #endif
                  break;
                case LambertianReflection:
                  run->AddLambertianReflection();
                  break;
                case LobeReflection:
                  run->AddLobeReflection();
                  break;
                case SpikeReflection:
                  run->AddSpikeReflection();
                  break;
                case BackScattering:
                  run->AddBackScattering();
                  break;
                case Absorption:
                  run->AddAbsorption();
                  break;
                case Detection:
                  run->AddDetection();
                  break;
                case NotAtBoundary:
                  run->AddNotAtBoundary();
                  break;
                case SameMaterial:
                  run->AddSameMaterial();
                  break;
                case StepTooSmall:
                  run->AddStepTooSmall();
                  break;
                case NoRINDEX:
                  run->AddNoRINDEX();
                  break;
                case PolishedLumirrorAirReflection:
                  run->AddPolishedLumirrorAirReflection();
                  break;
                case PolishedLumirrorGlueReflection:
                  run->AddPolishedLumirrorGlueReflection();
                  break;
                case PolishedAirReflection:
                  run->AddPolishedAirReflection();
                  break;
                case PolishedTeflonAirReflection:
                  run->AddPolishedTeflonAirReflection();
                  break;
                case PolishedTiOAirReflection:
                  run->AddPolishedTiOAirReflection();
                  break;
                case PolishedTyvekAirReflection:
                  run->AddPolishedTyvekAirReflection();
                  break;
                case PolishedVM2000AirReflection:
                  run->AddPolishedVM2000AirReflection();
                  break;
                case PolishedVM2000GlueReflection:
                  run->AddPolishedVM2000AirReflection();
                  break;
                case EtchedLumirrorAirReflection:
                  run->AddEtchedLumirrorAirReflection();
                  break;
                case EtchedLumirrorGlueReflection:
                  run->AddEtchedLumirrorGlueReflection();
                  break;
                case EtchedAirReflection:
                  run->AddEtchedAirReflection();
                  break;
                case EtchedTeflonAirReflection:
                  run->AddEtchedTeflonAirReflection();
                  break;
                case EtchedTiOAirReflection:
                  run->AddEtchedTiOAirReflection();
                  break;
                case EtchedTyvekAirReflection:
                  run->AddEtchedTyvekAirReflection();
                  break;
                case EtchedVM2000AirReflection:
                  run->AddEtchedVM2000AirReflection();
                  break;
                case EtchedVM2000GlueReflection:
                  run->AddEtchedVM2000AirReflection();
                  break;
                case GroundLumirrorAirReflection:
                  run->AddGroundLumirrorAirReflection();
                  break;
                case GroundLumirrorGlueReflection:
                  run->AddGroundLumirrorGlueReflection();
                  break;
                case GroundAirReflection:
                  run->AddGroundAirReflection();
                  break;
                case GroundTeflonAirReflection:
                  run->AddGroundTeflonAirReflection();
                  break;
                case GroundTiOAirReflection:
                  run->AddGroundTiOAirReflection();
                  break;
                case GroundTyvekAirReflection:
                  run->AddGroundTyvekAirReflection();
                  break;
                case GroundVM2000AirReflection:
                  run->AddGroundVM2000AirReflection();
                  break;
                case GroundVM2000GlueReflection:
                  run->AddGroundVM2000AirReflection();
                  break;
                case Dichroic:
                  run->AddDichroic();
                  break;
                default:
                  G4cout << "theStatus: " << theStatus
                         << " was none of the above." << G4endl;
                  break;
                }
              }
            }
          }
        }
      }

      else
      {  // particle != opticalphoton
        // print how many Cerenkov and scint photons produced this step
        // this demonstrates use of GetNumPhotons()
        auto proc_man =
          track->GetDynamicParticle()->GetParticleDefinition()->GetProcessManager();
        G4ProcessVector* proc_vec = proc_man->GetPostStepProcessVector(typeDoIt);
        G4int n_proc              = proc_vec->entries();

        G4int n_scint = 0;
        G4int n_cer   = 0;
        for(G4int i = 0; i < n_proc; ++i)
        {
          G4String proc_name = (*proc_vec)[i]->GetProcessName();

          // G4cerr << proc_name.data() << G4endl;

          if(proc_name.compare("Cerenkov") == 0)
          {
            auto cer = (G4Cerenkov*) (*proc_vec)[i];
            n_cer    = cer->GetNumPhotons();
          }
          else if(proc_name.compare("Scintillation") == 0)
          {
            auto scint = (G4Scintillation*) (*proc_vec)[i];
            n_scint    = scint->GetNumPhotons();
          }
        }
        if(fVerbose > 0)
        {
          if(n_cer > 0 || n_scint > 0)
          {
            G4cout << "In this step, " << n_cer << " Cerenkov and " << n_scint
                   << " scintillation photons were produced." << G4endl;
          }
        }

        // loop over secondaries, create statistics
        const std::vector<const G4Track*>* secondaries =
          step->GetSecondaryInCurrentStep();

        for(auto sec : *secondaries)
        {

          // G4cerr <<  sec->GetCreatorProcess()->GetProcessName() << G4endl;

          if(sec->GetDynamicParticle()->GetParticleDefinition() == opticalphoton)
          {
            G4String creator_process = sec->GetCreatorProcess()->GetProcessName();
            if(creator_process.compare("Cerenkov") == 0)
            {
              G4double en = sec->GetKineticEnergy();
              run->AddCerenkovEnergy(en);
              run->AddCerenkov();
  #if not defined(disable_secondarytrees)
              analysisMan->FillH1(1, en / eV);
  #endif


              // число черенковских фотонов в  световоде

              G4String vol_name = step->GetTrack()->GetVolume()->GetName();

              // G4cerr << "vol_name = " << vol_name.data() << G4endl;

              //if (vol_name.compare("LightGuide_box1") == 0 || vol_name.compare("LightGuide_box2") == 0 ||
  vol_name.compare("LightGuide_box3") == 0) { if (vol_name.compare("LightGuide") == 0){

                // G4TouchableHistory* theTouchable =
                //                (G4TouchableHistory*) (step->GetPreStepPoint()->GetTouchable());
                //
                //   G4int CB = 0;
                //   G4int ni = theTouchable->GetHistoryDepth();
                //   for (G4int i = 0; i < ni; i++)
                //   {
                //     // determines element label
                //     G4int k = theTouchable->GetReplicaNumber(i);
                //     if (k > 0) CB += k;
                //   }
                //
                //   G4int hitID = CB + 1; // начинается с 1

                // fEventAction->AddLightGuidePhotonNumberCherenkov(hitID);
              }

            }
            else if(creator_process.compare("Scintillation") == 0)
            {
              G4double en = sec->GetKineticEnergy();
              run->AddScintillationEnergy(en);
              run->AddScintillation();

              G4double time = sec->GetGlobalTime();
              G4double lenght = sec->GetTrackLength();
  #if not defined(disable_secondarytrees)
              analysisMan->FillH1(2, en / eV); // в Эв
              analysisMan->FillH1(22, (hbarc*twopi / en) / nm ); // в нМ


              analysisMan->FillH1(3, time / ns);

              analysisMan->FillNtupleFColumn(2, 1, (G4float)(en / eV));
              analysisMan->FillNtupleFColumn(2, 2, (G4float) ((hbarc*twopi / en) / nm));
              analysisMan->FillNtupleFColumn(2, 3, (G4float) (time / ns));

  #endif

  #if not defined(disable_secondarytrees)
              analysisMan->AddNtupleRow(2);
  #endif
              // analysisMan->

              time_before_scint = time;
              lenght_before_scint = lenght;

              //G4cerr << time_before_scint / ns << " " << lenght_before_scint / cm << G4endl;


            }
            else if(1) {
              // creator_process.compare("Scintillation") == 0
              // G4cerr << creator_process.data() << G4endl;
            }
          }
        }
      }



      ///////////////

      theTrack = step->GetTrack();
      const G4ParticleDefinition* part = theTrack->GetDefinition();
      G4int pdg = part->GetPDGEncoding();

      if(theTrack->GetCurrentStepNumber() == 1)
        fExpectedNextStatus = Undefined;

      trackInformation =
               static_cast<UserTrackInformation*>(theTrack->GetUserInformation());

      thePrePoint    = step->GetPreStepPoint();
      thePrePV = thePrePoint->GetPhysicalVolume();

      thePostPoint    = step->GetPostStepPoint();
      thePostPV = thePostPoint->GetPhysicalVolume();

      G4OpBoundaryProcessStatus boundaryStatus = Undefined;

      // find the boundary process only once
      if(nullptr == fBoundary && pdg == -22)
      {
        G4ProcessManager* pm = part->GetProcessManager();
        G4int nprocesses = pm->GetProcessListLength();
        G4ProcessVector* pv = pm->GetProcessList();
        for(G4int i = 0; i < nprocesses; ++i)
        {
          if(nullptr != (*pv)[i] && (*pv)[i]->GetProcessName() == "OpBoundary")
          {
            fBoundary = dynamic_cast<G4OpBoundaryProcess*>((*pv)[i]);
            break;
          }
        }
      }

      if(theTrack->GetParentID() == 0)
      {
        // This is a primary track
        auto secondaries = step->GetSecondaryInCurrentStep();
        // If we haven't already found the conversion position and there were
        // secondaries generated, then search for it
        // since this is happening before the secondary is being tracked,
        // the vertex position has not been set yet (set in initial step)
        if(nullptr != secondaries && !fEventAction->IsConvPosSet())
        {
          if(!secondaries->empty())
          {
            for(auto & tr : *secondaries)
            {
              const G4VProcess* creator = tr->GetCreatorProcess();
              if(nullptr != creator)
              {
                G4int type = creator->GetProcessSubType();
                // 12 - photoeffect
                // 13 - Compton scattering
                // 14 - gamma conversion
                if(type >= 12 && type <= 14)
                {
                  fEventAction->SetConvPos(tr->GetPosition());
                }
              }
            }
          }
        }
        if(fOneStepPrimaries && thePrePV->GetName() == "scintillator")
        {
          // theTrack->SetTrackStatus(fStopAndKill);
        }
      }

      if(nullptr == thePostPV)
      {  // out of world
        fExpectedNextStatus = Undefined;
        return;
      }

      // Optical photon only
      if(1 || pdg == -22)
      {
        if(thePrePV->GetName() == "Slab") {
          // force drawing of photons in WLS slab
          trackInformation->SetForceDrawTrajectory(true);
        }
        //  else if(thePostPV->GetName() == "World")
        else if (thePostPV->GetName() == "expHall") {
          // Kill photons entering expHall from something other than Slab
          // theTrack->SetTrackStatus(fStopAndKill);
        }

        // Was the photon absorbed by the absorption process
        auto proc = thePostPoint->GetProcessDefinedStep();
        if(nullptr != proc && proc->GetProcessName() == "OpAbsorption")
        {
          fEventAction->IncAbsorption();
          trackInformation->AddTrackStatusFlag(absorbed);
        }
        if(nullptr != fBoundary)
          boundaryStatus = fBoundary->GetStatus();

        if(thePostPoint->GetStepStatus() == fGeomBoundary)
        {
          // Check to see if the particle was actually at a boundary
          // Otherwise the boundary status may not be valid
          if(fExpectedNextStatus == StepTooSmall)
          {
            if(boundaryStatus != StepTooSmall)
            {

              if (0) {
                G4cout << "SteppingAction::UserSteppingAction(): "
                       << "trackID=" << theTrack->GetTrackID()
                       << " parentID=" << theTrack->GetParentID()
                       << " " << part->GetParticleName()
                       << " E(MeV)=" << theTrack->GetKineticEnergy()
                       << "n/ at " << theTrack->GetPosition()
                       << " prePV: " << thePrePV->GetName()
                       << " postPV: " << thePostPV->GetName()
                       << G4endl;
                G4ExceptionDescription ed;
                ed << "SteppingAction: "
                   << "No reallocation step after reflection!"
                   << "Something is wrong with the surface normal or geometry";
                G4Exception("SteppingAction:", "LXeExpl01", JustWarning, ed, "");

              }

              return;
            }
          }
          fExpectedNextStatus = Undefined;


          switch(boundaryStatus)
          {
          case FresnelRefraction:
          case Absorption:
            trackInformation->AddTrackStatusFlag(boundaryAbsorbed);
            fEventAction->IncBoundaryAbsorption();
            //G4cerr<<"!!!=" <<G4endl;
            break;
          case Detection:  // Note, this assumes that the volume causing detection
            // is the photocathode because it is the only one with
            // non-zero efficiency
            {
              // Trigger sensitive detector manually since photon is
              // absorbed but status was Detection
              //G4cerr<<"!!!=" <<G4endl;

  #if defined(isRUN23) || defined(isRUN21)

              G4SDManager* SDman = G4SDManager::GetSDMpointer();
              G4String sdName    = "/SiPMSD";
              SiPMSD* sipmSD    = (SiPMSD*) SDman->FindSensitiveDetector(sdName);
              if(sipmSD) {
                sipmSD->ProcessHits_boundary(step, nullptr);
              }
              trackInformation->AddTrackStatusFlag(hitSiPM);
              break;

  #endif

  #ifndef isWLSFiber
  #if defined(isRUN25) || defined(isFEU187)
              G4SDManager* SDman = G4SDManager::GetSDMpointer();
              G4String sdName    = "/pmtSD";
              PMTSD* pmtSD    = (PMTSD*) SDman->FindSensitiveDetector(sdName);
              if(pmtSD)
                pmtSD->ProcessHits_boundary(step, nullptr);
              trackInformation->AddTrackStatusFlag(hitPMT);

              //break;

  #endif

  #if defined(TRIGCOUNTsmall_MCP_PMT_BC_422)

              G4String sdName_pmt_trig    = "/pmttrigSD";
              PMTSD* pmt_trigSD    = (PMTSD*) SDman->FindSensitiveDetector(sdName);
              if(pmt_trigSD)
                pmt_trigSD->ProcessHits_boundary(step, nullptr);
              trackInformation->AddTrackStatusFlag(hitPMT_TRIG);

              //break;

  #endif

  #endif

  #ifdef isWLSFiber
              G4SDManager* SDman = G4SDManager::GetSDMpointer();
              G4String sdName    = "/WLSSiPMSD"; // "/WLS/SiPMSD";
              SiPMSD* sipmSD    = (SiPMSD*) SDman->FindSensitiveDetector(sdName);
              if(sipmSD) {
                // G4cerr << "OK!!!" << G4endl;
                sipmSD->ProcessHits_boundary(step, nullptr);
              }
              trackInformation->AddTrackStatusFlag(hitSiPM);

              //break;

  #endif


              // G4cerr<< "!!!" << G4endl;

              //G4cerr<< hbarc*twopi / (step->GetTrack()->GetKineticEnergy()) / nm << G4endl;

              G4double photon_energy = step->GetTrack()->GetKineticEnergy();
              G4double photon_wavelength = hbarc*twopi / photon_energy;
              G4double photon_TOF = step->GetTrack()->GetGlobalTime() ;
              G4double photon_TOF_after_ioniz = step->GetTrack()->GetGlobalTime() - time_before_ioniz;
              G4double photon_TOF_after_scint = step->GetTrack()->GetGlobalTime() - time_before_scint;
              G4double photon_lenght = step->GetTrack()->GetTrackLength() - lenght_before_scint;

              // Get PMT ID

              G4TouchableHistory* theTouchable =
                   (G4TouchableHistory*) (step->GetPreStepPoint()->GetTouchable());

              G4int CB = 0;
              G4int ni = theTouchable->GetHistoryDepth();
              for (G4int i = 0; i < ni; i++)
              {
                // determines element label
                G4int k = theTouchable->GetReplicaNumber(i);
                if (k > 0) CB += k;
              }

              G4int hitID = CB + 1; // начинается с 1

              // G4cerr << "hitID = " << hitID << G4endl;

              //

  #ifndef isWLSFiber

  #if not defined(disable_secondarytrees)
              analysisMan->FillH1(23, photon_energy / eV);
              analysisMan->FillH1(24, photon_wavelength / nm);
              analysisMan->FillH1(25, photon_TOF_after_scint / ns);
              analysisMan->FillH1(26, photon_TOF_after_ioniz / ns);
              analysisMan->FillH1(27, photon_TOF / ns);
              analysisMan->FillH1(28, photon_lenght / cm);
  #endif
              //analysisMan->FillNtupleFColumn(3,4, (G4float) (photon_energy / eV)); // column Id = 4
              //analysisMan->FillNtupleFColumn(3,5, (G4float) (photon_wavelength / nm)); // column Id = 5
              //analysisMan->FillNtupleFColumn(3,6, (G4float) (photon_TOF_after_scint / ns)); // column Id = 6
              //analysisMan->FillNtupleFColumn(3,7, (G4float) (photon_TOF_after_ioniz / ns)); // column Id = 7
              //analysisMan->FillNtupleFColumn(3,8, (G4float) (photon_TOF / ns)); // column Id = 8
              //analysisMan->FillNtupleFColumn(3,9, (G4float) (photon_lenght / cm)); // column Id = 9

              fPMT_spectrum_ev_forStepAct[hitID] = photon_energy / eV;
              fPMT_spectrum_nm_forStepAct[hitID] = photon_wavelength / nm;
              fPMT_photon_TOF_after_scint_forStepAct[hitID] = photon_TOF_after_scint / ns;
              fPMT_photon_TOF_after_ioniz_forStepAct[hitID] = photon_TOF_after_ioniz / ns;
              fPMT_photon_TOF_forStepAct[hitID] = photon_TOF / ns;
              fPMT_photon_length_forStepAct[hitID] = photon_lenght / cm;

              // нулевой индекс - сумма по всем

              fPMT_spectrum_ev_forStepAct[0] = photon_energy / eV;
              fPMT_spectrum_nm_forStepAct[0] = photon_wavelength / nm;
              fPMT_photon_TOF_after_scint_forStepAct[0] = photon_TOF_after_scint / ns;
              fPMT_photon_TOF_after_ioniz_forStepAct[0] = photon_TOF_after_ioniz / ns;
              fPMT_photon_TOF_forStepAct[0] = photon_TOF / ns;
              fPMT_photon_length_forStepAct[0] = photon_lenght / cm;

  #if not defined(disable_secondarytrees)
              analysisMan->AddNtupleRow(3);
  #endif

  #endif


  #ifdef isWLSFiber

              G4int SiPMNumber =
              step->GetPostStepPoint()->GetTouchable()->GetReplicaNumber(0);
              SiPMNumber +=1;
              hitID = SiPMNumber;

  #if not defined(disable_secondarytrees)
              analysisMan->FillH1(23, photon_energy / eV);
              analysisMan->FillH1(24, photon_wavelength / nm);
              analysisMan->FillH1(25, photon_TOF_after_scint / ns);
              analysisMan->FillH1(26, photon_TOF_after_ioniz / ns);
              analysisMan->FillH1(27, photon_TOF / ns);
              analysisMan->FillH1(28, photon_lenght / cm);
  #endif

              //analysisMan->FillNtupleFColumn(3,4, (G4float) (photon_energy / eV)); // column Id = 4
              //analysisMan->FillNtupleFColumn(3,5, (G4float) (photon_wavelength / nm)); // column Id = 5
              //analysisMan->FillNtupleFColumn(3,6, (G4float) (photon_TOF_after_scint / ns)); // column Id = 6
              //analysisMan->FillNtupleFColumn(3,7, (G4float) (photon_TOF_after_ioniz / ns)); // column Id = 7
              //analysisMan->FillNtupleFColumn(3,8, (G4float) (photon_TOF / ns)); // column Id = 8
              //analysisMan->FillNtupleFColumn(3,9, (G4float) (photon_lenght / cm)); // column Id = 9

              fSiPM_spectrum_ev_forStepAct[hitID] = photon_energy / eV;
              fSiPM_spectrum_nm_forStepAct[hitID] = photon_wavelength / nm;
              fSiPM_photon_TOF_after_scint_forStepAct[hitID] = photon_TOF_after_scint / ns;
              fSiPM_photon_TOF_after_ioniz_forStepAct[hitID] = photon_TOF_after_ioniz / ns;
              fSiPM_photon_TOF_forStepAct[hitID] = photon_TOF / ns;
              fSiPM_photon_length_forStepAct[hitID] = photon_lenght / cm;

              // нулевой индекс - сумма по всем

              fSiPM_spectrum_ev_forStepAct[0] = photon_energy / eV;
              fSiPM_spectrum_nm_forStepAct[0] = photon_wavelength / nm;
              fSiPM_photon_TOF_after_scint_forStepAct[0] = photon_TOF_after_scint / ns;
              fSiPM_photon_TOF_after_ioniz_forStepAct[0] = photon_TOF_after_ioniz / ns;
              fSiPM_photon_TOF_forStepAct[0] = photon_TOF / ns;
              fSiPM_photon_length_forStepAct[0] = photon_lenght / cm;

  #if not defined(disable_secondarytrees)
              analysisMan->AddNtupleRow(3);
  #endif

  #endif


              //  G4cerr << step->GetPostStepPoint()->GetPhysicalVolume()->GetName().data() << G4endl;

              // G4cerr << "!!!" << photon_lenght / cm << " " << photon_TOF / ns << " " << time_before_scint / ns<< " "
  << lenght_before_scint / cm << G4endl;

              // G4cerr << "@@@ " << time_before_scint << G4endl;

              // loop over secondaries, create statistics
              // const std::vector<const G4Track*>* secondaries =
              //   step->GetSecondaryInCurrentStep();
              //
              //
              // for(auto sec : *secondaries) {
              //   if(sec->GetDynamicParticle()->GetParticleDefinition() == opticalphoton) {
              //     G4String creator_process = sec->GetCreatorProcess()->GetProcessName();
              //     //if(creator_process.compare("Scintillation") == 0)
              //     //{
              //
              //     G4double photon_energy = sec->GetKineticEnergy();
              //     G4double photon_wavelength = hbarc*twopi / photon_energy;
              //     G4double photon_TOF = sec->GetGlobalTime() - 0*time_before_scint;
              //     G4double photon_lenght = sec->GetTrackLength() - 0*lenght_before_scint;
              //
              //     analysisMan->FillH1(23, photon_energy / eV);
              //     analysisMan->FillH1(24, photon_wavelength / nm);
              //     analysisMan->FillH1(25, photon_TOF / ns);
              //     analysisMan->FillH1(26, photon_lenght / cm);
              //
              //       G4cerr<< "!!!" << G4endl;
              //
              //    // }
              //   }
              // }

              // Stop Tracking when it hits the detector's surface
              ResetCounters();
              theTrack->SetTrackStatus(fStopAndKill);

              break;

            }
          case FresnelReflection:
            {
              fCounterBounce++;
              fEventAction->AddBounce();

              if (thePrePVname == "WLSFiber") {
                fCounterWLSBounce++;
                fEventAction->AddWLSBounce();
              }
              else if (thePrePVname == "Clad1") {
                fCounterClad1Bounce++;
                fEventAction->AddClad1Bounce();
              }
              else if (thePrePVname == "Clad2") {
                fCounterClad2Bounce++;
                fEventAction->AddClad1Bounce();
              }

              // Determine if the photon has reflected off the read-out end
              // if (theTrack->GetPosition().z() == fDetector->GetWLSFiberEnd()) { // TODO
              //   if (!trackInformation->IsStatus(ReflectedAtReadOut)
              //       && trackInformation->IsStatus(InsideOfFiber))
              //   {
              //     trackInformation->AddStatusFlag(ReflectedAtReadOut);
              //
              //     if (fDetector->IsPerfectFiber() && theStatusWLS == TotalInternalReflection) {
              //       theTrack->SetTrackStatus(fStopAndKill);
              //       trackInformation->AddStatusFlag(murderee);
              //       // UpdateHistogramReflect(thePostPoint,theTrack);
              //       ResetCounters();
              //       return;
              //     }
              //   }
              // }
              return;
            }
          case TotalInternalReflection: // полное внутреннеее отражение
            {
              fEventAction->AddTIR();

              // Kill the track if it's number of bounces exceeded the limit
              if (fBounceLimit > 0 && fCounterBounce >= fBounceLimit) {
                theTrack->SetTrackStatus(fStopAndKill);
                trackInformation->AddStatusFlagWLS(murderee);
                ResetCounters();
                G4cout << "\n Bounce Limit Exceeded" << G4endl;
                return;
              }
              break;
            }
          case LambertianReflection:
          case LobeReflection:
          case SpikeReflection:
          case BackScattering:
            trackInformation->IncReflections();
            fExpectedNextStatus = StepTooSmall;
            break;
          default:
            break;
          }


          if(thePostPV->GetName() == "sphere")
          { trackInformation->AddTrackStatusFlag(hitSphere);}
        }



      }


  #if not defined(disable_secondarytrees)
      // analysisMan->AddNtupleRow(2);
  #endif

  */

        return;
    }

    /*
    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
    void SteppingAction::UserSteppingAction(const G4Step* step)
    {
        static G4ParticleDefinition* opticalphoton =
                G4OpticalPhoton::OpticalPhotonDefinition();

        const G4ParticleDefinition* particleDef =
                step->GetTrack()->GetDynamicParticle()->GetParticleDefinition();

        if(particleDef == opticalphoton)
        {
            G4StepPoint* endPoint = step->GetPostStepPoint();
            const G4VProcess* pds = endPoint->GetProcessDefinedStep();
            G4String procname     = pds->GetProcessName();
            if(procname.compare("OpRayleigh") == 0)
                fEventAction->AddRayleigh();
            else if(procname.compare("OpAbsorption") == 0)
                fEventAction->AddAbsorption();
            else if(procname.compare("OpMieHG") == 0)
                fEventAction->AddMie();

            // for boundary scattering, process name in 'transportation'.
            // Need to check differently:
            if(endPoint->GetStepStatus() == fGeomBoundary)
            {
                G4OpBoundaryProcessStatus theStatus = Undefined;
                G4ProcessManager* opManager         = opticalphoton->GetProcessManager();
                G4int n_proc = opManager->GetPostStepProcessVector(typeDoIt)->entries();
                G4ProcessVector* postStepDoItVector =
                        opManager->GetPostStepProcessVector(typeDoIt);
                for(G4int i = 0; i < n_proc; ++i)
                {
                    G4VProcess* currentProcess = (*postStepDoItVector)[i];

                    G4OpBoundaryProcess* opProc =
                            dynamic_cast<G4OpBoundaryProcess*>(currentProcess);
                    if(opProc)
                        theStatus = opProc->GetStatus();
                }
                if(theStatus != Undefined && theStatus != NotAtBoundary &&
                   theStatus != StepTooSmall)
                {
                    fEventAction->AddBoundary();
                }
            }
        }
    }

     */


} // namespace Cosmic


//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
