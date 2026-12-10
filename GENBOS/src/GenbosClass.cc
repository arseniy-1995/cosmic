//
// Created by Арсений Юрченко on 29.10.2022.
//

#include "../GENBOS/include/GenbosClass.hh"

#include <CLHEP/Random/Random.h>
#include <G4ParticleMomentum.hh>
#include <G4ParticleTable.hh>
#include <G4ThreeVector.hh>
#include <sys/fcntl.h>
#include <unistd.h>

#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

#include "Constants.hh"
#include "ConstantsTaggSys.hh"
#include "PrimaryGenActionTagSys.hh"
// #include "Genbos.hh"

namespace Cosmic {

    class ClassGeneratorActionTaggSys;

    namespace
    {
        G4Mutex aMutex = G4MUTEX_INITIALIZER;

    }

    std::mutex fortran_mtx;

    // #ifdef GENBOSCLASSON
    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    GenbosClass::GenbosClass(G4int *RN) :
        GenbosBool(1), cstep(100), countFlag("off"), rndmFlag("off"), vertexFlag("off"), Mode(0),
        // beam_spectrum(2), // -- photon beam spectrum: 0-gaussian, 2-bremsstrahlung, 3-uniform
        //  target_type(2), //  -- target nucleus:  0-neutron 1-proton 2-deuteron
        // FileNum(0),
        // FileNum(*RN),
        // FileNum(G4Threading::G4GetThreadId()),
        EgMin(101 * MeV), EgMax(799 * MeV)
    {

        rndmFlag = "on";

        threadID = *RN;

        beam_spectrum[threadID] = 2, // -- photon beam spectrum: 0-gaussian, 2-bremsstrahlung, 3-uniform
            target_type[threadID] = 2, //  -- target nucleus:  0-neutron 1-proton 2-deuteron
            // FileNum(0),
            FileNum[threadID] = *RN;

        G4int nofParticles = 1;
        fParticleGun = new G4ParticleGun(nofParticles);

        fGeneratorActionTaggSys = new ClassGeneratorActionTaggSys();

        // мишени

        G4double kinetic_energy_deuteron = 0.;
        deuteron_initial_4vec.setVect(G4ThreeVector(0., 0., 0.));
        deuteron_initial_4vec.setE(kinetic_energy_deuteron + Md * MeV);

        G4double kinetic_energy_proton = 0.;
        proton_initial_4vec.setVect(G4ThreeVector(0., 0., 0.));
        proton_initial_4vec.setE(kinetic_energy_proton + Mp * MeV);

        G4double kinetic_energy_neutron = 0.;
        neutron_initial_4vec.setVect(G4ThreeVector(0., 0., 0.));
        neutron_initial_4vec.setE(kinetic_energy_neutron + Mn * MeV);

        // particle_genbos_4vec = new G4LorentzVector();

        // fid = new G4int *[MAX_THRED_ID];
        // fpx = new G4float *[MAX_THRED_ID];
        // fpy = new G4float *[MAX_THRED_ID];
        // fpz = new G4float *[MAX_THRED_ID];
        //
        // for (G4int i = 0; i < MAX_THRED_ID; i++)
        // {
        //     fid[i] = new G4int[11];
        //     fpx[i] = new G4float[11];
        //     fpy[i] = new G4float[11];
        //     fpz[i] = new G4float[11];
        // }

        // genbos_start_(RN);
        // fRN = *RN;
        //  memset(fid, 0, sizeof(fid));
        // memset(fpx, 0, sizeof(fpx));
        // memset(fpy, 0, sizeof(fpy));
        // memset(fpz, 0, sizeof(fpz));

        if (GenbosBool == 1)
        {

            G4AutoLock lock(&aMutex);


            // std::lock_guard<std::mutex> lock(fortran_mtx);

            // lock.lock();
#ifdef GENBOS
            // lock.lock();

            // DoRandomize();

            genbos_start(&FileNum[threadID]);
            // genbos_start_(0);


            // SetMode(34);
#endif // GENBOS

            G4int n = beam_spectrum[threadID];
#ifdef GENBOS

            // genbos_beam_(&n, &EgMin, &EgMax);

            G4float EgMean = (EgMax / GeV + EgMin / GeV) / 2.;
            G4float EgWidht = (EgMax / GeV - EgMin / GeV) / 2.;

            genbos_targ(&target_type[threadID]);
            genbos_beam(&n, &EgMean, &EgWidht);
            // genbos_targ(&target_type[threadID]);

#endif // GENBOS


            // lock.unlock();
            PrepareNames();

            DoRandomize();

            // genbos_start(&FileNum[threadID]);

            // fGenbosClass = new GenbosClass(&FileNum);

            // G4Threading::G4GetThreadId();
        }
    }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    GenbosClass::~GenbosClass() {

        // delete fid;
        // delete fpx;
        // delete fpy;
        //  delete fpz;

        genbos_stop();
    }

    void GenbosClass::GenbosGenerator(G4Event *event, G4LorentzVector &electron_initial_4vec,
                                      G4LorentzVector &electron_final_4vec)
    {

        //  DoRandomize();

        //  fGenbosClass = new GenbosClass(&FileNum);

        G4ThreeVector vertex;
        G4ParticleTable *particleTable = G4ParticleTable::GetParticleTable();
        G4ParticleDefinition *particle;
        G4ParticleMomentum Momentum;

        particle_genbos_4vec = G4LorentzVector(G4ThreeVector(0., 0., 0), 0.);
        particle_all_genbos_4vec = G4LorentzVector(G4ThreeVector(0., 0., 0), 0.);

        G4int qq = 0;

        while (qq != 3)
        {

#ifdef GENBOS

            // if (Mode == 200)
            // {
            //     //  0-neutron 1-proton 2-deuteron
            //     G4int target;
            //     target = 1;
            //     genbos_targ_(&target); // обязательно нужно задать мишень свободный водород
            //
            // }

            // G4int target;
            //      target = 2;
            //
            // genbos_targ(&target);

            G4AutoLock lock(&aMutex);
            genbos_event(&fefot[threadID], &fnreac[threadID], &fnp[threadID], fid[threadID].data(),
                         fpx[threadID].data(), fpy[threadID].data(), fpz[threadID].data());
            // genbos_event(&fefot[threadID], &fnreac[threadID], &fnp[threadID], fid[threadID], fpx[threadID],
            //             fpy[threadID], fpz[threadID]);
#endif // GENBOS


            /*

           //fGenbosClass->SetEgMinMax(400.*MeV,650.*MeV);

           fGenbosClass->GenbosGenerator();

           efot = fGenbosClass->GetEfot();
           nreac = fGenbosClass->GetNreac();
           np = fGenbosClass->GetNp();
           idg = fGenbosClass->GetId();
           cx = fGenbosClass->GetPx();
           cy = fGenbosClass->GetPy();
           cz = fGenbosClass->GetPz();
           */

            for (G4int i = 0; i < fnp[threadID]; i++)
            {

                // G4cerr<<"fpx[threadID][i] = " <<fpx[threadID][i]<<" fpy[threadID][i] = " <<fpy[threadID][i]<< "
                // fpz[threadID][i] = " <<fpz[threadID][i] <<std::endl;
                Momentum = G4ParticleMomentum(fpx[threadID][i], fpy[threadID][i], fpz[threadID][i]);
                if (Momentum.theta() < THDN)
                    continue;
                if (fabs(Momentum.phi() - PHIC) < DPHI)
                    qq |= 1;
                if (fabs(Momentum.phi() + PHIC) < DPHI)
                    qq |= 2;
            }
        }

        // Vertex position  ------------

        G4double Xbeam = 0., Ybeam = 0.;

        // #ifndef isGENforTAGG
        vertex = fGeneratorActionTaggSys->GenVertex(Xbeam, Ybeam, Xsigma_beam, Ysigma_beam);

        vertex.rotateY(-alpha0_GEM); // поворот ячейки


        xx_cell = vertex.getX();
        yy_cell = vertex.getY();
        zz_cell = vertex.getZ();

        // #endif

        Egamma = fefot[threadID] * GeV;


        // G4cout<<"**** Eg="<<Egamma<<"  np="<<np<<G4endl;


        // electron_initial_4vec += deuteron_initial_4vec;

        // electron_final_4vec = electron_initial_4vec;

        // electron_final_4vec = electron_initial_4vec + deuteron_initial_4vec;

        for (int i = 0; i < fnp[threadID]; i++)
        {
            G4double mass = 0.;
            G4double kinetic_energy = 0.;

            Momentum = G4ParticleMomentum(fpx[threadID][i], fpy[threadID][i], fpz[threadID][i]);
            Momentum *= GeV;

            particle = particleTable->FindParticle(part_name[threadID][fid[threadID][i]]);

            mass = particle->GetPDGMass();
            kinetic_energy = sqrt(Momentum.mag2() + pow(mass, 2.0)) - mass;


            G4double Pparticle_genbos_initial = sqrt(kinetic_energy * (kinetic_energy + 2. * mass)); // модуль импульса


            // particle_genbos_4vec.setVectM(Momentum, mass);
            // particle_genbos_4vec.setVectM(G4ThreeVector(0,0.,0.), 400 * MeV);

            particle_genbos_4vec.setVect(Momentum);
            particle_genbos_4vec.setE(kinetic_energy + mass);

            // particle_genbos_4vec.setVect(G4ThreeVector(0., 0., 0.));
            // particle_genbos_4vec.setE(0.);


            // electron_final_4vec->operator-=particle_genbos_4vec;
            // electron_final_4vec->operator-=(particle_genbos_4vec->);
            // electron_final_4vec -= particle_genbos_4vec;

            particle_all_genbos_4vec += particle_genbos_4vec;

#ifndef isGENforTAGG
            fParticleGun->SetParticleEnergy(kinetic_energy);
            fParticleGun->SetParticleMomentumDirection(Momentum);
            //     particleGun = new G4ParticleGun(1);
            //     particleGun->SetParticleMomentum(Mom);
            fParticleGun->SetParticleDefinition(particle);
            fParticleGun->SetParticlePosition(vertex);
            fParticleGun->GeneratePrimaryVertex(event);
#endif

#ifdef isGENforTAGG
            // G4DynamicParticle *dynParticle = new G4DynamicParticle(particle, Momentum, energy);
            // // 4. Создаем новый трек в текущей позиции и с текущим временем
            // G4ThreeVector position = postStepPoint->GetPosition();
            // G4double globalTime = postStepPoint->GetGlobalTime();
            //
            // newTrack = new G4Track(dynParticle, globalTime, position);
            //
            // // Обязательно указываем ID родительского трека и разрешаем трекинг
            // newTrack->SetParentID(step->GetTrack()->GetTrackID());
            // newTrack->SetTrackStatus(fAlive);
            // // 5. Добавляем трек в список вторичных частиц текущего шага
            // steppingManager->GetfSecondary()->push_back(newTrack);
#endif
            //     delete particleGun;
        }

        // particle_all_genbos_4vec += proton_initial_4vec + electron_initial_4vec;

        electron_final_4vec = (electron_initial_4vec + neutron_initial_4vec - particle_all_genbos_4vec);

        // G4double kinetic_energy = particle_all_genbos_4vec.getT() - particle_all_genbos_4vec.mag();
        //
        // G4cerr << " " << kinetic_energy <<" " << particle_all_genbos_4vec.getT() << " " <<
        // particle_all_genbos_4vec.mag() << G4endl; G4cerr << " " <<1000.*(particle_all_genbos_4vec.getV().theta()) <<"
        // " << particle_all_genbos_4vec.getV().phi() << G4endl; G4cerr << "Egamma " << Egamma << G4endl; G4cerr <<
        // G4endl; G4cerr << G4endl;

        G4double kinetic_energy = electron_final_4vec.getT() - electron_final_4vec.mag();

        // G4cerr << " " << kinetic_energy <<" " << electron_final_4vec.getT() << " " <<  electron_final_4vec.mag() <<
        // G4endl; G4cerr << " " <<1000.*(electron_final_4vec.getV().theta()) <<" " << electron_final_4vec.getV().phi()
        // << G4endl; G4cerr << "Egamma " << Egamma << G4endl; G4cerr << "Ebeam_final " << Ebeam0 * MeV - Egamma <<
        // G4endl; G4cerr << G4endl; G4cerr << G4endl;
    }

    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    void GenbosClass::DoRandomize()
    {
        // Привязка генератора к системному времени (через устройство)
        // Этот метод работает только в Линукс

        if (rndmFlag == "on")
        {
            // Randomizer ;-)
            // G4AutoLock lock(&aMutex);
            G4int i = 0;
            long prand = 1;

#ifdef GENBOS
            i = open("/dev/urandom", O_RDONLY);
            // i = 5;
#endif // GENBOS


            if (i < 0)
                prand = time(NULL);
            else
            {
#ifdef GENBOS
                read(i, &prand, sizeof(long));
                close(i);
#endif // GENBOS
            }
            prand &= 0xFFFFFF;
            i = (G4int)prand;
            CLHEP::HepRandom::setTheSeed(prand);
            G4cout << "\n/\\/\\/\\ Randomizied !  prand = " << prand << " /\\/\\/\\" << G4endl;
            ;
#ifdef GENBOS
            //  G4AutoLock lock(&aMutex);
            genbos_rand(&i);
#endif // GENBOS


            // fGenbosClass->SetRandom(i);
            // ---------------------
        }
    }


    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    void GenbosClass::PrepareNames()
    {

        //       PDG-id                 g, e+, e-, mu+, mu-, pi0, pi+, pi-, K0L, K+, K-,
        G4int partid[64] = {1, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12,
                            //                 n, p, K0S,eta,Lambda,sigma+,
                            13, 14, 16, 17, 18, 19,
                            //               sigma0,sigma-,omega,rho+,rho0,rho-
                            20, 21, 60, 58, 57, 59,
                            //               deuteron
                            45, -1};
        const char partname[64][12] = {"gamma",  "e+",     "e-",     "mu+",     "mu-",    "pi0",    "pi+",  "pi-",
                                       "kaon0L", "kaon+",  "kaon-",  "neutron", "proton", "kaon0S", "eta",  "lambda",
                                       "sigma+", "sigma0", "sigma-", "omega",   "rho+",   "rho0",   "rho-", "deuteron"};

        for (G4int thread_id = 0; thread_id < 20; thread_id++)
        {
            for (G4int i = 0; i < 64; i++)
            {
                part_name[thread_id][i] = "";
            }
            G4int i = 0;
            while (partid[i] >= 0 && partid[i] < 64)
            {
                part_name[thread_id][partid[i]] = partname[i];
                i++;
            }
        }
    }


    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    void GenbosClass::SetMode(G4int val_mode)
    {
        G4int nreac, ireac[40];
        Mode = val_mode;

        // //   if (val_mode == 34) { // это p+n
        // memset(ireac, 0, sizeof(ireac));
        // nreac = 1;
        // ireac[0] = val_mode;
        // // G4AutoLock lock(&aMutex);
        // genbos_reactions_(&nreac, ireac);
        // //  genbos_start_(&FileNum);

        //  G4AutoLock lock(&aMutex);

        if (Mode == 34)
        {
            // это p+n
            memset(ireac, 0, sizeof(ireac));
            nreac = 1;
            ireac[0] = 34;
            // fGenbosClass->SetMode(Mode);
        }

        if (Mode == 100)
        {
            // это тип 3 и 8 и 18 только реакции с двумя протонами и пи-мезоном(и)
            memset(ireac, 0, sizeof(ireac));
            nreac = 3;
            ireac[0] = 3;
            ireac[1] = 8;
            ireac[2] = 18;
            // fGenbosClass->SetMode(Mode);
        }

        if (Mode == 200)
        {
            // это тип 1,2,5,6,7,14,15 только реакции на водороде с протоном в конечном состоянии + фоновые
            memset(ireac, 0, sizeof(ireac));
            nreac = 7;
            ireac[0] = 1;
            ireac[1] = 2;
            ireac[2] = 5;
            ireac[3] = 6;
            ireac[4] = 7;
            ireac[5] = 15;
            ireac[6] = 16;
            // fGenbosClass->SetMode(Mode);

#ifdef GENBOS
            //  0-neutron 1-proton 2-deuteron
            G4int target;
            target_type[threadID] = 1;
            target = target_type[threadID];
            genbos_targ(&target); // обязательно нужно задать мишень свободный водород

#endif // GENBOS
        }

        // G4AutoLock lock(&aMutex);
#ifdef GENBOS


        genbos_reactions(&nreac, ireac);
        genbos_start(&FileNum[threadID]);
#endif // GENBOS

        //   }
    }


    //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

    // #endif //GENBOSCLASSON


} // namespace Cosmic
