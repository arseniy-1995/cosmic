//
// Created by yurchenko on 19.11.2026.
//

#ifndef COSMIC_CONSTANTSTAGGSYS_HH
#define COSMIC_CONSTANTSTAGGSYS_HH

#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"

constexpr G4int fNof_GEM = 3;
constexpr G4double GEM_threshold_TDC = 0.1 * keV;

// геометрия системы мечания

constexpr G4double alpha0_GEM = 37.0 * mrad; // mrad
constexpr G4double theta0_GEM = 47.0 * mrad;
constexpr G4double D_GEM = 320.0 * mm;
constexpr G4double L0_GEM =
    310.0 * mm + 00.0 * mm; // расстояние от центра мишени по Мальцеву 310 мм + 30 мм, по чертежу 350?? мм
constexpr G4double Z1_GEM = 130.0 * mm;
constexpr G4double L1_GEM = 83.0 * mm;
constexpr G4double L2_GEM = 83.0 * mm;
constexpr G4double L_GEM = 166.0 * mm;

constexpr G4double X00_GEM = 0.0 * mm; // добавка к вертикальной координате 2.0 * mm
constexpr G4double X10_GEM = 32.0 * mm + X00_GEM;
constexpr G4double X20_GEM = 38.0 * mm + X00_GEM;
constexpr G4double X30_GEM = 63.0 * mm + X00_GEM;

constexpr G4double Y00_GEM = 0.0 * mm; // добавка к горизонтальной координате
constexpr G4double Y10_GEM = 16.7 * mm + Y00_GEM;
constexpr G4double Y20_GEM = 15.5 * mm + Y00_GEM;
constexpr G4double Y30_GEM = 18.8 * mm + Y00_GEM;

constexpr G4double DENSITY_LO = 1.032; // scintill. density - for light output calculation

// магнитные поля

constexpr G4double fMinStepVolume = 1.0 * mm; // для степпера объема
constexpr G4double fMinStepField = 0.05 * mm; // для степпера поля minimal step of 1 mm is default
constexpr G4bool allLocalField = true;

// constexpr G4double FieldD2_y_const =  -0.55 * tesla;
// constexpr G4double FieldD2_y_const =  -0.699 * tesla; // мои оценки
// constexpr G4double FieldD2_y_const =  -0.79 * tesla; // из программы Мишнева 19.75 kGs для 2 GeV
// constexpr G4double FieldD2_y_const =  -0.765 * tesla; // из сайта ВЭПП-3 0.765 или 0.752
// constexpr G4double FieldD2_y_const =  -0.88 * tesla; // подгон поля, чтобы электроны вылетали через берилиевое окно
// constexpr G4double FieldD2_y_const =  -0.61 * tesla; // оценка поля из трекинга GEANT, чтобы была корреляция по
// энергии
constexpr G4double FieldD2_y_const =
    -0.70074 * tesla; // поле, чтобы пучок выходил точно при 47 мрад при запущенном под улом - 37 mrad

constexpr G4double FieldD2_add_y_const = FieldD2_y_const; // добавочное поле на краях магнита

// constexpr  G4double FieldD1_y_const =  0.91 * tesla; // из программы Мишнева 22.76 kGs для 2 GeV
// constexpr  G4double FieldD3_y_const =  0.88 * tesla; // из программы Мишнева 21.27 kGs для 2 GeV
constexpr G4double FieldD1_y_const =
    0.8218 * tesla; //  поле, чтобы пучок выходил точно при -37 мрад при запущенном под улом 0 mrad
constexpr G4double FieldD3_y_const =
    0.8655 * tesla; //  поле, чтобы пучок выходил точно при 0 мрад при запущенном под улом 47 mrad

constexpr G4double FieldGradientQF_const = 0.176 * tesla / cm; // 0.44 для 2 GeV
constexpr G4double FieldGradientQD_const = -0.176 * tesla / cm;
// constexpr G4double FieldGradientQF_const = 0.44 * tesla / cm; // 0.44 для 2 GeV
// constexpr G4double FieldGradientQD_const = -0.44 * tesla / cm;


#endif // COSMIC_CONSTANTSTAGGSYS_HH
