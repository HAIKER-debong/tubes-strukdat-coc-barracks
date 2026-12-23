#ifndef BARRACKS_H
#define BARRACKS_H

#include <iostream>
#include <string>
#include <ctime>
using namespace std;

struct TroopInfo {
    int idTroop;
    string namaTroop;
    int requiredLevel;
    int biayaElixir;
    int waktuLatih;
    int housingSpace;
    bool unlocked;
};

struct NodeTree {
    TroopInfo info;
    NodeTree* left;
    NodeTree* right;
};

typedef NodeTree* addressTree;

struct ElmQueue {
    string namaTroop;
    int sisaWaktu;
    int biayaElixir;
    int housingSpace;
    ElmQueue* next;
};

typedef ElmQueue* addressQueue;

struct TrainingQueue {
    addressQueue head;
    addressQueue tail;
};

struct ElmCamp {
    string namaTroop;
    int housingSpace;
    ElmCamp* next;
};

typedef ElmCamp* addressCamp;

struct ArmyCamp {
    addressCamp head;
    int usedSpace;
    int maxSpace;
};

addressTree createTroopNode(TroopInfo info);
void insertTroopLeft(addressTree parent, TroopInfo info);
void insertTroopRight(addressTree parent, TroopInfo info);
addressTree searchTroop(addressTree root, int idTroop);
void displayTroopTree(addressTree root, int level);
void unlockTroopsByLevel(addressTree root, int levelBarracks);

void createQueue(TrainingQueue &Q);
bool isQueueEmpty(TrainingQueue Q);
void enqueueTroop(TrainingQueue &Q, TroopInfo info);
void dequeueTroop(TrainingQueue &Q, ElmQueue &out);
void displayQueue(TrainingQueue Q);
int getTotalQueueSpace(TrainingQueue Q);

void createArmyCamp(ArmyCamp &camp, int maxSpace);
void addTroopToCamp(ArmyCamp &camp, string namaTroop, int housingSpace);
void displayArmyCamp(ArmyCamp camp);

void seedInitialTroops(addressTree &root);
void trainTroop(TrainingQueue &Q, addressTree root, int &elixir, ArmyCamp camp, int idTroop);
void advanceTime(TrainingQueue &Q, ArmyCamp &camp, int detik);
void syncRealtimeTraining(TrainingQueue &Q, ArmyCamp &camp, time_t &lastUpdate);
void upgradeBarracks(addressTree root, int &levelBarracks, int &elixir);
void cancelLastTraining(TrainingQueue &Q, int &elixir);

#endif
