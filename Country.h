//
// Created by stavo on 13/02/2024.
//
#ifndef WET1_COUNTRY_H
#define WET1_COUNTRY_H

class Country {
public:
    virtual ~Country()= default;
    int m_medals;
    int m_countryId;
    int m_numOfTeamsInCountry;
    int m_numOfContestantsInCountry;
    Country(int medals,int countryId):m_medals(medals),m_countryId(countryId),m_numOfTeamsInCountry(0),m_numOfContestantsInCountry(0){}
    virtual bool operator>(const Country& country)
    {
        return this->m_countryId>country.m_countryId?true:false;
    }
    virtual bool operator==(const Country& country)
    {
        return this->m_countryId==country.m_countryId;
    }
};

#endif //WET1_COUNTRY_H
