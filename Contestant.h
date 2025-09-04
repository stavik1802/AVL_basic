//
// Created by stavo on 13/02/2024.
//

#ifndef WET1_CONTESTANT_H
#define WET1_CONTESTANT_H
#include "wet1util.h"
#include "Node.h"
#include "Country.h"

class Contestant {
public:
    int m_contestantId;
    Sport m_sport;
    int m_numOfTeamsIn;
    int m_strength;
    NodeOnList<int,Country>* m_linkToCountry;
    int team_ID[3];
    Contestant(int contestantID,Sport sport,int strength):m_contestantId(contestantID),m_sport(sport),m_numOfTeamsIn(0),m_strength(strength),m_linkToCountry(nullptr)
    {
        for(int i=0;i<3;i++)
        {
            team_ID[i]=0;
        }
    }
    void changeTeamId(int id)
    {
        for(int i=0;i<3;i++)
        {
            if(team_ID[i]==0)
            {
                team_ID[i]=id;
                break;
            }
        }
    }
    void deleteTeamId(int teamId)
    {
        for(int i=0;i<3;i++)
        {
            if(team_ID[i]==teamId)
            {
                team_ID[i]=0;
                break;
            }
        }
    }
    void changeIdWhenUnited(int teamId1,int teamId2)
    {
        for(int i=0;i<3;i++)
        {
            if(team_ID[i]==teamId2)
            {
                team_ID[i]=teamId1;
                break;
            }
        }
    }
    virtual bool operator>(const Contestant& contestant)
    {
        return this->m_contestantId>contestant.m_contestantId?true:false;
    }
    virtual bool operator==(const Contestant& contestant)
    {
        return this->m_contestantId==contestant.m_contestantId;
    }
};


#endif //WET1_CONTESTANT_H
