//
// Created by stavo on 13/02/2024.
//
#ifndef WET1_TEAM_H
#define WET1_TEAM_H
#include <iostream>
#include "wet1util.h"
#include "IDandStrInTeam.h"
#include "AVLTree.h"

class Team {
public:
    int m_teamId;
    Sport m_sport;
    int m_numOfContestantsInTeam;
    NodeOnList<int,Country>* m_linkToMyCountry;
    int m_maxStrength;
    int m_maxStrengthInAll[3];
    int m_austerity;
    AVLTree<int, ContestantIDInTeam> avlTree_ID[3];
    int m_numOfPlayersInGroup[3];
    int m_CountryId;
    AVLTree<int, StrengthInTeam> avlTree_Strength[3];
    Team(int TeamId, Sport sport):m_teamId(TeamId),m_sport(sport),m_numOfContestantsInTeam(0),m_linkToMyCountry(nullptr),m_maxStrength(0),m_austerity(0),m_CountryId(0)
    {
        for(int i=0;i<3;i++)
        {
            m_maxStrengthInAll[i]=0;
            m_numOfPlayersInGroup[i]=0;
            avlTree_ID[i] = AVLTree<int, ContestantIDInTeam>();
            avlTree_Strength[i] = AVLTree<int, StrengthInTeam>();
        }
    }

    int WhatListToAddId(int NewId);
    void fix_trees();
    void update_maxStrengths();
    int max(int strength1,int strength2,int strength3);
    void update_austerity();
    Node<int,StrengthInTeam>* findSecondMax(AVLTree<int,StrengthInTeam> tree);
    Node<int,StrengthInTeam>* findSecondMin(AVLTree<int,StrengthInTeam> tree);
    void Remove(Node<int,StrengthInTeam>* toRemove,int index);
    void Add(Node<int,StrengthInTeam>* toAdd,int index);
    int caseSpecialAusterity();
    int caseOneAusterity();
    int caseTwoAusterity();
    int caseThreeAusterity();
    int caseFourAusterity();
    int caseFiveAusterity();
    int caseSixAusterity();
    int caseSevenAusterity();
    int caseEightAusterity();
    int caseNineAusterity();
    int caseTwoLeftOneMiddle();
    int caseTwoRightOneMiddle();
    int listOfContestantNum(int id);
    void updateStrength(int contestantID,int change);
    void intilliazeAtferUnite();

    Node<int,ContestantIDInTeam>* makeUnitedIDTree(Node<int,ContestantIDInTeam>* arr[], int start,int end);
    Node<int,StrengthInTeam>* makeUnitedStrengthTree(Node<int,StrengthInTeam>* arr[],int start,int end);
    void makeUnited(Team &team2);
    void putIdInArray(Node<int,ContestantIDInTeam>** teamArr);
    void putStrengthInArray(Node<int, StrengthInTeam>** teamArr,Node<int, StrengthInTeam>** multiplePlayersStr,int* countMultiple);
    virtual bool operator>(const Team& team)
    {
        return this->m_teamId>team.m_teamId?true:false;
    }
    virtual bool operator==(const Team& team)
    {
        return this->m_teamId==team.m_teamId;
    }
};

void mergeContestant(Node<int,ContestantIDInTeam>* mergedArr[],Node<int, ContestantIDInTeam> *arr1[], Node<int, ContestantIDInTeam> *arr2[],int numOfTeam1, int numOfTeam2,int mainTeam,int secTeam,int* totalPlayers,Node<int,ContestantIDInTeam>* multiplePlayerID[]);
void DivideIntoThreeIDGroups(Node<int,ContestantIDInTeam>* arrGroup1[],Node<int,ContestantIDInTeam>* arrGroup2[],Node<int,ContestantIDInTeam>* arrGroup3[],Node<int,ContestantIDInTeam>* mergedArr[],int howMuchInAgroup,int totalPlayers);
void mergeStrength(Node<int,StrengthInTeam>* mergedArr[],Node<int,StrengthInTeam>* arr1[],Node<int,StrengthInTeam>* arr2[], int numOfFirstArr, int numOfSecondArr,Node<int,StrengthInTeam>* multiplePlayersStr[],int* countMultiple);
void DivideIntoThreeStrGroups(int maxID1,int maxID2,Node<int,StrengthInTeam>* arrGroup1[],Node<int,StrengthInTeam>* arrGroup2[],Node<int,StrengthInTeam>* arrGroup3[],Node<int,StrengthInTeam>* mergedArr[],int totalPlayers);

#endif //WET1_TEAM_H