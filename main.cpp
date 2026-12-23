#include "barracks.h"

int main() {
    addressTree barracksTree = NULL;
    TrainingQueue trainingQueue;
    ArmyCamp armyCamp;

    int levelBarracks = 1;
    int elixir = 2000;
    int pilihan;
    time_t lastUpdate = time(NULL);

    seedInitialTroops(barracksTree);
    createQueue(trainingQueue);
    createArmyCamp(armyCamp, 40);

    do {
        syncRealtimeTraining(trainingQueue, armyCamp, lastUpdate);

        cout << "\n======================================================" << endl;
        cout << "   CLASH OF CLANS - BARRACKS & ARMY CAMP SIMULATOR    " << endl;
        cout << "======================================================" << endl;
        cout << "Level Barracks : Lv." << levelBarracks << " | Elixir : " << elixir
             << " | Camp : " << armyCamp.usedSpace << "/" << armyCamp.maxSpace << " Space" << endl;
        cout << "------------------------------------------------------" << endl;
        cout << "1. Lihat Pohon Pasukan (Barracks Tech Tree)" << endl;
        cout << "2. Latih Pasukan (Enqueue ke Antrean)" << endl;
        cout << "3. Lihat Antrean Pelatihan (Training Queue)" << endl;
        cout << "4. Majukan Waktu Simulasi (Fast-Forward)" << endl;
        cout << "5. Lihat Isi Army Camp" << endl;
        cout << "6. Upgrade Level Barracks" << endl;
        cout << "7. Batalkan Antrean Terakhir" << endl;
        cout << "0. Keluar" << endl;
        cout << "------------------------------------------------------" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << ">> Input tidak valid! Masukkan angka menu." << endl;
            pilihan = -1;
            continue;
        }

        syncRealtimeTraining(trainingQueue, armyCamp, lastUpdate);

        switch (pilihan) {
            case 1:
                cout << "\n=== BARRACKS TECH TREE ===" << endl;
                displayTroopTree(barracksTree, 0);
                break;
            case 2: {
                cout << "\n=== DAFTAR PASUKAN ===" << endl;
                displayTroopTree(barracksTree, 0);
                int idTroop;
                cout << "Masukkan ID pasukan yang ingin dilatih: ";
                cin >> idTroop;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << ">> ID pasukan harus berupa angka!" << endl;
                } else {
                    trainTroop(trainingQueue, barracksTree, elixir, armyCamp, idTroop);
                }
                break;
            }
            case 3:
                cout << "\n=== ANTREAN PELATIHAN (FIFO) ===" << endl;
                displayQueue(trainingQueue);
                break;
            case 4: {
                int detik;
                cout << "Masukkan durasi waktu maju (detik): ";
                cin >> detik;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << ">> Durasi harus berupa angka!" << endl;
                } else {
                    syncRealtimeTraining(trainingQueue, armyCamp, lastUpdate);
                    advanceTime(trainingQueue, armyCamp, detik);
                    lastUpdate = time(NULL);
                }
                break;
            }
            case 5:
                cout << "\n=== ISI ARMY CAMP ===" << endl;
                displayArmyCamp(armyCamp);
                break;
            case 6:
                upgradeBarracks(barracksTree, levelBarracks, elixir);
                break;
            case 7:
                cancelLastTraining(trainingQueue, elixir);
                break;
            case 0:
                cout << ">> Keluar dari simulasi. Terima kasih!" << endl;
                break;
            default:
                cout << ">> Pilihan menu tidak tersedia!" << endl;
        }
    } while (pilihan != 0);

    return 0;
}
