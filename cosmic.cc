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
/// \file exampleCosmic.cc
/// \brief Main program of the Cosmic example

#include "DetectorConstruction.hh"
#include "ActionInitialization.hh"

#include <G4OpticalPhoton.hh>
#include <G4eBremsstrahlung.hh>
#include "FTFP_BERT.hh"
#include "G4EmStandardPhysics.hh" // Стандартная EM физика
#include "G4EmStandardPhysics_option1.hh"
#include "G4EmStandardPhysics_option2.hh"
#include "G4EmStandardPhysics_option3.hh"
#include "G4EmStandardPhysics_option4.hh"
#include "G4OpticalPhysics.hh"
#include "G4PhysListFactory.hh"
#include "G4RadioactiveDecayPhysics.hh"
#include "G4RunManagerFactory.hh"
#include "G4StepLimiterPhysics.hh"
#include "G4SteppingVerbose.hh"
#include "G4UIExecutive.hh"
#include "G4UIcommand.hh"
#include "G4UImanager.hh"
#include "G4VModularPhysicsList.hh"
#include "G4VisExecutive.hh"
#include "Randomize.hh"

#include "G4HadronicProcess.hh"
#include "PhysicsList.hh"

#include <G4PhysListFactory.hh>

//#undef G4MULTITHREADED

//#ifdef GENBOS
//
//#include "Genbos.hh"
//#include "G4AutoLock.hh"
//
//#endif

//#include <TString.h>
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

namespace {
    void PrintUsage() {
        G4cerr << " Usage: " << G4endl;
        G4cerr << " exampleCosmic [-m macro ] [-u UIsession] [-t nThreads] [-vDefault]"
               << G4endl;
        G4cerr << "   note: -t option is available only for multi-threaded mode."
               << G4endl;
    }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......



int main(int argc, char **argv) {

    //G4int FileNum=0;

    //genbos_start_(&FileNum);


    // Evaluate arguments
    //
    if (argc > 7) {
        PrintUsage();
        return 1;
    }

    G4String macro;
    G4String session;
    G4bool verboseBestUnits = true;
#ifdef G4MULTITHREADED
    G4int nThreads = 0;
#endif
    for (G4int i = 1; i < argc; i = i + 2) {
        if (G4String(argv[i]) == "-m") macro = argv[i + 1];
        else if (G4String(argv[i]) == "-u") session = argv[i + 1];
#ifdef G4MULTITHREADED
        else if (G4String(argv[i]) == "-t") {
            nThreads = G4UIcommand::ConvertToInt(argv[i + 1]);
        }
#endif
        else if (G4String(argv[i]) == "-vDefault") {
            verboseBestUnits = false;
            --i;  // this option is not followed with a parameter
        } else {
            PrintUsage();
            return 1;
        }
    }

    // Detect interactive mode (if no macro provided) and define UI session
    //
    G4UIExecutive *ui = nullptr;
    if (!macro.size()) {
        ui = new G4UIExecutive(argc, argv, session);
    }


    ////////
    // Optionally: choose a different Random engine...
    // Привязка генератора к системному времени

    G4Random::setTheEngine(new CLHEP::MTwistEngine);
    long seeds[2];
    time_t systime = time(NULL);
    seeds[0] = (long) systime;
    seeds[1] = (long) (systime * G4UniformRand());
    G4Random::setTheSeeds(seeds);
    CLHEP::HepRandom::setTheSeed(seeds[1]);
    G4Random::setTheSeed(seeds[1]);
    G4cout << "Seed: " << G4Random::getTheSeed() << G4endl;

    // Use G4SteppingVerboseWithUnits
    if (verboseBestUnits) {
        G4int precision = 4;
        G4SteppingVerbose::UseBestUnit(precision);
    }

    /////////

    // Construct the default run manager
    //
    auto *runManager =
            G4RunManagerFactory::CreateRunManager(G4RunManagerType::Default);
#ifdef G4MULTITHREADED
    if (nThreads > 0) {
        runManager->SetNumberOfThreads(nThreads);
        // runManager->SetNumberOfThreads(1);
    }
#endif

    //runManager->SetNumberOfThreads(4);

    // Set mandatory initialization classes
    //
    auto detConstruction = new Cosmic::DetectorConstruction();
    runManager->SetUserInitialization(detConstruction);

    // auto physicsList = new FTFP_BERT;
    // runManager->SetUserInitialization(physicsList);


    // Physics list
    G4PhysListFactory phyListFactory;
    const G4String plName = "FTFP_BERT";
    //  const G4String plName = "QBBC";
     G4VModularPhysicsList *physicsList = new FTFP_BERT;
    // G4VModularPhysicsList *physicsList = phyListFactory.GetReferencePhysList(plName);
    //   physicsList->RegisterPhysics(new G4StepLimiterPhysics());

     physicsList->ReplacePhysics(new G4EmStandardPhysics_option4());
     // physicsList->ReplacePhysics(new G4EmStandardPhysics_option1());

     G4PhysListFactory *factory = new G4PhysListFactory();
     // physicsList = factory->GetReferencePhysList("FTFP_BERT_EMZ"); // Высокоточная EM-физика

     /// оптическая физика

     G4OpticalPhysics *opticalPhysics = new G4OpticalPhysics();

     G4RadioactiveDecayPhysics *radioactiveDecayPhysics = new G4RadioactiveDecayPhysics();

     G4eBremsstrahlung *brPhysics = new G4eBremsstrahlung();

     // opticalPhysics->Set
     auto opticalParams = G4OpticalParameters::Instance();

     // opticalParams->SetWLSTimeProfile("delta"); // дельта-распределение для преизлучения
     opticalParams->SetWLSTimeProfile("exponential"); // экспоненциальное распределение для преизлучения

     opticalParams->SetScintTrackSecondariesFirst(true);

     opticalParams->SetCerenkovMaxPhotonsPerStep(100);
     opticalParams->SetCerenkovMaxBetaChange(10.0);
     opticalParams->SetCerenkovTrackSecondariesFirst(true); // сначала фотоны, потом первичные частицы
     //  opticalParams->SetCerenkovTrackSecondariesFirst(false);


     // opticalParams->SetBoundaryInvokeSD(true);

     // opticalParams->SetBoundaryVerboseLevel(0);
     //  opticalParams->SetVerboseLevel(0);
     //    Регистрируем дополнительный стандартный конструктор физики
     //   physicsList->RegisterPhysics(opticalPhysics);
     //  physicsList->RegisterPhysics(radioactiveDecayPhysics);
     //    physicsList->RegisterPhysics(brPhysics); // тормозное излучение
     physicsList->RegisterPhysics(new G4StepLimiterPhysics());

     ///

     G4ProcessManager *pManager = G4Electron::ElectronDefinition()->GetProcessManager();

     // Добавление процесса тормозного излучения
     G4eBremsstrahlung *brems = new G4eBremsstrahlung();
     // pManager->AddDiscreteProcess(brems);


     runManager->SetUserInitialization(physicsList);

     auto actionInitialization = new Cosmic::ActionInitialization(detConstruction);
     runManager->SetUserInitialization(actionInitialization);

    // Initialize visualization
    auto visManager = new G4VisExecutive;
    // G4VisExecutive can take a verbosity argument - see /vis/verbose guidance.
    // G4VisManager* visManager = new G4VisExecutive("Quiet");
    visManager->Initialize();

    // Get the pointer to the User Interface manager
    auto UImanager = G4UImanager::GetUIpointer();

    // Process macro or start UI session
    //
    if (macro.size()) {
        // batch mode
        G4String command = "/control/execute ";
        UImanager->ApplyCommand(command + macro);
    } else {
        // interactive mode : define UI session
        UImanager->ApplyCommand("/control/execute init_vis.mac");
        if (ui->IsGUI()) {
            UImanager->ApplyCommand("/control/execute gui.mac");
        }
        ui->SessionStart();
        delete ui;
    }

    // Job termination
    // Free the store: user actions, physics_list and detector_description are
    // owned and deleted by the run manager, so they should not be deleted
    // in the main() program !

    delete visManager;
    delete runManager;
    return 0;
}



//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo.....


