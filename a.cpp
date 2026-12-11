#include <iostream>
#include <string>
#include <iomanip>
#include <exception>

using namespace std;

class MagneticBottleBreachException : public exception {
private:
    string criticalAlert;

public:
    MagneticBottleBreachException(string alert) : criticalAlert(alert) {}

    const char* what() const noexcept override {
        return criticalAlert.c_str();
    }
};

template <typename T>
class ContainmentRingBuffer {
private:
    T fluxSamples[3];
    int count;

public:
    ContainmentRingBuffer() : count(0) {}

    void pushFlux(T val) {
        if (count < 3) {
            fluxSamples[count++] = val;
        }
    }

    T getDelta() const {
        if (count < 2) {
            return 0;
        }
        return fluxSamples[count - 1] - fluxSamples[0];
    }
};

class AnnihilationVaultMonitor {
private:
    string bunkerSector;
    double gammaRadiationMicroSv;

public:
    AnnihilationVaultMonitor(string sector, double radiation)
        : bunkerSector(sector), gammaRadiationMicroSv(radiation) {}

    void verifyVaultShielding() const {
        cout << "Monitored by Subterranean Vault [" << bunkerSector << "] (Ambient Gamma: "
             << fixed << setprecision(2) << gammaRadiationMicroSv << " uSv/h)." << endl;
    }
};

class SuperconductingSolenoid {
private:
    double axialFieldTesla;

public:
    SuperconductingSolenoid(double tesla) : axialFieldTesla(tesla) {}

    void verifyMagneticTrap() const {
        if (axialFieldTesla < 5.0) {
            throw MagneticBottleBreachException("CONFINEMENT FAILURE: Axial magnetic field dropped below 5.0 Tesla.");
        }
        cout << "Superconducting Penning solenoid locked at " << fixed << setprecision(2)
             << axialFieldTesla << " Tesla." << endl;
    }
};

class AntimatterTrapUnit {
protected:
    string trapID;
    bool plasmaSuspended;

public:
    static int activeTraps;

    AntimatterTrapUnit(string id) : trapID(id), plasmaSuspended(true) {
        activeTraps++;
    }

    virtual ~AntimatterTrapUnit() {
        activeTraps--;
    }

    virtual void runContainmentDiagnostic() = 0;

    friend class ContainmentProtocolChief;

    friend ostream& operator<<(ostream& out, const AntimatterTrapUnit& unit) {
        out << "[Penning Trap: " << unit.trapID << " | Plasma: " << (unit.plasmaSuspended ? "SUSPENDED" : "NEUTRALIZED") << "]";
        return out;
    }
};

int AntimatterTrapUnit::activeTraps = 0;

class ElectrostaticWellModule : virtual public AntimatterTrapUnit {
protected:
    double electrodePotentialKV;

public:
    ElectrostaticWellModule(string id, double kv) : AntimatterTrapUnit(id), electrodePotentialKV(kv) {}

    void checkQuadrupoleElectrodes() {
        cout << "Quadrupole end-cap electrodes [" << trapID << "] biased at " << electrodePotentialKV << " kV." << endl;
    }
};

class CryoVacuumModule : virtual public AntimatterTrapUnit {
protected:
    double vacuumPressurePicoTorr;

public:
    CryoVacuumModule(string id, double pressure) : AntimatterTrapUnit(id), vacuumPressurePicoTorr(pressure) {}

    void verifyExtremeVacuum() {
        if (vacuumPressurePicoTorr > 10.0) {
            throw MagneticBottleBreachException("VACUUM CONTAMINATION: Trap chamber exceeded 10.0 pTorr annihilation limit.");
        }
        cout << "Cryo-pumped chamber [" << trapID << "] extreme vacuum at " << vacuumPressurePicoTorr << " pTorr." << endl;
    }
};

class AntiprotonStorageCell : public ElectrostaticWellModule, public CryoVacuumModule {
private:
    SuperconductingSolenoid magnetCore;
    AnnihilationVaultMonitor* vaultMonitor;
    ContainmentRingBuffer<double> stabilityLog;
    double storedAntiprotonsBillions;

public:
    AntiprotonStorageCell(string id, double potentialKV, double vacuumPTorr, double tesla, AnnihilationVaultMonitor* monitor, double countBillions)
        : AntimatterTrapUnit(id),
          ElectrostaticWellModule(id, potentialKV),
          CryoVacuumModule(id, vacuumPTorr),
          magnetCore(tesla),
          vaultMonitor(monitor),
          storedAntiprotonsBillions(countBillions) {
        stabilityLog.pushFlux(tesla - 0.04);
        stabilityLog.pushFlux(tesla - 0.01);
        stabilityLog.pushFlux(tesla);
    }

    ~AntiprotonStorageCell() {
        cout << "Trap " << trapID << " antiprotons safely dumped into tungsten target and magnets ramped down." << endl;
    }

    bool operator>(const AntiprotonStorageCell& other) const {
        return this->storedAntiprotonsBillions > other.storedAntiprotonsBillions;
    }

    void runContainmentDiagnostic() override {
        cout << "\n--- Antimatter Penning-Trap Telemetry: " << *this << " ---" << endl;
        if (vaultMonitor != nullptr) {
            vaultMonitor->verifyVaultShielding();
        }
        magnetCore.verifyMagneticTrap();
        checkQuadrupoleElectrodes();
        verifyExtremeVacuum();
        cout << "Magnetic Flux Drift Delta: " << fixed << setprecision(2) << stabilityLog.getDelta() << " Tesla" << endl;
        cout << "Confined Antiproton Density: " << setprecision(1) << storedAntiprotonsBillions << " Billion particles" << endl;
    }
};

class ContainmentProtocolChief {
public:
    void executeControlledDump(AntimatterTrapUnit& unit) {
        unit.plasmaSuspended = false;
        cout << "Protocol Chief Override -> Controlled annihilation dump executed on " << unit.trapID << endl;
    }
};

int main() {
    AnnihilationVaultMonitor cernVault("CERN-AD-VAULT-01", 0.14);

    AntiprotonStorageCell* cellAlpha = new AntiprotonStorageCell("ALPHA-TRAP-01", 14.5, 2.4, 6.50, &cernVault, 450.0);
    AntiprotonStorageCell* cellBeta = new AntiprotonStorageCell("BASE-TRAP-02", 12.0, 15.8, 5.80, &cernVault, 320.0);

    AntimatterTrapUnit* containmentGrid[2] = { cellAlpha, cellBeta };

    for (int i = 0; i < 2; i++) {
        try {
            containmentGrid[i]->runContainmentDiagnostic();
        } catch (const MagneticBottleBreachException& e) {
            cout << "EXCEPTION CAUGHT -> " << e.what() << endl;
        }
    }

    if (*cellAlpha > *cellBeta) {
        cout << "\nStorage Benchmark: ALPHA-TRAP-01 holds higher confined antiproton density." << endl;
    }

    ContainmentProtocolChief chief;
    chief.executeControlledDump(*cellAlpha);

    cout << "\nActive Antimatter Traps: " << AntimatterTrapUnit::activeTraps << endl;

    for (int i = 0; i < 2; i++) {
        delete containmentGrid[i];
    }

    cout << "Active Traps After Neutralization: " << AntimatterTrapUnit::activeTraps << endl;

    return 0;
}
