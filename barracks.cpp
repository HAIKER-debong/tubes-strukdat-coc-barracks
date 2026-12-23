#include "barracks.h"

addressTree createTroopNode(TroopInfo info) {
    addressTree newNode = new NodeTree;
    newNode->info = info;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void insertTroopLeft(addressTree parent, TroopInfo info) {
    if (parent != NULL) {
        parent->left = createTroopNode(info);
    }
}

void insertTroopRight(addressTree parent, TroopInfo info) {
    if (parent != NULL) {
        parent->right = createTroopNode(info);
    }
}

addressTree searchTroop(addressTree root, int idTroop) {
    if (root == NULL) {
        return NULL;
    }
    if (root->info.idTroop == idTroop) {
        return root;
    }
    addressTree foundLeft = searchTroop(root->left, idTroop);
    if (foundLeft != NULL) {
        return foundLeft;
    }
    return searchTroop(root->right, idTroop);
}

void displayTroopTree(addressTree root, int level) {
    if (root == NULL) {
        return;
    }
    for (int i = 0; i < level; i++) {
        cout << "    ";
    }
    if (level > 0) {
        cout << "|-- ";
    }
    cout << "[" << root->info.idTroop << "] " << root->info.namaTroop
         << " (Req Lv." << root->info.requiredLevel
         << " | Elixir: " << root->info.biayaElixir
         << " | Waktu: " << root->info.waktuLatih << "s"
         << " | Space: " << root->info.housingSpace << ") - "
         << (root->info.unlocked ? "UNLOCKED" : "LOCKED") << endl;

    displayTroopTree(root->left, level + 1);
    displayTroopTree(root->right, level + 1);
}

void unlockTroopsByLevel(addressTree root, int levelBarracks) {
    if (root == NULL) {
        return;
    }
    if (root->info.requiredLevel <= levelBarracks) {
        root->info.unlocked = true;
    }
    unlockTroopsByLevel(root->left, levelBarracks);
    unlockTroopsByLevel(root->right, levelBarracks);
}

void createQueue(TrainingQueue &Q) {
    Q.head = NULL;
    Q.tail = NULL;
}

bool isQueueEmpty(TrainingQueue Q) {
    return (Q.head == NULL);
}

void enqueueTroop(TrainingQueue &Q, TroopInfo info) {
    addressQueue newNode = new ElmQueue;
    newNode->namaTroop = info.namaTroop;
    newNode->sisaWaktu = info.waktuLatih;
    newNode->biayaElixir = info.biayaElixir;
    newNode->housingSpace = info.housingSpace;
    newNode->next = NULL;

    if (isQueueEmpty(Q)) {
        Q.head = newNode;
        Q.tail = newNode;
    } else {
        Q.tail->next = newNode;
        Q.tail = newNode;
    }
}

void dequeueTroop(TrainingQueue &Q, ElmQueue &out) {
    if (isQueueEmpty(Q)) {
        return;
    }
    addressQueue temp = Q.head;
    out.namaTroop = temp->namaTroop;
    out.sisaWaktu = temp->sisaWaktu;
    out.biayaElixir = temp->biayaElixir;
    out.housingSpace = temp->housingSpace;
    out.next = NULL;

    Q.head = Q.head->next;
    if (Q.head == NULL) {
        Q.tail = NULL;
    }
    delete temp;
}

void displayQueue(TrainingQueue Q) {
    if (isQueueEmpty(Q)) {
        cout << "  (Antrean pelatihan kosong)" << endl;
        return;
    }
    addressQueue curr = Q.head;
    int idx = 1;
    while (curr != NULL) {
        cout << "  " << idx << ". " << curr->namaTroop
             << " | Sisa waktu: " << curr->sisaWaktu << "s"
             << " | Space: " << curr->housingSpace;
        if (idx == 1) {
            cout << " [SEDANG DIMASAK]";
        }
        cout << endl;
        curr = curr->next;
        idx++;
    }
}

int getTotalQueueSpace(TrainingQueue Q) {
    int total = 0;
    addressQueue curr = Q.head;
    while (curr != NULL) {
        total += curr->housingSpace;
        curr = curr->next;
    }
    return total;
}

void createArmyCamp(ArmyCamp &camp, int maxSpace) {
    camp.head = NULL;
    camp.usedSpace = 0;
    camp.maxSpace = maxSpace;
}

void addTroopToCamp(ArmyCamp &camp, string namaTroop, int housingSpace) {
    addressCamp newNode = new ElmCamp;
    newNode->namaTroop = namaTroop;
    newNode->housingSpace = housingSpace;
    newNode->next = NULL;

    if (camp.head == NULL) {
        camp.head = newNode;
    } else {
        addressCamp curr = camp.head;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = newNode;
    }
    camp.usedSpace += housingSpace;
}

void displayArmyCamp(ArmyCamp camp) {
    cout << "Kapasitas Army Camp: " << camp.usedSpace << " / " << camp.maxSpace << " Space" << endl;
    if (camp.head == NULL) {
        cout << "  (Army Camp masih kosong)" << endl;
        return;
    }
    addressCamp curr = camp.head;
    int idx = 1;
    while (curr != NULL) {
        cout << "  " << idx << ". " << curr->namaTroop
             << " (" << curr->housingSpace << " Space)" << endl;
        curr = curr->next;
        idx++;
    }
}

void seedInitialTroops(addressTree &root) {
    TroopInfo barb = {1, "Barbarian", 1, 25, 5, 1, true};
    TroopInfo arch = {2, "Archer", 2, 50, 8, 1, false};
    TroopInfo giant = {3, "Giant", 3, 250, 15, 5, false};
    TroopInfo wiz = {4, "Wizard", 4, 450, 20, 4, false};
    TroopInfo dragon = {5, "Dragon", 5, 1000, 30, 20, false};

    root = createTroopNode(barb);
    insertTroopLeft(root, arch);
    insertTroopRight(root, giant);
    insertTroopLeft(root->left, wiz);
    insertTroopRight(root->right, dragon);
}

void trainTroop(TrainingQueue &Q, addressTree root, int &elixir, ArmyCamp camp, int idTroop) {
    addressTree found = searchTroop(root, idTroop);
    if (found == NULL) {
        cout << ">> Pasukan dengan ID " << idTroop << " tidak ditemukan!" << endl;
        return;
    }
    if (!found->info.unlocked) {
        cout << ">> Gagal! " << found->info.namaTroop
             << " masih LOCKED (butuh Barracks Lv." << found->info.requiredLevel << ")." << endl;
        return;
    }
    if (elixir < found->info.biayaElixir) {
        cout << ">> Gagal! Elixir tidak mencukupi (butuh "
             << found->info.biayaElixir << ", sisa " << elixir << ")." << endl;
        return;
    }
    int totalSpace = camp.usedSpace + getTotalQueueSpace(Q) + found->info.housingSpace;
    if (totalSpace > camp.maxSpace) {
        cout << ">> Gagal! Kapasitas Army Camp penuh ("
             << camp.usedSpace + getTotalQueueSpace(Q) << "/" << camp.maxSpace
             << ", butuh " << found->info.housingSpace << " space)." << endl;
        return;
    }

    elixir -= found->info.biayaElixir;
    enqueueTroop(Q, found->info);
    cout << ">> Berhasil! " << found->info.namaTroop
         << " masuk antrean pelatihan (" << found->info.waktuLatih << "s)." << endl;
}

void advanceTime(TrainingQueue &Q, ArmyCamp &camp, int detik) {
    if (detik <= 0) {
        cout << ">> Masukkan durasi waktu yang valid (> 0 detik)." << endl;
        return;
    }
    if (isQueueEmpty(Q)) {
        cout << ">> Tidak ada pasukan dalam antrean pelatihan." << endl;
        return;
    }

    int sisaDetik = detik;
    cout << ">> Memajukan waktu simulasi +" << detik << " detik..." << endl;

    while (sisaDetik > 0 && !isQueueEmpty(Q)) {
        if (sisaDetik >= Q.head->sisaWaktu) {
            sisaDetik -= Q.head->sisaWaktu;
            ElmQueue selesai;
            dequeueTroop(Q, selesai);
            addTroopToCamp(camp, selesai.namaTroop, selesai.housingSpace);
            cout << "   [SELESAI] " << selesai.namaTroop << " telah masuk ke Army Camp!" << endl;
        } else {
            Q.head->sisaWaktu -= sisaDetik;
            cout << "   [PROSES] " << Q.head->namaTroop
                 << " sisa waktu pelatihan: " << Q.head->sisaWaktu << "s." << endl;
            sisaDetik = 0;
        }
    }
}

void syncRealtimeTraining(TrainingQueue &Q, ArmyCamp &camp, time_t &lastUpdate) {
    time_t now = time(NULL);
    int elapsed = (int)difftime(now, lastUpdate);
    lastUpdate = now;

    if (elapsed <= 0 || isQueueEmpty(Q)) {
        return;
    }

    int sisaDetik = elapsed;
    while (sisaDetik > 0 && !isQueueEmpty(Q)) {
        if (sisaDetik >= Q.head->sisaWaktu) {
            sisaDetik -= Q.head->sisaWaktu;
            ElmQueue selesai;
            dequeueTroop(Q, selesai);
            addTroopToCamp(camp, selesai.namaTroop, selesai.housingSpace);
            cout << ">> [REAL-TIME] " << selesai.namaTroop << " selesai dilatih dan masuk Army Camp!" << endl;
        } else {
            Q.head->sisaWaktu -= sisaDetik;
            sisaDetik = 0;
        }
    }
}

void upgradeBarracks(addressTree root, int &levelBarracks, int &elixir) {
    if (levelBarracks >= 5) {
        cout << ">> Barracks sudah berada di level maksimal (Lv.5)." << endl;
        return;
    }
    int biayaUpgrade = levelBarracks * 300;
    if (elixir < biayaUpgrade) {
        cout << ">> Gagal upgrade! Butuh " << biayaUpgrade
             << " Elixir (sisa " << elixir << ")." << endl;
        return;
    }

    elixir -= biayaUpgrade;
    levelBarracks++;
    unlockTroopsByLevel(root, levelBarracks);
    cout << ">> Barracks berhasil di-upgrade ke Lv." << levelBarracks
         << "! Pasukan baru telah terbuka." << endl;
}

void cancelLastTraining(TrainingQueue &Q, int &elixir) {
    if (isQueueEmpty(Q)) {
        cout << ">> Antrean kosong, tidak ada yang bisa dibatalkan." << endl;
        return;
    }

    if (Q.head == Q.tail) {
        elixir += Q.head->biayaElixir;
        cout << ">> Pelatihan " << Q.head->namaTroop
             << " dibatalkan. +" << Q.head->biayaElixir << " Elixir dikembalikan." << endl;
        delete Q.head;
        Q.head = NULL;
        Q.tail = NULL;
        return;
    }

    addressQueue curr = Q.head;
    while (curr->next != Q.tail) {
        curr = curr->next;
    }
    addressQueue toDelete = Q.tail;
    elixir += toDelete->biayaElixir;
    cout << ">> Pelatihan " << toDelete->namaTroop
         << " dibatalkan. +" << toDelete->biayaElixir << " Elixir dikembalikan." << endl;
    curr->next = NULL;
    Q.tail = curr;
    delete toDelete;
}
