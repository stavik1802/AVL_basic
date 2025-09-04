//
// Created by stavo on 13/02/2024.
//

#ifndef WET1_CONTESTANTIDINTEAM_H
#define WET1_CONTESTANTIDINTEAM_H
#include "Contestant.h"

class StrengthInTeam;

class ContestantIDInTeam {
public:
    int m_contestantIDInTeam;
    Node<int,Contestant>* m_contestantInAllContestantsTree;
    Node<int,StrengthInTeam>* m_myStrength;
    ContestantIDInTeam(int id,Node<int,Contestant>* link,Node<int,StrengthInTeam>* myStrength):m_contestantIDInTeam(id),m_contestantInAllContestantsTree(link),m_myStrength(myStrength){}
    virtual bool operator>(const ContestantIDInTeam& contestantIDInTeam)
    {
        return this->m_contestantIDInTeam>contestantIDInTeam.m_contestantIDInTeam?true:false;
    }
    virtual bool operator==(const ContestantIDInTeam& contestantIDInTeam)
    {
        return this->m_contestantIDInTeam==contestantIDInTeam.m_contestantIDInTeam;
    }
};

class StrengthInTeam {
public:
    int m_personalStrength;
    Node<int,ContestantIDInTeam>* m_contestantStrength;
    StrengthInTeam(int Strength,Node<int,ContestantIDInTeam>* contestantStrength):m_personalStrength(Strength),m_contestantStrength(contestantStrength){}
    virtual bool operator>(const StrengthInTeam& strengthInTeam)
    {
        if(this->m_personalStrength>strengthInTeam.m_personalStrength){return true;}
        else if(this->m_personalStrength<strengthInTeam.m_personalStrength){return false;}
        else{return this->m_contestantStrength->Data>strengthInTeam.m_contestantStrength->Data;}
    }
    virtual bool operator==(const StrengthInTeam& strengthInTeam)
    {
        return (this->m_personalStrength==strengthInTeam.m_personalStrength)&(this->m_contestantStrength->Data==strengthInTeam.m_contestantStrength->Data);
    }
};


#endif //WET1_CONTESTANTIDINTEAM_H
