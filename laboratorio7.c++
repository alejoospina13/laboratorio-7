#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Cuenta {
private:
    string titular;
    int numeroCuenta;
    double saldo;
    vector<string> historial;

public:
    Cuenta(string t, int n, double s) {
        titular = t;
        numeroCuenta = n;
        saldo = s;
        historial.push_back("Cuenta creada con saldo inicial: " + to_string(s));
    }

    int getNumeroCuenta() const {
        return numeroCuenta;
    }

    void depositar(double monto) {
        if (monto > 0) {
            saldo += monto;
            historial.push_back("Deposito: +" + to_string(monto));
            cout << "Deposito realizado.\n";
        } else {
            cout << "Monto invalido.\n";
        }
    }

    bool retirar(double monto) {
        if (monto > 0 && monto <= saldo) {
            saldo -= monto;
            historial.push_back("Retiro: -" + to_string(monto));
            cout << "Retiro realizado.\n";
            return true;
        } else {
            cout << "Fondos insuficientes o monto invalido.\n";
            return false;
        }
    }

    bool transferir(Cuenta &destino, double monto) {
        if (monto > 0 && monto <= saldo) {
            saldo -= monto;
            destino.saldo += monto;

            historial.push_back("Transferencia enviada: -" + to_string(monto));
            destino.historial.push_back("Transferencia recibida: +" + to_string(monto));

            cout << "Transferencia realizada.\n";
            return true;
        } else {
            cout << "Transferencia no valida.\n";
            return false;
        }
    }

    void mostrarInformacion() const {
        cout << "\nTitular: " << titular << endl;
        cout << "Numero de cuenta: " << numeroCuenta << endl;
        cout << "Saldo: " << saldo << endl;
    }

    void mostrarHistorial() const {
        cout << "\nHistorial de operaciones:\n";
        for (size_t i = 0; i < historial.size(); i++) {
            cout << "- " << historial[i] << endl;
        }
    }
};

Cuenta* buscarCuenta(vector<Cuenta> &cuentas, int numero) {
    for (size_t i = 0; i < cuentas.size(); i++) {
        if (cuentas[i].getNumeroCuenta() == numero) {
            return &cuentas[i];
        }
    }
    return nullptr;
}

int main() {
    vector<Cuenta> cuentas;
    int opcion;

    do {
        cout << "\n SIMULADOR BANCARIO \n";
        cout << "1. Crear cuenta\n";
        cout << "2. Depositar\n";
        cout << "3. Retirar\n";
        cout << "4. Transferir\n";
        cout << "5. Mostrar cuenta\n";
        cout << "6. Mostrar historial\n";
        cout << "0. Salir\n";
        cout << "Seleccione opcion: ";
        cin >> opcion;

        if (opcion == 1) {
            string titular;
            int numero;
            double saldo;

            cin.ignore();
            cout << "Titular: ";
            getline(cin, titular);
            cout << "Numero de cuenta: ";
            cin >> numero;
            cout << "Saldo inicial: ";
            cin >> saldo;

            cuentas.push_back(Cuenta(titular, numero, saldo));
            cout << "Cuenta creada correctamente.\n";
        }

        else if (opcion == 2) {
            int numero;
            double monto;
            cout << "Numero de cuenta: ";
            cin >> numero;

            Cuenta* cuenta = buscarCuenta(cuentas, numero);

            if (cuenta != nullptr) {
                cout << "Monto a depositar: ";
                cin >> monto;
                cuenta->depositar(monto);
            } else {
                cout << "Cuenta no encontrada.\n";
            }
        }

        else if (opcion == 3) {
            int numero;
            double monto;
            cout << "Numero de cuenta: ";
            cin >> numero;

            Cuenta* cuenta = buscarCuenta(cuentas, numero);

            if (cuenta != nullptr) {
                cout << "Monto a retirar: ";
                cin >> monto;
                cuenta->retirar(monto);
            } else {
                cout << "Cuenta no encontrada.\n";
            }
        }

        else if (opcion == 4) {
            int origen, destino;
            double monto;

            cout << "Cuenta origen: ";
            cin >> origen;
            cout << "Cuenta destino: ";
            cin >> destino;

            Cuenta* cuentaOrigen = buscarCuenta(cuentas, origen);
            Cuenta* cuentaDestino = buscarCuenta(cuentas, destino);

            if (cuentaOrigen != nullptr && cuentaDestino != nullptr) {
                cout << "Monto a transferir: ";
                cin >> monto;
                cuentaOrigen->transferir(*cuentaDestino, monto);
            } else {
                cout << "Una o ambas cuentas no existen.\n";
            }
        }

        else if (opcion == 5) {
            int numero;
            cout << "Numero de cuenta: ";
            cin >> numero;

            Cuenta* cuenta = buscarCuenta(cuentas, numero);

            if (cuenta != nullptr) {
                cuenta->mostrarInformacion();
            } else {
                cout << "Cuenta no encontrada.\n";
            }
        }

        else if (opcion == 6) {
            int numero;
            cout << "Numero de cuenta: ";
            cin >> numero;

            Cuenta* cuenta = buscarCuenta(cuentas, numero);

            if (cuenta != nullptr) {
                cuenta->mostrarHistorial();
            } else {
                cout << "Cuenta no encontrada.\n";
            }
        }

    } while (opcion != 0);

    return 0;
}
